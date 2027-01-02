#!/usr/bin/env bash
set -euo pipefail

usage() {
  echo "usage: bash tests/rust-backend/host/run.sh BLOOD_BIN [RUSTC]"
}

if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then
  usage >&2
  exit 2
fi
if [ "${1:-}" = "-h" ] || [ "${1:-}" = "--help" ]; then
  usage
  exit 0
fi

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
fixtures="$repo_root/tests/rust-backend/host/fixtures"

BLOOD="$1"
case "$BLOOD" in
  */*) ;;
  *) BLOOD=$(command -v "$BLOOD" || true) ;;
esac
if [ -z "${BLOOD:-}" ] || [ ! -x "$BLOOD" ]; then
  echo "FAIL: blood compiler is not executable: ${1:-blood}"
  exit 1
fi

rustc_works() {
  local cand="$1" sysroot=""
  [ -n "$cand" ] && [ -x "$cand" ] || return 1
  sysroot=$("$cand" --print sysroot 2>/dev/null || true)
  [ -n "$sysroot" ] && ls "$sysroot"/lib/rustlib/*/lib/libstd-*.rlib >/dev/null 2>&1
}

RUSTC="${2:-${RUSTC:-}}"
if [ -z "$RUSTC" ] || ! rustc_works "$RUSTC"; then
  RUSTC=""
  if command -v rustc >/dev/null 2>&1 && rustc_works "$(command -v rustc)"; then
    RUSTC=$(command -v rustc)
  else
    for cand in $(ls -1 /nix/store/*rustc-wrapper*/bin/rustc /nix/store/*-rustc-[0-9]*/bin/rustc 2>/dev/null | sort -V); do
      if rustc_works "$cand"; then
        RUSTC="$cand"
        break
      fi
    done
  fi
fi
if [ -z "$RUSTC" ] || [ ! -x "$RUSTC" ]; then
  echo "FAIL: rustc not found; pass it as the second argument or set RUSTC"
  exit 1
fi

CLANG="${BLOOD_CC:-}"
if [ -z "$CLANG" ] || [ ! -x "$CLANG" ]; then
  if command -v clang >/dev/null 2>&1; then
    CLANG=$(command -v clang)
  else
    CLANG=$(ls -d /nix/store/*-clang-wrapper-*/bin/clang 2>/dev/null | sort -V | tail -n 1 || true)
  fi
fi
if [ -z "$CLANG" ] || [ ! -x "$CLANG" ]; then
  echo "FAIL: clang not found; set BLOOD_CC to a Clang 16+ binary"
  exit 1
fi
export PATH="$(dirname "$CLANG"):$PATH"

work=$(mktemp -d "${TMPDIR:-/tmp}/blood-rust-host.XXXXXX")
trap 'rm -rf "$work"' EXIT

echo "blood: $("$BLOOD" --version 2>/dev/null || echo unknown)"
echo "rustc: $("$RUSTC" --version 2>/dev/null || echo unknown)"

if ! (cd "$repo_root" && "$BLOOD" run --offline tools/gen-rust-host.blood) >"$work/host.rs" 2>"$work/gen.log"; then
  echo "FAIL: could not generate the trusted host crate"
  sed 's/^/  /' "$work/gen.log"
  exit 1
fi
if [ ! -s "$work/host.rs" ]; then
  echo "FAIL: generated host crate is empty"
  exit 1
fi
if grep -q 'forbid(unsafe_code)' "$work/host.rs"; then
  echo "FAIL: trusted host crate must contain the audited unsafe boundary"
  exit 1
fi

echo "== native bridge"
bridge_dir="$work/native"
if ! bash "$repo_root/tools/libvein_native/build.sh" "$bridge_dir" >"$work/bridge.log" 2>&1; then
  echo "FAIL: could not build the native Vein/Artery bridge"
  sed 's/^/  /' "$work/bridge.log"
  exit 1
fi
if [ ! -s "$bridge_dir/libvein_native.a" ] || [ ! -s "$bridge_dir/link-flags.txt" ]; then
  echo "FAIL: native bridge build produced no archive or link flags"
  exit 1
fi
link_flags=$(cat "$bridge_dir/link-flags.txt")

echo "== host-wrapper tests"
if ! "$RUSTC" --edition 2021 --test "$work/host.rs" -L native="$bridge_dir" $link_flags -o "$work/host-tests" >"$work/host-tests.log" 2>&1; then
  echo "FAIL: host tests did not compile"
  sed 's/^/  /' "$work/host-tests.log"
  exit 1
fi
if ! "$work/host-tests" >"$work/host-tests.out" 2>&1; then
  echo "FAIL: host-wrapper tests failed"
  sed 's/^/  /' "$work/host-tests.out"
  exit 1
fi
grep 'test result:' "$work/host-tests.out"

echo "== host rlib"
if ! "$RUSTC" --edition 2021 --crate-name blood_rust_host --crate-type rlib \
    -L native="$bridge_dir" $link_flags \
    "$work/host.rs" -o "$work/libblood_rust_host.rlib" >"$work/host-rlib.log" 2>&1; then
  echo "FAIL: host rlib did not compile"
  sed 's/^/  /' "$work/host-rlib.log"
  exit 1
fi

count=0
for fx in "$fixtures"/*.blood; do
  [ -e "$fx" ] || { echo "FAIL: no host fixtures in $fixtures"; exit 1; }
  name=$(basename "$fx" .blood)
  count=$((count + 1))
  ns=$(sed -n 's/^namespace \([a-zA-Z0-9_]*\);.*/\1/p' "$fx" | head -n 1)
  if [ -z "$ns" ]; then
    echo "FAIL: $name has no namespace declaration"
    exit 1
  fi
  dir="$work/$name"
  mkdir -p "$dir/src"
  cp "$fx" "$dir/src/main.blood"
  printf 'Package { name: "%s", entry: "%s.main", ffi: Ffi { symbols: ["artery_sys_*", "vein_*", "artery_pam_*", "artery_dbus_*", "artery_pw_*", "mmap", "munmap"] } }\n' "$name" "$ns" > "$dir/package.blood"

  set +e
  (cd "$dir" && "$BLOOD" build --dev --offline --emit=rust "$ns.main" -o "$dir/out.rs") >"$dir/emit.log" 2>&1
  emit_rc=$?
  set -e

  if grep -q '^// host: expect-refusal' "$fx"; then
    if [ "$emit_rc" -eq 0 ]; then
      echo "FAIL: $name unexpectedly emitted Rust"
      exit 1
    fi
    if [ -e "$dir/out.rs" ]; then
      echo "FAIL: $name wrote partial output"
      exit 1
    fi
    if ! grep -q 'rust emit: unsupported' "$dir/emit.log"; then
      echo "FAIL: $name refusal did not name an unsupported operation"
      sed 's/^/  /' "$dir/emit.log"
      exit 1
    fi
    echo "PASS $name: refused with no output"
    sed 's/^/  /' "$dir/emit.log"
    continue
  fi

  if [ "$emit_rc" -ne 0 ]; then
    echo "FAIL: $name did not emit Rust"
    sed 's/^/  /' "$dir/emit.log"
    exit 1
  fi
  if [ ! -s "$dir/out.rs" ]; then
    echo "FAIL: $name emitted an empty Rust file"
    exit 1
  fi
  if ! grep -q 'forbid(unsafe_code)' "$dir/out.rs"; then
    echo "FAIL: $name emitted Rust does not forbid unsafe code"
    exit 1
  fi
  if ! "$RUSTC" -F unsafe-code --edition 2021 "$dir/out.rs" \
      -L native="$bridge_dir" $link_flags \
      --extern blood_rust_host="$work/libblood_rust_host.rlib" -o "$dir/rust-bin" >"$dir/rustc.log" 2>&1; then
    echo "FAIL: rustc rejected emitted Rust for $name"
    sed 's/^/  /' "$dir/rustc.log"
    exit 1
  fi

  expect=0
  if grep -q '^// host: expect-exit ' "$fx"; then
    expect=$(sed -n 's/^\/\/ host: expect-exit \([0-9][0-9]*\).*/\1/p' "$fx" | head -n 1)
  fi
  mkdir -p "$dir/rust-run"
  chmod 700 "$dir/rust-run"
  set +e
  (cd "$dir/rust-run" && "$dir/rust-bin") >"$dir/rust.out" 2>"$dir/rust.err"
  rc=$?
  set -e
  if [ "$rc" -ne "$expect" ]; then
    echo "FAIL: $name exited $rc, expected $expect"
    sed 's/^/  /' "$dir/rust.err"
    exit 1
  fi
  echo "PASS $name: exit=$rc"
done

echo "ok: rust host boundary ($count fixtures plus host-wrapper tests)"

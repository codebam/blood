#!/usr/bin/env bash
set -euo pipefail

usage() {
  echo "usage: bash tests/rust-backend/smoke/run.sh [BLOOD_BIN]"
}

if [ "$#" -gt 1 ]; then
  usage >&2
  exit 2
fi
if [ "${1:-}" = "-h" ] || [ "${1:-}" = "--help" ]; then
  usage
  exit 0
fi

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
fixtures="$repo_root/tests/rust-backend/smoke/fixtures"

BLOOD="${1:-blood}"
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

if [ -z "${RUSTC:-}" ]; then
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
if [ -z "${RUSTC:-}" ] || [ ! -x "$RUSTC" ]; then
  echo "FAIL: rustc not found; set RUSTC=/path/to/rustc"
  exit 1
fi

work=$(mktemp -d "${TMPDIR:-/tmp}/blood-rust-smoke.XXXXXX")
trap 'rm -rf "$work"' EXIT

stage_pkg() {
  local fixture="$1"
  local ns="$2"
  local dir="$3"
  mkdir -p "$dir"
  cp "$fixtures/$fixture.blood" "$dir/main.blood"
  printf 'Package { name: "%s", entry: "%s.main" }\n' "$fixture" "$ns" > "$dir/package.blood"
}

emit_rust() {
  local dir="$1"
  local entry="$2"
  (cd "$dir" && "$BLOOD" build --dev --offline --emit=rust "$entry" -o "$dir/out.rs") >"$dir/rust.build.log" 2>&1
}

build_native() {
  local dir="$1"
  local entry="$2"
  (cd "$dir" && "$BLOOD" build --dev --offline "$entry" -o "$dir/native") >"$dir/native.build.log" 2>&1
}

run_case() {
  local fixture="$1"
  local ns="$2"
  shift 2
  local dir="$work/$fixture"
  stage_pkg "$fixture" "$ns" "$dir"
  echo "== $fixture ($ns.main)"

  if ! emit_rust "$dir" "$ns.main"; then
    echo "FAIL: --emit=rust failed for $fixture"
    sed 's/^/  /' "$dir/rust.build.log"
    exit 1
  fi
  if [ ! -s "$dir/out.rs" ]; then
    echo "FAIL: --emit=rust produced no Rust source for $fixture"
    exit 1
  fi
  if ! grep -q 'forbid(unsafe_code)' "$dir/out.rs"; then
    echo "FAIL: emitted Rust for $fixture does not forbid unsafe code"
    exit 1
  fi

  if ! "$RUSTC" -F unsafe-code --edition 2021 "$dir/out.rs" -o "$dir/rust-bin" >"$dir/rustc.log" 2>&1; then
    echo "FAIL: rustc rejected emitted Rust for $fixture"
    sed 's/^/  /' "$dir/rustc.log"
    exit 1
  fi

  if ! build_native "$dir" "$ns.main"; then
    echo "FAIL: native build failed for $fixture"
    sed 's/^/  /' "$dir/native.build.log"
    exit 1
  fi

  set +e
  "$dir/native" "$@" >"$dir/native.stdout" 2>"$dir/native.stderr"
  local native_rc=$?
  "$dir/rust-bin" "$@" >"$dir/rust.stdout" 2>"$dir/rust.stderr"
  local rust_rc=$?
  set -e

  if [ "$fixture" = argv_text ] && [ "$native_rc" -ne 79 ]; then
    echo "FAIL: argv fixture did not pass its assertions: exit=$native_rc"
    exit 1
  fi
  if [ "$native_rc" -ne "$rust_rc" ]; then
    echo "FAIL: exit status mismatch for $fixture: native=$native_rc rust=$rust_rc"
    exit 1
  fi
  if ! cmp -s "$dir/native.stdout" "$dir/rust.stdout"; then
    echo "FAIL: stdout mismatch for $fixture"
    diff -u "$dir/native.stdout" "$dir/rust.stdout" || true
    exit 1
  fi
  if ! cmp -s "$dir/native.stderr" "$dir/rust.stderr"; then
    echo "FAIL: stderr mismatch for $fixture"
    diff -u "$dir/native.stderr" "$dir/rust.stderr" || true
    exit 1
  fi
  echo "PASS $fixture: exit=$rust_rc (native=$native_rc), rustc -F unsafe-code ok"
}

echo "blood: $("$BLOOD" --version 2>/dev/null || echo unknown)"
echo "rustc: $("$RUSTC" --version 2>/dev/null || echo unknown)"

run_case scalar_arith smoke_arith
run_case scalar_bits smoke_bits
run_case scalar_float smoke_float
run_case scalar_closure smoke_closure
run_case argv_text smoke_argv '0123456789-abcdefghijk-é' $'abcdefghijkl\xe2\x82z' ''

if cmp -s "$work/scalar_arith/out.rs" "$work/scalar_bits/out.rs"; then
  echo "FAIL: the two emitted Rust fixtures are identical"
  exit 1
fi
echo "PASS distinct: scalar_arith and scalar_bits emitted different Rust sources"

udir="$work/unsupported_float"
stage_pkg unsupported_float smoke_float "$udir"
echo "== unsupported_float (must fail cleanly)"
set +e
(cd "$udir" && "$BLOOD" build --dev --offline --emit=rust smoke_float.main -o "$udir/out.rs") >"$udir/unsupported.log" 2>&1
u_rc=$?
set -e
if [ "$u_rc" -eq 0 ]; then
  echo "FAIL: unsupported fixture unexpectedly succeeded"
  sed 's/^/  /' "$udir/unsupported.log"
  exit 1
fi
if [ -e "$udir/out.rs" ]; then
  echo "FAIL: unsupported fixture wrote partial output"
  exit 1
fi
if ! grep -q 'rust emit: unsupported' "$udir/unsupported.log"; then
  echo "FAIL: unsupported refusal did not name an unsupported operation"
  sed 's/^/  /' "$udir/unsupported.log"
  exit 1
fi
echo "PASS unsupported_float: rc=$u_rc, no output written"
sed 's/^/  /' "$udir/unsupported.log"

echo "ok: rust backend smoke (5 fixtures + 1 refusal)"

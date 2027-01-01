#!/usr/bin/env bash
# Build the audited native Vein/Artery bridge used by the Rust backend host boundary.
#
# Usage: bash tools/libvein_native/build.sh OUT_DIR
#
# Writes OUT_DIR/libvein_native.a and OUT_DIR/link-flags.txt (rustc -L native=...
# flags for the shared libraries the archive references). The C shim sources under
# tools/libvein_native/shim/ are unmodified copies of the pinned Artery snapshot
# (Artery 643590b, Vein pkg/vein at 0cb2a50d); see README.md for provenance.
set -euo pipefail

if [ "$#" -ne 1 ]; then
  echo "usage: bash tools/libvein_native/build.sh OUT_DIR" >&2
  exit 2
fi

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
repo_root=$(cd "$script_dir/../.." && pwd)
out_dir="$1"
mkdir -p "$out_dir"
out_dir=$(cd "$out_dir" && pwd)

pkgs="wayland-server wayland-client libdrm gbm egl glesv2 vulkan libseat libudev libinput xkbcommon xcb xcb-icccm xcb-ewmh xcb-xfixes xcb-composite xcb-render xcb-res libpipewire-0.3"
native_libs="wayland-server wayland-client drm gbm EGL GLESv2 vulkan seat udev input xkbcommon xcb xcb-icccm xcb-ewmh xcb-xfixes xcb-composite xcb-render xcb-res pipewire-0.3"

if ! command -v pkg-config >/dev/null 2>&1; then
  if [ "${BLOOD_VEIN_NATIVE_NO_NIX:-0}" != "1" ] && command -v nix >/dev/null 2>&1; then
    flake="${BLOOD_VEIN_NATIVE_FLAKE:-/srv/git/artery/.worktrees/t_a68ed930}"
    if [ -d "$flake" ]; then
      if nix develop "$flake" --offline --command env BLOOD_VEIN_NATIVE_NO_NIX=1 bash "$script_dir/build.sh" "$out_dir"; then
        exit 0
      fi
    fi
  fi
  if [ -f "$script_dir/prebuilt/libvein_native.a" ]; then
    cp "$script_dir/prebuilt/libvein_native.a" "$out_dir/libvein_native.a"
    : > "$out_dir/link-flags.txt"
    for l in $native_libs; do
      for f in /nix/store/*/lib/lib$l.so; do
        if [ -e "$f" ]; then
          if ! command -v file >/dev/null 2>&1 || file -L "$f" 2>/dev/null | grep -q 'ELF 64-bit'; then
            dirname "$f"
            break
          fi
        fi
      done
    done | sort -u | sed 's/^/-L native=/' > "$out_dir/link-flags.txt"
    echo "ok: using prebuilt $out_dir/libvein_native.a ($(wc -l < "$out_dir/link-flags.txt") link dirs)"
    exit 0
  fi
  echo "FAIL: pkg-config not found and no prebuilt bridge; run inside nix develop (or set BLOOD_VEIN_NATIVE_FLAKE)" >&2
  exit 1
fi

CC_BIN="${CC:-}"
if [ -z "$CC_BIN" ] || [ ! -x "$CC_BIN" ]; then
  if [ -n "${BLOOD_CC:-}" ] && [ -x "$BLOOD_CC" ]; then
    CC_BIN="$BLOOD_CC"
  elif command -v clang >/dev/null 2>&1; then
    CC_BIN=$(command -v clang)
  else
    CC_BIN=$(ls -1 /nix/store/*clang-wrapper*/bin/clang 2>/dev/null | sort -V | tail -n 1 || true)
  fi
fi
if [ -z "$CC_BIN" ] || [ ! -x "$CC_BIN" ]; then
  echo "FAIL: clang not found (set CC or BLOOD_CC)" >&2
  exit 1
fi

AR_BIN="${AR:-}"
if [ -z "$AR_BIN" ] || [ ! -x "$AR_BIN" ]; then
  if command -v ar >/dev/null 2>&1; then
    AR_BIN=$(command -v ar)
  else
    AR_BIN="$(dirname "$CC_BIN")/ar"
  fi
fi
if [ -z "$AR_BIN" ] || [ ! -x "$AR_BIN" ]; then
  echo "FAIL: ar not found (set AR)" >&2
  exit 1
fi

cflags=""
ldflags=""
for p in $pkgs; do
  if ! pkg-config --exists "$p"; then
    echo "FAIL: pkg-config package missing: $p" >&2
    exit 1
  fi
  cflags="$cflags $(pkg-config --cflags "$p")"
  ldflags="$ldflags $(pkg-config --libs "$p")"
done

obj_dir="$out_dir/obj"
rm -rf "$obj_dir"
mkdir -p "$obj_dir"

shim_c=""
for f in "$script_dir"/shim/vein/*.c "$script_dir"/shim/artery/*.c "$script_dir"/shim/artery_dbus/*.c; do
  [ -e "$f" ] || { echo "FAIL: missing shim source $f" >&2; exit 1; }
  shim_c="$shim_c $f"
done

for f in $shim_c "$script_dir/bridge.c"; do
  b=$(basename "$f" .c)
  "$CC_BIN" -std=c11 -O2 -fPIC -fno-strict-aliasing -c "$f" $cflags \
    -I"$script_dir/shim/vein" -I"$script_dir/shim/artery" -I"$script_dir/shim/artery_dbus" \
    -Wno-unused-parameter -Wno-deprecated-declarations \
    -o "$obj_dir/$b.o"
done

rm -f "$out_dir/libvein_native.a"
"$AR_BIN" rcs "$out_dir/libvein_native.a" "$obj_dir"/*.o

: > "$out_dir/link-flags.txt"
printf '%s\n' $ldflags | grep '^-L' | sort -u | sed 's/^-L/-L native=/' > "$out_dir/link-flags.txt"
echo "ok: built $out_dir/libvein_native.a ($(ls "$obj_dir"/*.o | wc -l) objects)"

# libvein_native: audited native bridge for the Rust backend

The Rust backend emits application code under `#![forbid(unsafe_code)]`. To run real
Artery compositor programs that call Vein's Wayland/Xwayland/DRM/GLES/Vulkan/input C shims
and Artery's own C shims, this directory holds the audited C boundary those calls enter.

## Boundary

- `bridge.c` is the only code generated application Rust can reach through
  `blood_rust_host::vein_native_call`. It exposes
  `uint64_t blood_vein_native_call(const char *name, uint64_t *words, uint64_t word_count)`.
- Every operation has a fixed wrapper in `bridge.c` named after the Blood extern symbol.
  The wrapper unpacks only 64-bit scalar words (integers, float bit patterns, region-key
  paths, slice addresses valid for the duration of the call, and per-scalar words for
  `@repr(C)` structs), reconstructs any C struct in C stack storage, calls the pinned shim
  function, and copies scalar/struct outputs back into the same word stream. No C struct is
  exchanged with generated application Rust, and generated Rust never writes `unsafe`.
- The symbol name is checked against the fixed allowlist in
  `compiler/rust/bridge.blood`; an unknown name aborts in `bridge.c` and is refused before
  emission in `compiler/rust/host.blood`. A foreign symbol is never interpolated into
  generated Rust.
- Descriptor handoff: when a pinned shim creates a descriptor whose ownership transfers to
  Blood, its wrapper registers it in the trusted host crate's `OWNED_FDS` owner map through
  `blood_rust_host_track_fd`; before a pinned shim consumes or closes one, the wrapper calls
  `blood_rust_host_forget_fd`. Descriptors owned internally by a native object (for example
  a display's event-loop fd) are closed by that object's pinned destruction operation. Native
  handles remain opaque words.
- No dangerous operation runs at library load or at initialization: `bridge.c` only defines
  functions; nothing executes until a Blood call reaches a specific operation.

## Shipped sources

`shim/vein/`, `shim/artery/` and `shim/artery_dbus/` are unmodified copies of the pinned
Artery snapshot's C shims:

- Artery: `643590b349e9bcd0e49c6b1c0a855e76935aa9e1`
  (`/srv/git/artery/.worktrees/t_a68ed930`)
  - `apps/artery/c/artery_sys.c`, `artery_sys.h`
  - `apps/artery/c/artery_pipewire.c`, `artery_pipewire.h`
  - `pkg/artery_dbus/c/artery_dbus.c`, `artery_dbus.h`
  - `pkg/vein/c/*` (Artery's pinned `pkg/vein` copy, commit
    `0cb2a50d08208a7a0b4a62e7d204c5890d8661e5`)
- Standalone Vein target: `cb69579c50e97e0ac075f8606de632c0ca9e1b3e` at `/srv/git/vein`
  (the scanner target itself does not call the C shim).

The original SPDX/license headers are preserved in every copied file. Do not edit the copies
without updating this provenance; the pinned snapshots are read-only inputs.

## Building

```sh
bash tools/libvein_native/build.sh OUT_DIR
```

This compiles every shim source and `bridge.c` with clang into
`OUT_DIR/libvein_native.a` and writes `OUT_DIR/link-flags.txt` (the `-L native=...`
flags for `libwayland-server`, `libwayland-client`, `libdrm`, `libgbm`, `libEGL`,
`libGLESv2`, `libvulkan`, `libseat`, `libudev`, `libinput`, `libxkbcommon`, the
`libxcb` family and `libpipewire-0.3`). If `pkg-config` is not on PATH the script
re-enters `nix develop` with the pinned Artery flake. When neither `pkg-config` nor a usable
nix devshell is available, the script falls back to `prebuilt/libvein_native.a` (built from
the same pinned shim sources and `bridge.c`) and derives `link-flags.txt` from the 64-bit
libraries in `/nix/store`. The generated host crate links `vein_native` as a static library
and names each shared library in an extern block.

## Invariants checked by tests

- `tests/rust-backend/host/run.sh`: builds the archive, runs the host crate's Rust unit
  tests (including `native_bridge_roundtrip`), compiles the fixture programs with
  `rustc -F unsafe-code`, links them against the archive, and runs them.
- `tests/rust-backend/host/fixtures/host_native.blood`: exercises the bridge from generated
  Blood Rust (Wayland display lifecycle, C strings, struct-slice timer poll).
- `tests/rust-backend/host/fixtures/host_vein_refusal.blood`: a symbol outside the audited
  extern/bridge surface remains an explicit refusal with no partial output.
- `compiler/rust/rust_tests.blood`: checks the emitter chooses the safe wrapper and never
  inlines `unsafe`.

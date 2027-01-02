# Rust backend MVP

The Rust backend is an opt-in source emitter for a verified MVP subset of Blood. Passing
`--emit=rust` to `blood build` lowers the linked Blood BIR of one executable program to a
single Rust 2021 source file. The default `blood build` and `blood run` paths
still use the native backend; nothing changes unless `--emit=rust` is passed.

Emitted Rust starts with `#![forbid(unsafe_code)]`, inlines the small dependency-free
`blood_rust_runtime` prelude (owned text/byte views and bounds/UTF-8 checked slices), and is
standalone unless it uses the optional host boundary below. For standalone programs:

    rustc -F unsafe-code --edition 2021 OUT.rs -o program

Unsupported Blood is refused before any output file is written, with
`error: rust emit: unsupported ...` (or a link/malformed/io diagnostic). There is no
partial source file and no fallback to native execution.

## Optional host boundary (Linux/glibc, x86-64 or AArch64)

The emitter recognizes fixed non-variadic signatures, not arbitrary foreign symbols.
All foreign declarations and unsafe calls live in a separately built trusted crate
generated from `tools/gen-rust-host.blood`; generated application Rust stays under
`#![forbid(unsafe_code)]`.

Process and stdio:
`artery_sys_flush_stdio() -> void` calls C `fflush(stdout)` then `fflush(stderr)`,
ignoring both results; `artery_sys_exit_now(i32) -> void` calls `_exit` without
another flush, destructors or `atexit` handlers. Neither operation uses Rust's
stream buffers or normal process exit.
`artery_sys_eprint_raw(@ptr [u8], u64) -> void` writes exactly the requested bytes to
glibc's `stderr` with `fwrite` and flushes it; zero length writes nothing.

Clock, identity and debug:
`artery_sys_monotonic_ns() -> u64` calls `clock_gettime(CLOCK_MONOTONIC)` and returns
nanoseconds, or `0` when the call fails or the seconds field is negative.
`artery_sys_realtime_sec() -> i64` calls `clock_gettime(CLOCK_REALTIME)` and returns
seconds, or `0` on failure. `artery_sys_geteuid() -> u32` and
`artery_sys_getpid() -> i32` return the process effective uid and pid.
`artery_sys_sleep_ms(u32) -> void` calls `nanosleep`, retries with the remaining
time after `EINTR`, and ignores a final error, matching the C shim.
`artery_sys_is_debug_build() -> i32` always returns `0`: the trusted host crate is the
release boundary, equivalent to compiling the Artery C shim with `-DARTERY_RELEASE`.
Debug-only escape hatches (`VIEWPORT_UNSAFE_NO_CONSENT`, `VIEWPORT_IPC_TRUST_EXE`)
therefore remain disabled.

Descriptors and files:
`artery_sys_fd_read` / `artery_sys_fd_write` borrow exactly the requested byte extent,
retry `EINTR`, and return the byte count or negative errno.
`artery_sys_fd_poll(fd, events, timeout_ms) -> i32` rejects negative descriptors with
`-EINVAL`, maps event bits 1/2 to `POLLIN`/`POLLOUT`, returns `0` on timeout, maps ready
`POLLIN`/`POLLOUT`/error-hangup-invalid to bits 1/2/4, and returns `-EINTR` when
interrupted. `artery_sys_fd_set_nonblock(fd, nonblock) -> i32` toggles `O_NONBLOCK` via
`F_GETFL`/`F_SETFL`. `artery_sys_pipe` uses `pipe2(O_CLOEXEC | O_NONBLOCK)` and
registers both descriptors; `artery_sys_unlink` returns `0` or negative errno.

Every descriptor the trusted crate creates is registered in one process-wide owner map:
`artery_sys_unix_connect`, `artery_sys_unix_listen`, `artery_sys_unix_accept`,
`artery_sys_pipe`, `artery_sys_inotify_init` and the async status eventfd.
`artery_sys_fd_close` consumes one owned descriptor exactly once and never retries close.
Negative descriptors are ignored, and unknown nonnegative descriptors return `-EBADF`
rather than closing an unrelated Rust file. This is not a general mechanism for importing
raw descriptors.

For Unix-domain sockets, `artery_sys_unix_connect` borrows a checked C string for one
call, creates a close-on-exec socket, retries interrupted connects, treats `EINPROGRESS`
as success for non-blocking connects, and returns the descriptor or negative errno. `artery_sys_unix_listen(path, backlog, unlink_existing)` borrows one checked C
string, creates missing parent directories with mode 0700, requires the immediate parent
to be a non-symlink directory owned by the effective uid with exact 0700 permissions,
creates a non-blocking close-on-exec stream socket, serializes unlink+bind+chmod+listen,
optionally removes an existing socket owned by the effective uid, chmods the new socket
0600, uses backlog 64 when the argument is not positive, and returns the registered
descriptor or negative errno. `artery_sys_unix_accept` retries `EINTR` and registers the
accepted non-blocking close-on-exec descriptor. `artery_sys_peercred` fills the requested
`pid`/`uid`/`gid` outputs from `getsockopt(SO_PEERCRED)`.
`artery_sys_validate_unix_socket` returns `0` for a socket owned by the effective uid
with mode 0600, `1` for a symlink, `2` for a non-socket, `3` for another owner, `4` for
another mode, or negative errno.

`artery_sys_read_file_bounded` opens with `O_CLOEXEC`, retries `EINTR`, returns
`-EFBIG` when the file is larger than the capacity, and otherwise the byte count.
`artery_sys_write_file` writes a 0600 same-directory temporary file opened with
`O_EXCL|O_NOFOLLOW`, fsyncs it and renames it over the target atomically; a symlink
target is refused with `-ELOOP`. `artery_sys_write_file_exclusive` creates a new 0600
file exclusively and removes it on failure. `artery_sys_write_private_file` uses a
random temporary name, fsyncs the file and best-effort fsyncs the parent directory.
`artery_sys_ensure_private_dir_0700` creates a 0700 directory and verifies a non-symlink
directory owned by the real uid with exact 0700 mode. `artery_sys_realpath`,
`artery_sys_self_exe` and `artery_sys_peer_exe` write a NUL-terminated absolute path and
return its byte length, or negative errno, `-ENAMETOOLONG` or `-ENOENT` for a deleted
executable. `artery_sys_file_exists` returns 1 when `stat` succeeds, otherwise 0.
`artery_sys_random_bytes` fills bytes from `getrandom` with a `/dev/urandom` fallback.

`artery_sys_inotify_init` calls `inotify_init1(IN_NONBLOCK | IN_CLOEXEC)` and registers
the descriptor. `artery_sys_inotify_add_watch` uses the C shim's watch mask
(`IN_CLOSE_WRITE|IN_MOVED_TO|IN_CREATE|IN_DELETE|IN_ATTRIB|IN_MODIFY`).
`artery_sys_inotify_rm_watch`, `artery_sys_inotify_drain` and
`artery_sys_inotify_drain_match` mirror the C event parsing and return values.
`artery_sys_raise_nofile` clamps the requested soft limit to the hard limit and returns
`INT32_MAX` when the resulting soft limit is infinite or above `INT32_MAX`.
`artery_sys_kill` refuses non-positive pids with `-EINVAL`; `artery_sys_try_wait` maps
`waitpid(WNOHANG)` to `0` (running), `1` (exited; output is the exit code) or `2`
(signaled; output is the signal), with negative errno.
`artery_sys_pid_is_same_or_descendant` reads ppid and starttime from
`/proc/<pid>/stat`, rejects pid reuse when the child predates its parent, and walks at
most 16 levels.

Async status:
`artery_sys_status_async_wake_fd` lazily creates one
`eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC)` under the status lock, registers it with the
owner map, returns the same descriptor on every later call, and writes one wake word if a
result is already pending. `artery_sys_status_async_request` lazily starts one detached
worker thread and queues a sample, returning `0` or a negative errno from thread creation.
The worker samples `/proc/stat`, `/proc/meminfo`, `/proc/loadavg`, `/proc/net/dev`,
`statvfs` on `/` (and `/games` only with `ARTERY_STATUS_PROBE_GAMES`), and
`wpctl get-volume` for the default sink and source, producing the same `status.update`
JSON shape as the C shim and writing one wake word to the eventfd when a result is stored.
`artery_sys_status_async_poll` returns the pending JSON (at most `out_cap` bytes), clears
it and drains the wake eventfd, or returns `0` when nothing is pending and `-ENOSPC` when
the buffer is too small. `artery_sys_status_async_cached` returns the most recent result
without clearing it. `artery_sys_status_async_set_volume(target, delta_pct, mute_toggle)`
accepts only `sink`, `source` or `mic` (else `-EINVAL`), queues a volume job,
coalesces consecutive non-mute jobs for the same target, bounds the queue at 16 and clamps
merged deltas to `-100..=100`. `artery_sys_status_async_configure_env` stores the explicit
child environment (`WAYLAND_DISPLAY`, `ARTERY_SOCKET`, `VIEWPORT_SOCKET`,
`VIEWPORT_IPC_SOCKET`, `XDG_CURRENT_DESKTOP`, `XDG_SESSION_TYPE`, `DISPLAY`,
`VIEWPORT_LOG`) truncated to the C shim's buffer sizes; child processes receive these
overrides without mutating the process environment.

Vein event loop, Xwayland, Wayland descriptors, seat descriptors, compositor
rendering and PAM:
`vein_loop_epoll_create` calls `epoll_create1(EPOLL_CLOEXEC)` and registers the
descriptor; `vein_loop_epoll_add` / `vein_loop_epoll_del` map Vein mask bits
`1/2/4/8` to `EPOLLIN/OUT/ERR/HUP`, return `-EINVAL` for negative descriptors and
`-errno` from `epoll_ctl`, and maintain the same `(epfd, fd) -> token` table (4096
slots, `-ENOSPC` when full, rolling back the `add` on table exhaustion).
`vein_loop_epoll_close` untracks every entry for the descriptor and releases it once;
`vein_loop_close_fd` releases an owned descriptor. `vein_loop_timer_create` uses
`timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC)` and
`vein_loop_timer_set` splits nanoseconds into `tv_sec`/`tv_nsec` for interval and
value. `vein_loop_signal_create` accepts only mask bits `1/2/4/8`
(`SIGTERM/SIGINT/SIGCHLD/SIGUSR1`), blocks them with `pthread_sigmask`, creates a
`signalfd(SFD_NONBLOCK | SFD_CLOEXEC)` and restores the previous mask if creation
fails. `vein_loop_waker_create` uses
`eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC)`; `vein_loop_waker_drain` retries
`EINTR` and returns the counter or `0`. All created descriptors join the owner map.

`vein_xw_socketpair` creates `AF_UNIX` stream descriptors with `SOCK_CLOEXEC` (no
non-blocking flag), writes both outputs and registers them. `vein_xw_pipe` uses
`pipe2(O_CLOEXEC)`, makes only the read end non-blocking and returns `-1` on any
failure (matching the C shim). `vein_xw_read_display_fd` mirrors the C poll/read loop:
one deadline from `CLOCK_MONOTONIC`, `EINTR` retry, `POLLERR`/`POLLNVAL` failure,
newline termination, `POLLHUP`/EOF handling, timeout returning `0` only when no bytes
were read (otherwise `-1`), and trailing `\r`/`\n` removal. `vein_xw_waitpid`
preserves `WNOHANG`, blocking `EINTR` retry, output status on error and the
`pid`/`0`/`-errno` result. `vein_xw_kill` rejects non-positive pids and negative
signals with `-EINVAL` and otherwise returns `0` or `-errno`. `vein_xw_sleep_ms`
is a no-op for non-positive durations and `vein_xw_close_fd` releases an owned descriptor.

`vein_wl_close_fd` releases an owned descriptor.
`vein_wl_fd_is_unix_listening_socket` returns `1` only for an `AF_UNIX`
`SOCK_STREAM` descriptor with `SO_ACCEPTCONN == 1`.
`vein_wl_fd_is_watchable_close_fd` returns `1` for `S_IFIFO`, `S_IFSOCK` and
anonymous-inode descriptors (using the glibc `struct stat` mode offsets for x86-64 and
AArch64) and `0` otherwise. `vein_wl_create_memfd_with_bytes` mirrors the C
`"vein-tbl"` memfd with `MFD_CLOEXEC | MFD_ALLOW_SEALING`, `/tmp/vein-tbl-XXXXXX`
fallback, full write loop, sealing, rewind and registration, returning `-1` on failure.
`vein_seat_socketpair_unix` adds `SOCK_NONBLOCK`; `vein_seat_fd_read`/`vein_seat_fd_write`
use `recv`/`send` with `MSG_DONTWAIT` (`MSG_NOSIGNAL` on write), retry `EINTR`,
map `EAGAIN` to `0`, map EOF read to `-EPIPE`, cap at `INT32_MAX`, and reject a
capacity larger than the borrowed slice with `-EINVAL`. `vein_seat_fd_write_with_fd`
sends one descriptor with `SCM_RIGHTS` via `sendmsg`, or falls back to the plain send
path when `attach_fd < 0`; `vein_seat_fd_close` releases an owned descriptor.

`artery_sys_current_user` uses `getpwuid_r(geteuid())` with
`sysconf(_SC_GETPW_R_SIZE_MAX)` (clamped to the C shim's `16384` default and
`65536` maximum), NUL-terminates the name and returns its length or `-rc`,
`-ENOENT`, `-ENAMETOOLONG` or `-EINVAL`. `artery_sys_pam_service_exists` applies
the C allowlist (`[A-Za-z0-9._-]+`, no `".."`, at most 244 bytes so
`/etc/pam.d/<service>` fits the 256-byte C buffer) and tests `access(..., R_OK)`.
`artery_sys_create_keymap_fd` creates the sealed `"artery-keymap"` memfd, writes the
exact byte range, applies `F_SEAL_GROW|F_SEAL_SHRINK|F_SEAL_WRITE|F_SEAL_SEAL`,
rewinds to zero and registers the descriptor.
`artery_sys_fill_bg`, `artery_sys_fill_rect_alpha`,
`artery_sys_rgba_to_bgra_region`, `artery_sys_blit_surface`,
`artery_sys_blit_surface_alpha` and `artery_sys_blit_surface_scaled` are exact ports
of the C pixel routines: identical rectangle/image clipping, format handling
(`XRGB8888=1`, `ABGR8888=0x34324241`, `XBGR8888=0x34324258`), 16.16 scaling steps,
integer alpha arithmetic and early returns. Lengths larger than the borrowed destination
or source slice are rejected as no-ops rather than reading or writing out of bounds.
`artery_pam_async_submit`, `artery_pam_async_poll` and `artery_pam_async_in_flight`
port the C PAM worker: `dlopen("libpam.so.0")` with `pam_start`,
`pam_authenticate`, `pam_acct_mgmt`, `pam_end` and `pam_strerror` resolved lazily, a
single detached `blood-pam` worker, the same service allowlist and 64/256-byte job
limits, one queued job, result polling that clears the slot, and an `in_flight` report
of `busy || has_job || has_result`. The PAM conversation callback copies the password
only for `PAM_PROMPT_ECHO_OFF`/`PAM_PROMPT_ECHO_ON` and returns
`PAM_CONV_ERR` on null arguments or allocation failure.

A `std.ffi.CSize`-style target integer crosses only as a single 64-bit word: the
emitter now represents its one-field `@repr(transparent)`/`TargetInt` nominal as a
Rust value type and reads its word as a scalar argument. No Rust struct crosses a
native ABI.

The Linux stdio path has dedicated bindings for write, pthread_sigmask,
sigpending and a zero-timeout SIGPIPE wait. Only the matching standard-library
call sites can use those bindings. The host borrows exactly the slice extent,
marshals fixed-size signal sets, and returns errno separately when requested.
The Blood code still decides when to retry a write, drain a signal and unmask.
These primitives alone do not provide general Stdio or scheduler support.

POSIX file calls reached by `std.os.Libc`, `std.os.FdAtSys` and `std.sys.FsSys` map to
fixed safe Linux wrappers: `open`/`openat` register each fresh descriptor in the trusted owner
map, `close` consumes one registered descriptor exactly once, `read` borrows an exclusive
`[u8]`, and `fstat`/`lstat`/`stat` copy glibc's `struct stat` into the 18-word
`std.sys.CStat` value. `std.sys.CStat` is a `@repr(C)` wrapper of 18 signed words; the
host writes the words and no Rust struct crosses the ABI. The backend never starts a Blood task
pool and never maps a pool page, so every `std.rt.enter_blocking` call returns the empty
`BlockToken` and every `std.rt.exit_blocking` call asserts the empty token rather than
invoking the native `blood_rt_pool_hook` indirect call.

The safe host path and architecture model keeps every address in the region-key space:
`RawCPath` holds a key plus byte offset, never a host pointer. A `CNameStack256` local
snapshots its 256 bytes into `LocalWords` when addressed, and a `std.bytes.Bytes`
header publishes its NUL-terminated byte snapshot under a fresh region key. `openat`,
`fstatat`, `renameat` and `unlinkat` read the key's bytes through
`blood_rust_runtime::cstr_bytes` and pass them to the trusted host crate
(`openat_path`, `fstatat_path`, `renameat_path`, `unlinkat_path`). `fsync` and
`fdatasync` are scalar descriptor calls; `getpid` and `getpagesize` return scalars;
`uname` fills the 1536-byte `std.os.UtsName` buffer; `getentropy` fills a mutable byte
slice; and `getauxval(AT_PLATFORM)` returns the synthetic region key
`AUX_PLATFORM_KEY`, whose bytes the runtime serves from the compiled target architecture
(`x86_64` or `aarch64`), while `AT_SECURE` is a scalar lookup. Generated code never
dereferences a host pointer.

Audited native bridge (`tools/libvein_native/`):
Library-backed Vein and Artery calls are lowered through an audited native bridge built by
`tools/libvein_native/build.sh`. The bridge compiles unmodified copies of the pinned
Artery/Vein C shims (`shim/vein/`, `shim/artery/`, `shim/artery_dbus/`; provenance and
revisions are in `tools/libvein_native/README.md`) into `libvein_native.a` and links the
native libraries they use (`libwayland-server`, `libwayland-client`, `libdrm`, `libgbm`,
`libEGL`, `libGLESv2`, `libvulkan`, `libseat`, `libudev`, `libinput`, `libxkbcommon`,
the `libxcb` family and `libpipewire-0.3`). `bridge.c` exposes one fixed C wrapper per
symbol that unpacks only 64-bit scalar words, reconstructs C structs in C stack storage,
calls the pinned shim, and copies scalar/struct outputs back. Generated application Rust
calls only `blood_rust_host::vein_native_call(name, &mut [u64])`; the symbol name is chosen
by the emitter from the fixed allowlist in `compiler/rust/bridge.blood` and never
interpolated from input. `tools/gen-rust-host.blood` names each linked library and the static
archive, and generated application Rust remains under `#![forbid(unsafe_code)]`.
Descriptors created by bridge shims and handed to Blood are registered in the trusted host
crate's owner map (`blood_rust_host_track_fd`); descriptors the bridge consumes or closes
are released first (`blood_rust_host_forget_fd`). Native handles stay opaque words. This
covers the Vein Wayland server and nested client, Xwayland WM and launchers, DRM/GBM,
EGL/GLES, Vulkan, input/xkb, udev/seat and event-loop families, the Artery D-Bus, PipeWire,
PAM and compositor syscall helpers, and the desktop scan/launch/shell helpers.
`artery_sys_setenv` remains intentionally absent (separate policy card), and any symbol
outside the audited bridge allowlist is still an explicit unsupported-CCall refusal with no
partial output.

For programs using these bindings, build the audited bridge and generate the trusted crate
from the checkout (never from application input), review them, then link them separately:

    bash tools/libvein_native/build.sh "$WORK/native"
    link_flags=$(cat "$WORK/native/link-flags.txt")
    blood run --offline tools/gen-rust-host.blood > "$WORK/host.rs"
    rustc --edition 2021 --test "$WORK/host.rs" \
        -L native="$WORK/native" $link_flags -o "$WORK/host-tests"
    "$WORK/host-tests"
    rustc --edition 2021 --crate-name blood_rust_host --crate-type rlib \
        -L native="$WORK/native" $link_flags \
        "$WORK/host.rs" -o "$WORK/libblood_rust_host.rlib"
    rustc -F unsafe-code --edition 2021 OUT.rs \
        -L native="$WORK/native" $link_flags \
        --extern blood_rust_host="$WORK/libblood_rust_host.rlib" -o program

The host crate and the audited native bridge contain all foreign declarations and unsafe
calls. The host crate requires
glibc's live C standard streams: no native component may close or rebind them.
Only libc sees its own stream pointers, and every `i32` is a valid Linux C exit
status argument. The application cannot pass a pointer or choose a C symbol.

The host crate's own test suite (compiled with `rustc --test`) exercises every wrapper
against the kernel: flags, errno mapping, descriptor ownership, inotify events,
listen/accept/peercred, file modes and atomic writes, process wait/kill, the async
status worker, Vein epoll/timer/signalfd/eventfd, Xwayland socketpair/pipe/display-fd/waitpid/kill,
Wayland descriptor classification and sealed memfds, seat SCM_RIGHTS transfer, current-user
lookup, PAM service validation and conversion, compositor pixel math, PAM async state, the
native bridge roundtrip (Wayland display lifecycle, struct-slice poll and descriptor
tracking) and the raw-byte path, auxiliary-vector, uname, entropy, page-size and sync
wrappers. Runtime helpers also cover plain `open`/`read`/`close`, `getenv`, `mkdir`, `rmdir`,
`unlink`, `readlink`, `pread`, `getcwd`, `getdents64`, `getppid`, `nanosleep` and `fcntl`;
`pthread_atfork` registration and `@indirect`/`dlsym` profiling pointers are no-ops because the
Rust backend does not run native profiling hooks. `bash tests/rust-backend/host/run.sh BLOOD_BIN`
builds `libvein_native.a`, generates
the crate, runs that suite, builds the rlib, and compiles/runs the focused fixtures in
`tests/rust-backend/host/fixtures/` with `-F unsafe-code`, including `host_native.blood`
(the native bridge from generated Blood Rust), `host_vein.blood` (all new syscall wrappers),
`host_vein_refusal.blood` (a symbol outside the audited bridge allowlist refused with no
output) and the signature-mismatch refusal.

## Supported subset

- **Entry and control flow:** a standalone `main` program with no parameters returning
  `u8` (process exit status) or unit `()`. `if`/`else`, `while`, stateful `loop` with
  `break`/`continue`, exhaustive `match` (including `match move`), direct and nested
  calls, and static specialization of generic function instances. Masked `defer`
  cleanup saves and saturating-increments the thread-local low 32-bit interrupt
  depth, then restores it while retaining the current pending and shield bits.
  This does not implement a scheduler or asynchronous interrupt delivery.
- **Target and constants:** the shared compiler target pass folds OS queries and
  prunes dead branches before Rust call discovery. Baked scalar and text constants
  lower as literals. Baked array, tuple, record and enum constants lower by value with
  the same optional-slot layout as runtime aggregates, including string-bearing fields
  and computed initializers such as lookup tables. Each load builds the exact value and
  emits every nominal Rust type its fields or elements need; missing, failed or trapping
  initializers are refused instead of being approximated.
- **Arena C strings:** arena marks own thread-local frames of NUL-terminated
  strings. Copyable handles are unique keys, never addresses. A scoped borrow
  cannot outlive its frame. Restoring a mark or unwinding drops the allocations.
  This does not support arbitrary arena pointers or pointer arithmetic.
- **Runtime words and argument text:** program arguments use a scoped table of raw
  OS bytes, excluding the executable name from ordinary argument indexing. The
  existing Blood UTF-8 validation and lossy decode still decide how text is read;
  raw-byte reads preserve invalid sequences. Rust materializes inline and borrowed
  string parts as owned UTF-8 `String` values, so they cannot outlive their backing
  storage accidentally. The emitter does not adopt arbitrary heap owners or pointers.
  The runtime root is shared, TLS is thread-local, and eligible stack word slots
  have scoped storage that is dropped on return or unwind. These use checked
  integer keys and byte offsets, with acquire loads and release stores on real
  atomic words. Native pointer operations, arbitrary runtime state slots, native
  scheduler hooks, and heap/copy performance counter accounting are not supported.
- **Scalars:** `u8`, `u16`, `u32`, `u64`, `i8`, `i16`, `i32`, `i64`, `bool`, `f32`, `f64`;
  checked and wrapping integer arithmetic, bitwise operators, checked/wrapping shifts,
  rotations, high-width multiply, count/zero/swap-byte integer intrinsics,
  comparisons, boolean operators, integer casts, and IEEE-754 floating-point arithmetic,
  comparisons, bitcasts (`to_bits`/`from_bits`), saturating float/integer conversions
  (NaN maps to zero), `f32`/`f64` widening and narrowing, and the `sqrt`, `abs`, `floor`,
  `ceil` and `trunc` intrinsics (which back `std.f64.round` and friends). Float literals
  and constants lower through `from_bits` with exact IEEE-754 bits, preserving signed zero,
  subnormals, infinities and NaN payloads. `std.f64.black_box` lowers to
  `std::hint::black_box`.
- **SIMD vectors and masks:** `simd<T, N>` lowers to `[T; N]` and `simd<bool, N>` masks to
  `[bool; N]` for lane scalars with Rust spellings (no `f16`). Supported operations cover
  checked raw and typed lane loads/stores (`load`/`store`, `load_slice`/`store_slice`),
  splat and array conversions, lane get, vector comparisons/logic/arithmetic/shifts/rotates,
  bitmask movemask/from_bitmask, select, swizzle, alignr, compress, saturating add/sub,
  reduce-add, popcount, byte widening, signed/unsigned dot and multiply-add, float lane
  math/FMA, and bitcast within the frontend's shape restrictions. Generated code uses
  explicit bounds assertions and little-endian byte conversions, preserving lane, width and
  endianness semantics under `#![forbid(unsafe_code)]`. `std.simd` wrappers lower through
  these operations.
- **Owned aggregates:** tuples and value `struct`s and `enum`s (default representation, non-linear,
  no interior mutability, non-recursive, no enum groups) with positional, named and unit
  payloads; construction, field reads/writes, consuming matches, explicit clone and move.
  `Option<T>` uses the same enum lowering.
- **Text, bytes and slices:** owned `str` (Rust `String`), literals, concatenation,
  equality, byte length, push, byte indexing, checked slicing with UTF-8 boundaries, and
  `view str` borrows. Text can lend a read-only `[u8]` without copying. Byte sub-slices
  check bounds but may split a UTF-8 character. The backend supports `buf<u8>` (Rust
  `Vec<u8>`), `buf<T>`/`Vec<T>` and `[T; N]`/`[T]` with scalar-like elements, including
  length, indexing, mutation, growth, truncation, sub-slices and checked little-endian
  `u32`/`u64` loads (`std.bytes.load_u32_le` / `std.bytes.load_u64_le`) plus
  `u16`/`u32`/`u64` stores (`std.bytes.store_*_le_slice`). Shortest `f64`/`f32`
  formatting (`std.text.push_f64_shortest`, `push_f64_shortest_compact`,
  `push_f32_shortest`) lowers through the same scalar and integer bit operations. Owned
  elements are stored in Rust `Option<T>` buffer and fixed-array slots so consuming
  iteration can move each item out, fixed-array literals of owned values lend their
  elements by index, and `buf_drop_from` releases the remaining items and frees the block.
  Non-owning elements support `buf_copy_bytes` (`copy_from_slice` / `copy_from_str` /
  `copy_within`), `buf_grow_u8` and `buf_truncate`; `std.Box.into_inner` lowers
  through `buf_pop` and `buf_drop_from`. Reading an owned element without taking it clones
  the stored element, matching native retained loads. The `runtime` fixtures cover the
  byte-buffer, owned-buffer drain, box and fixed-array paths.
- **Ownership and borrows:** read parameters lower to `&T` / `&str` / `&[T]`, mutable
  parameters to `&mut`, and `move` parameters own their value. Stores through a mutable
  parameter write through that reference, and a subslice whose destination is mutated lowers
  to a mutable slice. Explicit `.clone()` copies
  owners. Returned views and borrowed returns get explicit `<'a>` lifetimes derived from
  BIR return origins; returns that escape local storage are refused. Borrowed matches and
  pattern bindings keep shared loan cells for heap-bearing payloads and stage storable
  copied payloads in owned slot cells.
- **Closures and function values:** capturing closures (`A -> B`) lower to a shared `Rc` enum per
  canonical signature whose variants store their capture environments: read captures borrow `&T`,
  mutable captures use `RefCell<&mut T>` for `&mut` accesses, and non-owning `move` captures
  clone or copy their value (moving an owning heap value into a closure is refused). Function
  values (`fn(A) -> B`) lower to Rust `fn(...) -> ...` pointers in `Option<fn...>` registers
  and struct fields; named functions and non-capturing closures coerce to `fn` values and `fn`
  values can coerce to closure parameters. When a mutable receiver call has a closure capturing
  the receiver root, the receiver is cloned into a temporary and written back after the closure
  is dropped so safe Rust never aliases `&mut` with the shared capture. Capturing closures are
  non-escaping: returned capturing closures, stored closure fields and adapted fails-forwarding
  closures are refused with explicit diagnostics. The `runtime/closures` and
  `aggregate/function_values` fixtures cover closure captures, higher-order calls and function
  pointers.
- **Dedicated threads, atomics and heap runtime:** `std.sys.Thread.spawn` lowers to an OS
  thread that runs the entry closure's function pointer with the moved argument;
  `Thread.is_finished` checks completion and `Thread.join` waits for and returns the result.
  `Thread.Options` prechecking and the native spawn-failure `Err` path are not reproduced:
  a failed OS spawn runs the entry inline and returns `.Ok`. Single-scalar `@interior_mut`
  structs (`std.sync.Atomic<T>`) lower to `Arc<std::sync::atomic::Atomic*>`, and runtime
  cell/atomic/heap operations use checked region keys with real atomics. `SwapPlaces` lowers
  to sequential read/write swaps (cloning owned temporaries), `VolatileZero` zeroes slice
elements before `black_box`, and FIPS 180-4 `CryptoSha256Blocks` runs a pure-Rust SHA-256
block compressor. `AtomicAddr` of a scalar atomic/cell yields a shared runtime key so
`Cell<T>` works through borrowed parameters and shared copies. `Park`/wake use a
`Condvar`-backed table, and `RtAtomicAddI64`, `RtMemcpy`/`RtMemmove`/`RtMemcmp`,
`Crc32Ieee`, `CurrentTid`, `RtSlicePtr`, `RtSliceFromParts`, `RtJobParts`, and
region-backed `mmap`/`munmap`/`mprotect`/`posix_memalign` lower to safe Rust.
Self-recursive enum payloads are boxed (`Option<Box<Enum>>`) so generated types have finite
size; borrowed-return origin analysis runs a two-phase fixpoint so owned values constructed in
one branch do not poison the returned borrow.
- **Typed failures and static services:** `fails { ... }` rows lower to generated Rust
  error enums with `fail`, `?`, `try`/`catch` and `??`; `needs` calls resolved statically
  through `provide` and layers are specialized, including layer swaps and nested needs.

## Limitations

- **No `f16`:** `f16` types, literals, casts and SIMD lanes are refused; use `f32`/`f64`.
- **Unsupported language features:** general arena allocation, arbitrary raw memory, task
  pools/scheduling, general FFI, x60@budgetx60/contracts, and general host I/O or x60std.sysx60 services (including x60Stdiox60)
  are outside the MVP. A rejected foreign call (`CCall`) reports the C symbol and the calling
  Blood item. The `unsupported` fixture group keeps required rejections for fallible
  Stdio-dependent programs (an `f64` program, `Map` lookups and a tuple program); any BIR
  operation or type outside the implemented list fails emission with an explicit
  unsupported diagnostic.
- **Entry command shape:** `main` must take no parameters and return `u8` or `()`. An
  entry that declares `fails`/`needs` returns a result/service shape and is refused; exit
  status (or unit) is the MVP observation channel, so programs do not print.
- **Owned elements in containers:** buffers and slices of owned elements support
  indexed borrows, retained element reads cloned into owned registers, pushed/set items,
  consuming iteration and drop. Fills
  and repeats of owned elements, moving out of an indexed owned element (rather than
  consuming the whole buffer), buffer copies over owning elements, and const buffer sources
  are refused. Fixed-array literals of owned elements lower through optional element slots.
- **Nominal restrictions:** structs with interior mutability (unless they are all-word C
  records), and recursive, linear, repr or grouped enums, are refused. Structs of any
  representation with lowerable fields are emitted as Rust value types, including linear
  single-word handles (`std.os.Fd`, `std.os.DirFd`) and transparent word wrappers
  (`std.ffi.CSize`, `std.os.RawCPath`); `std.sys.CStat` keeps its 18 signed words and no
  Rust struct crosses the native ABI.
- **Borrowed values in aggregates and region addresses:** tuples, structs and enums whose
  fields carry borrowed slices or views (such as `Option<[u8]>` from
  `std.path.OsPath.file_name_in`) own every field: slices become `Vec<T>`/`Bytes`, strings
  become `Text`, and views of aggregates become owned aggregates. Generated aggregate types
  therefore carry no lifetime parameter, and a returned parser value never keeps a mutable
  borrow of its parser alive. Borrowed `str` locals in functions that return borrowed data
  stay borrowed (`Option<&str>`) when they are never mutated and are only assigned from
  borrowed text. Calls that mutate an aggregate while reading an overlapping place snapshot
  the read value first, while disjoint field borrows stay direct. Jumps to return-only
  forwarding blocks are emitted as early returns so each borrowed return is produced on a
  terminating path. Shared slice views in functions whose return carries no borrowed data use
  owned snapshot storage (`Vec<T>`), and borrow-clearing stores are emitted only for cells
  whose generated Rust storage actually holds a reference. Raw host pointers are still not
  values: `AT_PLATFORM`, `RawCPath`, `CNameStack256` and `std.bytes.Bytes` path headers
  are served through checked region keys and offsets, never host pointers. Library-backed
  Vein/Artery calls go through the audited native bridge described in the host boundary
  section; symbols outside that allowlist remain explicit refusals.
- **Strict ownership lowering:** implicit copies of owned values, moves from borrowed
  places, mutation through shared borrows, and owned stores from arbitrary borrowed views
  are refused rather than silently cloned. Borrowed text copied into an owned `str`
  lowers to an explicit `Text::from` copy. Use explicit `.clone()` (or pass the owner by
  `move`).
- **No std library beyond lowered operations:** only operations the MVP lowers are
  available; ordinary std functions that do not reduce to these BIR operations are
  rejected. Generated Rust may emit harmless `rustc` warnings (unused helpers, unreachable
  match arms); compilation still succeeds under `-F unsafe-code`.
- **Build flag combinations:** `--emit=rust` requires `-o OUT`, emits one executable
  program source, and refuses incompatible flags (`--emit-ir`, `--lto`, `--pgo`,
  `--opt`, `--strip-blame`, `--no-fallback`, sanitizers, `--symbols`,
  `--state-type`, `--emit-header`, `--wasm-stack-size`). It is not a Cargo crate
  generator and emits no unsafe code.

## Offline build

Choose a scratch directory and build a fresh compiler from this checkout (Clang 16+ must be
on `PATH` or in `BLOOD_CC`):

    export WORK=$(mktemp -d)
    blood build --dev --offline blood.drive.main -o "$WORK/blood-new"

To compile programs outside the checkout without network access, seal the local `std/`
once into a K2 sysroot, then set `BLOOD_STD_STORE` for later commands:

    BLOOD_STD_STORE=0 "$WORK/blood-new" build --std-store "$WORK/std"
    export BLOOD_STD_STORE="$WORK/std"

The harness commands below use that sysroot and an explicit rustc with a host std
library:

    export RUSTC=/path/to/rustc
    bash tests/rust-backend/smoke/run.sh "$WORK/blood-new"
    bash tests/rust-backend/diff/run.sh --blood "$WORK/blood-new" --rustc "$RUSTC" \
      --emit-rust --groups scalar,control,aggregate,effects,borrow,runtime,unsupported

`smoke/run.sh` emits and compares five fixtures (scalar arithmetic and bits, floating-point
arithmetic, closures and argv text), requires distinct Rust sources and rustc
`-F unsafe-code`, compares native and Rust exit status/stdout/stderr, and requires an `f16`
fixture to be refused with no partial output. `diff/run.sh` runs all seven
MVP groups (including expected rejections) and fails on any missing output, mismatch,
timeout, skip or accepted unsupported case. See the
[differential harness README](../tests/rust-backend/diff/README.md) for options and the
adapter contract.

## Reproducible example

Create a package and source file under the same scratch directory:

    mkdir -p "$WORK/app"
    cat > "$WORK/app/package.blood" <<'EOF'
    Package { name: "app", entry: "app.main" }
    EOF
    cat > "$WORK/app/main.blood" <<'EOF'
    namespace app;

    pub struct Pair {
      pub a: u64
      pub b: u64
    }

    priv struct TooBig {
      pub got: u64
    }

    priv fn add(a: u64, b: u64) -> u64 fails { TooBig } {
      let sum = a + b
      if sum > 100 { fail TooBig { got: sum } } else { sum }
    }

    priv fn swap_sum(p: Pair) -> u64 { p.a * 10 + p.b }

    pub fn main() -> u8 {
      let p = Pair { a: 3, b: 4 }
      let xs: Vec<u64> = [p.a, p.b]
      let total = 0
      for x in xs { total += x }
      let ok = add(total, 2) ?? 0
      let caught = add(200, 1) catch { TooBig { got } => got }
      if ok == 9 && caught == 201 && swap_sum(p) == 34 { 42 } else { 0 }
    }
    EOF

Emit Rust, compile with `-F unsafe-code`, and run (repeat the run to observe deterministic
output):

    cd "$WORK/app"
    "$WORK/blood-new" build --dev --offline --emit=rust app.main -o app.rs
    rustc -F unsafe-code --edition 2021 app.rs -o app
    ./app; echo "exit=$?"
    ./app; echo "exit=$?"

Both runs exit with status 42 (`exit=42`). For comparison, the unchanged native backend
produces the same status:

    "$WORK/blood-new" build --dev --offline app.main -o app-native
    ./app-native; echo "exit=$?"

`app.rs` contains no unsafe code, and the generated program has no stdout or stderr of
its own. (The compiler prints `emit-rust: ... bytes -> ...`; `rustc` may print warnings.)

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

The Linux stdio path has dedicated bindings for write, pthread_sigmask,
sigpending and a zero-timeout SIGPIPE wait. Only the matching standard-library
call sites can use those bindings. The host borrows exactly the slice extent,
marshals fixed-size signal sets, and returns errno separately when requested.
The Blood code still decides when to retry a write, drain a signal and unmask.
These primitives alone do not provide general Stdio or scheduler support.

Not covered by this boundary: process spawn (`artery_sys_spawn_sh`,
`artery_sys_spawn_shell`), desktop-app launch/scan, PAM, D-Bus, keymap memfd and
surface-blitting/rendering calls remain explicit unsupported-CCall refusals.

For programs using these bindings, generate the trusted crate from the checkout
(never from application input), review it, then link it separately:

    blood run --offline tools/gen-rust-host.blood > "$WORK/host.rs"
    rustc --edition 2021 --test "$WORK/host.rs" -o "$WORK/host-tests"
    "$WORK/host-tests"
    rustc --edition 2021 --crate-name blood_rust_host --crate-type rlib \
        "$WORK/host.rs" -o "$WORK/libblood_rust_host.rlib"
    rustc -F unsafe-code --edition 2021 OUT.rs \
        --extern blood_rust_host="$WORK/libblood_rust_host.rlib" -o program

The host crate alone contains foreign declarations and unsafe calls. It requires
glibc's live C standard streams: no native component may close or rebind them.
Only libc sees its own stream pointers, and every `i32` is a valid Linux C exit
status argument. The application cannot pass a pointer or choose a C symbol.

The host crate's own test suite (compiled with `rustc --test`) exercises every wrapper
against the kernel: flags, errno mapping, descriptor ownership, inotify events,
listen/accept/peercred, file modes and atomic writes, process wait/kill and the async
status worker. `bash tests/rust-backend/host/run.sh BLOOD_BIN` generates the crate, runs
that suite, builds the rlib, and compiles/runs the focused fixtures in
`tests/rust-backend/host/fixtures/` with `-F unsafe-code`, including a refusal case.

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
  through `buf_pop` and `buf_drop_from`. The `runtime` fixtures cover the byte-buffer,
  owned-buffer drain, box and fixed-array paths.
- **Ownership and borrows:** read parameters lower to `&T` / `&str` / `&[T]`, mutable
  parameters to `&mut`, and `move` parameters own their value. Explicit `.clone()` copies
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
- **Typed failures and static services:** `fails { ... }` rows lower to generated Rust
  error enums with `fail`, `?`, `try`/`catch` and `??`; `needs` calls resolved statically
  through `provide` and layers are specialized, including layer swaps and nested needs.

## Limitations

- **No `f16`:** `f16` types, literals, casts and SIMD lanes are refused; use `f32`/`f64`.
- **Unsupported language features:** general arena allocation, arbitrary raw memory, threads/tasks,
  general FFI, x60@budgetx60/contracts, and general host I/O or x60std.sysx60 services (including x60Stdiox60)
  are outside the MVP. A rejected foreign call (`CCall`) reports the C symbol and the calling
  Blood item. The `unsupported` fixture group keeps required rejections for fallible
  Stdio-dependent programs (an `f64` program, `Map` lookups and a tuple program); any BIR
  operation or type outside the implemented list fails emission with an explicit
  unsupported diagnostic.
- **Entry command shape:** `main` must take no parameters and return `u8` or `()`. An
  entry that declares `fails`/`needs` returns a result/service shape and is refused; exit
  status (or unit) is the MVP observation channel, so programs do not print.
- **Owned elements in containers:** buffers and slices of owned elements support
  indexed borrows and explicit clones, pushed/set items, consuming iteration and drop. Fills
  and repeats of owned elements, moving out of an indexed owned element (rather than
  consuming the whole buffer), buffer copies over owning elements, and const buffer sources
  are refused. Fixed-array literals of owned elements lower through optional element slots.
- **Nominal restrictions:** structs with explicit `@repr`, linear resources or interior
  mutability, and recursive, linear, repr or grouped enums, are refused.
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

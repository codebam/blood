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
`artery_sys_flush_stdio() -> void` calls C `fflush(stdout)` then `fflush(stderr)`,
ignoring both results; `artery_sys_exit_now(i32) -> void` calls `_exit` without
another flush, destructors or `atexit` handlers. Neither operation uses Rust's
stream buffers or normal process exit.

For Unix-domain sockets, `artery_sys_unix_connect` borrows a checked C string
for one call, creates a close-on-exec socket, retries interrupted connects and
returns the descriptor or negative errno. The crate owns successful sockets;
`artery_sys_fd_close` consumes an owned socket once and never retries close.
Negative descriptors are ignored, and unknown nonnegative descriptors return
`-EBADF` rather than closing an unrelated Rust file. This is not a general
mechanism for importing raw descriptors.

The Linux stdio path has dedicated bindings for write, pthread_sigmask,
sigpending and a zero-timeout SIGPIPE wait. Only the matching standard-library
call sites can use those bindings. The host borrows exactly the slice extent,
marshals fixed-size signal sets, and returns errno separately when requested.
The Blood code still decides when to retry a write, drain a signal and unmask.
These primitives alone do not provide general Stdio or scheduler support.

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

`smoke/run.sh` emits and compares three scalar fixtures (including floating-point
arithmetic), requires distinct Rust sources and rustc `-F unsafe-code`, compares native and
Rust exit status/stdout/stderr, and requires an `f16` fixture to be refused with no partial
output. `diff/run.sh` runs all seven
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

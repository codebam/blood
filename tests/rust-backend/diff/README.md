# Rust backend differential harness

tests/rust-backend/diff/run.sh is a fixture-driven harness that compares the native Blood
reference with Rust emitted for the same fixture. It lives entirely under
tests/rust-backend/diff/ and never edits the compiler or falls back to native execution
for the Rust side. See [docs/rust-backend.md](../../../docs/rust-backend.md) for the
supported MVP subset, limitations and a worked example.

## Quick start

    bash tests/rust-backend/diff/run.sh --native-only
    bash tests/rust-backend/diff/run.sh --self-test
    bash tests/rust-backend/diff/run.sh --list

Differential mode is opt-in. Point it at a compiler that supports `build --emit=rust`:

    bash tests/rust-backend/diff/run.sh --blood /path/to/blood --rustc /path/to/rustc --emit-rust --groups scalar,control,aggregate

`--emit-rust` stages each standalone fixture as a temporary one-file package for the
build command. The native reference still runs the original script. To exercise a
different CLI adapter, use:

    bash tests/rust-backend/diff/run.sh --blood /path/to/blood --rustc /path/to/rustc --emit-adapter /path/to/emit_adapter.sh --groups scalar,control,aggregate

Without either emitter option, differential mode exits 2 instead of pretending the backend ran;
--native-only only proves the native reference fixtures run.

## Fixtures and groups

Fixtures are standalone .blood scripts under fixtures/, one directory per group:

| Group | Focus |
|---|---|
| scalar | u64 and i64 arithmetic, comparisons, booleans, entry exit status, bit intrinsics, SIMD lanes/masks, float lane math |
| control | if/else arms, stateful loops, while loops, direct/nested calls |
| aggregate | owned structs, enum payloads, consuming matches and function values |
| effects | fails sets, fail, catch, ?? defaults, needs propagation |
| borrow | slice read borrows, mut borrows, move and clone |
| runtime | Vec growth/iteration, string interpolation, Option, fixed arrays, closures |
| unsupported | valid native Blood the Rust backend must explicitly reject |

Current examples: a Stdio-dependent float program, Map lookups and tuples.

All supported fixtures use exit statuses as result oracles so they do not require Stdio
or string formatting. All fixtures must have deterministic stdout/stderr (which may be
empty) and exit with a declared status. Header metadata in the fixture sets the expected
native status (default 0):

    // diff: expect-exit 7

A fixture with that directive must compile natively and exit with status 7; any other
outcome is a harness failure. A fixture can also declare:

    // diff: expect-rust unsupported

to require an explicit Rust-emitter rejection even when it lives in a supported group;
this lets later work add expected-rejection cases inside its own group directory.
Fixture source files are run as standalone scripts with no package/workspace membership
required.

The unsupported group holds valid Blood programs (for example a Stdio-dependent float
program, Map lookups and tuples) that exercise native behavior but are expected to be
rejected by the Rust emitter; closure and function-value fixtures live in the `runtime` and
`aggregate` groups. Native mode still runs and validates every fixture like any other.

Use --groups (comma-separated) and --only (exact name, group/name or shell glob; repeatable
and comma-separated) to narrow the run. Selecting zero fixtures always fails with exit 2
and an explicit empty-selection error, so no vacuous pass is possible.

## Native reference

For every selected fixture the harness runs, from the repository root:

    blood run --dev --offline <fixture.blood>

Clang is exported as BLOOD_CC and its directory is prepended to PATH because native Blood
builds need Clang 16+. Tool discovery order:

- Blood: --blood, $BLOOD, blood on PATH, then $HOME/.blood/bin/blood.
- Clang: --clang, $BLOOD_CC, clang on PATH, then an installed
  /nix/store/*-clang-wrapper-*/bin/clang.
- rustc: --rustc, $RUSTC, rustc on PATH, then an installed
  /nix/store/*rustc-wrapper*/bin/rustc or /nix/store/*-rustc-[0-9]*/bin/rustc. Automatic
  discovery skips installations without a host std library.

Native stdout, stderr and exit status are captured separately; the native exit status is
checked against the declared expect-exit value. A native compile failure, unexpected status,
missing tool or native timeout is a failure, not a skip.

## Emit adapter contract

--emit-adapter PATH names an executable invoked as:

    PATH <fixture.blood> <out.rs>

with DIFF_BLOOD, DIFF_FIXTURE, DIFF_OUT, DIFF_GROUP, DIFF_NAME and DIFF_REPO_ROOT in the
environment and the repository root as working directory. The adapter isolates a custom
compiler CLI from the harness. Use `--emit-rust` rather than an adapter for the standard CLI.

Supported fixture groups:

1. The adapter must exit 0 and leave a non-empty Rust source file at <out.rs>.
2. The harness compiles it with rustc -F unsafe-code --edition 2021 <out.rs> -o <binary>.
3. The emitted binary runs with its own timeout; stdout and stderr must match the native
   reference byte-for-byte and the exit status must match exactly.

Unsupported fixtures:

1. The adapter must exit nonzero, print a diagnostic on stderr, and leave no <out.rs> file
   behind (explicit rejection without partial output).
2. Exit 0, a missing diagnostic, a timeout, or any partial output file fails the run.
3. The harness then counts the fixture as rejected, not matched; no Rust binary is built.

Any mismatch (status, stdout or stderr) fails with a unified diff of the differing stream.
Emit failures, rustc failures, missing outputs and timeouts all fail distinctly. The harness
never treats an absent or rejecting backend as a pass for supported groups.

## Timeouts and exit codes

| Option | Default | Applies to |
|---|---|---|
| --native-timeout SEC | 60 | blood run (compile + run) per fixture |
| --compile-timeout SEC | 60 | emit adapter invocation and rustc |
| --timeout SEC | 10 | emitted Rust program execution |

GNU timeout runs each stage; status 124/137 is classified as a timeout failure. No fixture
exits 124/137, so normal status comparison is unaffected.

Exit status: 0 all checks passed; 1 fixture failure (mismatch, timeout, native/emit/rustc/
program error, unsupported fixture accepted, invalid metadata); 2 usage, missing tool or
adapter, or empty selection.

Summary counts: selected (fixtures selected), native_ok (native reference passed), matched
(Rust output matched native), rejected (unsupported cases explicitly rejected), failed (all
failures, native or Rust side). Use --list to enumerate the exact current suite; adding a
fixture is just a new .blood file in the right group directory.

## Self-test

--self-test builds a temporary synthetic fixture tree and stub compiler/adapter scripts
(including a real rustc compile of the emitted Rust program) and checks that the harness:

- passes a synthetic matching case (status, stdout and stderr equal);
- fails on stdout, stderr and status mismatches with the right classification;
- fails on a native or Rust execution timeout;
- fails on empty selection and on missing --emit-adapter;
- counts an explicit unsupported rejection in the unsupported group and via the
  expect-rust unsupported metadata directive, and fails if such a fixture is accepted.

The self-test is a harness check only; it is clearly labelled synthetic and is not evidence
that a real Rust backend works. Run --native-only and differential mode against real
fixtures for that.

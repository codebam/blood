#!/usr/bin/env bash
# Differential test harness: native Blood reference vs Rust backend emission.
# See README.md in this directory for the fixture and adapter contract.

set -u
set -o pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
SELF_PATH="$SCRIPT_DIR/$(basename "${BASH_SOURCE[0]}")"
ALL_GROUPS=(scalar control aggregate effects borrow runtime unsupported)

MODE="diff"
SELF_TEST=0
LIST_ONLY=0
KEEP_WORK=0
VERBOSE=0
FIXTURES_ARG="$SCRIPT_DIR/fixtures"
BLOOD_ARG=""
EMIT_RUST=0
CLANG_ARG=""
RUSTC_ARG=""
ADAPTER_ARG=""
GROUPS_ARG=""
ONLY_PATTERNS=()
RUN_TIMEOUT=10
NATIVE_TIMEOUT=60
COMPILE_TIMEOUT=60
SELFTEST_TMP=""
TIMEOUT_BIN=""

usage() {
  cat <<'USAGE'
Usage: bash tests/rust-backend/diff/run.sh [OPTIONS]

Fixture-driven differential harness for the Rust backend. Each selected fixture
is built and run natively as the reference; in differential mode an emit
adapter produces Rust, rustc compiles it with -F unsafe-code, the binary runs,
and stdout, stderr and exit status must match the native reference exactly.

Modes (default is differential):
  --native-only            Build and run native references only; no Rust backend.
  --self-test              Run harness self-tests with synthetic fixtures and
                           stub compiler/adapter scripts; does not test a real
                           Rust backend.
  --list                   List selected fixtures as group/name and exit.

Tool paths and adapter:
  --blood PATH             Native Blood compiler (default: $BLOOD, PATH,
                           then $HOME/.blood/bin/blood).
  --clang PATH             Clang for native builds (default: $BLOOD_CC, PATH,
                           then an installed nix-store clang wrapper).
  --rustc PATH             rustc for emitted Rust (default: $RUSTC, PATH, then
                           an installed nix-store rustc).
  --emit-rust              Use --blood with build --emit=rust for the Rust side.
  --emit-adapter PATH      Executable invoked as PATH <fixture.blood> <out.rs>.
                           Required in differential mode. It receives
                           DIFF_BLOOD, DIFF_FIXTURE, DIFF_OUT, DIFF_GROUP,
                           DIFF_NAME and DIFF_REPO_ROOT in the environment.
                           Supported fixture: exit 0 and write <out.rs>.
                           Unsupported fixture (group unsupported): exit
                           nonzero, print a diagnostic on stderr, and do not
                           create <out.rs>.

Selection:
  --fixtures DIR           Fixture root (default: tests/rust-backend/diff/fixtures).
  --groups LIST            Comma-separated groups (default: all). Known groups:
                           scalar, control, aggregate, effects, borrow,
                           runtime, unsupported.
  --only PATTERN           Match fixture name or group/name (shell glob allowed).
                           Repeatable and comma-separated values allowed.

Timeouts and output:
  --timeout SEC            Rust program execution timeout (default: 10).
  --native-timeout SEC     Native blood run compile+run timeout (default: 60).
  --compile-timeout SEC    Emit adapter and rustc timeout (default: 60).
  --keep                   Keep the temporary work directory and print its path.
  --verbose                Print the native command before running it.
  -h, --help               Show this help.

Fixture metadata: a header comment "// diff: expect-exit N" (default 0) sets
 the native expected exit status; the fixture still prints normally via stdout
and stderr. A header comment "// diff: expect-rust unsupported" marks a fixture
as expected to be rejected by the Rust emitter (the unsupported group always
does). Differential mode counts such fixtures as "rejected" only when the
adapter explicitly rejects them; supported fixtures must match native
byte-for-byte on stdout and stderr and exactly on exit status.

Exit status: 0 all checks pass; 1 fixture failure (mismatch, timeout, native/
emit/rustc/program error); 2 usage, configuration, or empty fixture selection.
USAGE
}

die() {
  printf 'error: %s' "$1" >&2
  echo >&2
  exit 2
}

is_uint() {
  case "$1" in
    ''|*[!0-9]*) return 1 ;;
  esac
  [ "$1" -gt 0 ] 2>/dev/null
}

abs_tool_path() {
  local p="$1"
  if [[ "$p" == */* ]]; then
    if [[ "$p" != /* ]]; then
      local dir base
      dir="$(cd "$(dirname "$p")" 2>/dev/null && pwd)" || return 1
      base="$(basename "$p")"
      printf '%s/%s' "$dir" "$base"
      echo
    else
      printf '%s' "$p"
      echo
    fi
  else
    printf '%s' "$p"
    echo
  fi
}

resolve_executable() {
  local p="$1"
  [ -n "$p" ] || return 1
  if [[ "$p" == */* ]]; then
    if [ -x "$p" ]; then
      printf '%s' "$p"
      echo
      return 0
    fi
    return 1
  fi
  local found
  found="$(command -v "$p" 2>/dev/null || true)"
  if [ -n "$found" ] && [ -x "$found" ]; then
    printf '%s' "$found"
    echo
    return 0
  fi
  return 1
}

discover_blood() {
  local raw p
  raw="$BLOOD_ARG"
  if [ -z "$raw" ] && [ -n "${BLOOD:-}" ]; then
    raw="$BLOOD"
  fi
  if [ -n "$raw" ]; then
    p="$(abs_tool_path "$raw")" || return 1
    resolve_executable "$p" || return 1
    return 0
  fi
  if command -v blood >/dev/null 2>&1; then
    command -v blood
    return 0
  fi
  if [ -n "${HOME:-}" ] && [ -x "$HOME/.blood/bin/blood" ]; then
    printf '%s' "$HOME/.blood/bin/blood"
    echo
    return 0
  fi
  return 1
}

discover_clang() {
  local raw p cand
  raw="$CLANG_ARG"
  if [ -z "$raw" ] && [ -n "${BLOOD_CC:-}" ]; then
    raw="$BLOOD_CC"
  fi
  if [ -n "$raw" ]; then
    p="$(abs_tool_path "$raw")" || return 1
    resolve_executable "$p" || return 1
    return 0
  fi
  if command -v clang >/dev/null 2>&1; then
    command -v clang
    return 0
  fi
  cand="$(ls -d /nix/store/*-clang-wrapper-*/bin/clang 2>/dev/null | sort -V | tail -n 1 || true)"
  if [ -n "$cand" ] && [ -x "$cand" ]; then
    printf '%s' "$cand"
    echo
    return 0
  fi
  return 1
}

rustc_has_std() {
  local cand="$1" sysroot=""
  [ -n "$cand" ] && [ -x "$cand" ] || return 1
  sysroot="$("$cand" --print sysroot 2>/dev/null || true)"
  [ -n "$sysroot" ] && ls "$sysroot"/lib/rustlib/*/lib/libstd-*.rlib >/dev/null 2>&1
}

discover_rustc() {
  local raw p cand
  raw="$RUSTC_ARG"
  if [ -z "$raw" ] && [ -n "${RUSTC:-}" ]; then
    raw="$RUSTC"
  fi
  if [ -n "$raw" ]; then
    p="$(abs_tool_path "$raw")" || return 1
    resolve_executable "$p" || return 1
    return 0
  fi
  if command -v rustc >/dev/null 2>&1; then
    p="$(command -v rustc)"
    if rustc_has_std "$p"; then
      printf '%s' "$p"
      echo
      return 0
    fi
  fi
  for cand in $(ls -d /nix/store/*rustc-wrapper*/bin/rustc /nix/store/*-rustc-[0-9]*/bin/rustc 2>/dev/null | sort -V); do
    if rustc_has_std "$cand"; then
      printf '%s' "$cand"
      echo
      return 0
    fi
  done
  return 1
}

run_self_test() {
  local rustc_bin="$1"
  local tmp logs stub_blood stub_adapter stub_clang
  local checks_passed=0 checks_failed=0
  tmp="$(mktemp -d "${TMPDIR:-/tmp}/blood-diff-selftest.XXXXXX")" || {
    printf 'self-test: cannot create temporary directory' >&2
    echo >&2
    return 2
  }
  SELFTEST_TMP="$tmp"
  trap 'rm -rf -- "$SELFTEST_TMP"' EXIT
  logs="$tmp/logs"
  mkdir -p "$logs" "$tmp/fixtures/scalar" "$tmp/fixtures/unsupported"
  stub_blood="$tmp/stub_blood"
  stub_adapter="$tmp/stub_adapter"
  stub_clang="$tmp/stub_clang"

  echo 'SELF-TEST: synthetic fixture harness checks only; not a Rust backend verdict.'

  cat > "$tmp/fixtures/scalar/match_case.blood" <<'FX'
// diff: expect-exit 3
pub fn main() -> u8 {
  3
}
FX
  cat > "$tmp/fixtures/scalar/mismatch_stdout.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/scalar/mismatch_stderr.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/scalar/mismatch_status.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/scalar/timeout_case.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/scalar/native_timeout_case.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/scalar/directive_unsupported.blood" <<'FX'
// diff: expect-exit 0
// diff: expect-rust unsupported
pub fn main() {}
FX
  cat > "$tmp/fixtures/unsupported/reject_case.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX
  cat > "$tmp/fixtures/unsupported/accept_case.blood" <<'FX'
// diff: expect-exit 0
pub fn main() {}
FX

  cat > "$stub_blood" <<'STUB'
#!/usr/bin/env bash
set -u
last=""
for a in "$@"; do last="$a"; done
name="$(basename "$last" .blood)"
case "$name" in
  match_case)
    printf 'ok-out'; echo
    printf 'ok-err' >&2; echo >&2
    exit 3
    ;;
  mismatch_stdout)
    printf 'native-out'; echo
    printf 'same-err' >&2; echo >&2
    exit 0
    ;;
  mismatch_stderr)
    printf 'same-out'; echo
    printf 'native-err' >&2; echo >&2
    exit 0
    ;;
  mismatch_status)
    printf 'same-out'; echo
    printf 'same-err' >&2; echo >&2
    exit 0
    ;;
  timeout_case)
    printf 'native-out'; echo
    printf 'native-err' >&2; echo >&2
    exit 0
    ;;
  native_timeout_case)
    sleep 30
    exit 0
    ;;
  reject_case|accept_case|directive_unsupported)
    printf 'valid-native'; echo
    exit 0
    ;;
  *)
    printf 'stub blood: unknown fixture %s' "$name" >&2; echo >&2
    exit 99
    ;;
esac
STUB
  chmod +x "$stub_blood"

  cat > "$stub_adapter" <<'STUB'
#!/usr/bin/env bash
set -u
fixture="$1"
out="$2"
name="$(basename "$fixture" .blood)"
case "$name" in
  match_case)
    cat > "$out" <<'RS'
fn main() {
    println!("ok-out");
    eprintln!("ok-err");
    std::process::exit(3);
}
RS
    exit 0
    ;;
  mismatch_stdout)
    cat > "$out" <<'RS'
fn main() {
    println!("rust-out");
    eprintln!("same-err");
}
RS
    exit 0
    ;;
  mismatch_stderr)
    cat > "$out" <<'RS'
fn main() {
    println!("same-out");
    eprintln!("rust-err");
}
RS
    exit 0
    ;;
  mismatch_status)
    cat > "$out" <<'RS'
fn main() {
    println!("same-out");
    eprintln!("same-err");
    std::process::exit(4);
}
RS
    exit 0
    ;;
  timeout_case)
    cat > "$out" <<'RS'
fn main() {
    std::thread::sleep(std::time::Duration::from_secs(30));
}
RS
    exit 0
    ;;
  reject_case|directive_unsupported)
    printf 'error: unsupported fixture %s' "$name" >&2; echo >&2
    exit 3
    ;;
  accept_case)
    cat > "$out" <<'RS'
fn main() {
    println!("valid-native");
}
RS
    exit 0
    ;;
  *)
    printf 'stub adapter: unknown fixture %s' "$name" >&2; echo >&2
    exit 99
    ;;
esac
STUB
  chmod +x "$stub_adapter"

  cat > "$stub_clang" <<'STUB'
#!/usr/bin/env bash
exit 0
STUB
  chmod +x "$stub_clang"

  self_expect() {
    local label="$1" want_rc="$2" want_pat="$3"
    shift 3
    local log="$logs/$label.log"
    local got_rc=0
    bash "$SELF_PATH" "$@" >"$log" 2>&1
    got_rc=$?
    if [ "$got_rc" -ne "$want_rc" ]; then
      printf '[self-test FAIL] %s: exit %s (want %s); log:' "$label" "$got_rc" "$want_rc"
      echo
      tail -n 25 -- "$log" | sed 's/^/  | /'
      checks_failed=$((checks_failed + 1))
      return 1
    fi
    if ! grep -Fq -- "$want_pat" "$log"; then
      printf '[self-test FAIL] %s: output lacks %s; log:' "$label" "$want_pat"
      echo
      tail -n 25 -- "$log" | sed 's/^/  | /'
      checks_failed=$((checks_failed + 1))
      return 1
    fi
    printf '[self-test ok] %s (exit %s)' "$label" "$got_rc"
    echo
    checks_passed=$((checks_passed + 1))
    return 0
  }

  local common
  common=(--fixtures "$tmp/fixtures" --blood "$stub_blood" --clang "$stub_clang" --rustc "$rustc_bin")

  self_expect native_reference 0 'native-only: PASS' --fixtures "$tmp/fixtures" --blood "$stub_blood" --clang "$stub_clang" --native-only --groups scalar --only match_case --native-timeout 5

  self_expect match_control 0 'matched=1' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only match_case --timeout 5 --native-timeout 5 --compile-timeout 30

  self_expect mismatch_stdout 1 'MISMATCH (stdout' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only mismatch_stdout --timeout 5 --native-timeout 5 --compile-timeout 30

  self_expect mismatch_stderr 1 'MISMATCH (stderr' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only mismatch_stderr --timeout 5 --native-timeout 5 --compile-timeout 30

  self_expect mismatch_status 1 'MISMATCH (status' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only mismatch_status --timeout 5 --native-timeout 5 --compile-timeout 30

  self_expect rust_timeout 1 'TIMEOUT' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only timeout_case --timeout 1 --native-timeout 5 --compile-timeout 30

  self_expect native_timeout 1 'TIMEOUT native' --fixtures "$tmp/fixtures" --blood "$stub_blood" --clang "$stub_clang" --native-only --groups scalar --only native_timeout_case --native-timeout 1

  self_expect empty_selection 2 'empty fixture selection' --fixtures "$tmp/fixtures" --blood "$stub_blood" --clang "$stub_clang" --native-only --groups scalar --only no_such_fixture

  self_expect missing_adapter 2 'requires --emit-adapter' --fixtures "$tmp/fixtures" --blood "$stub_blood" --clang "$stub_clang" --rustc "$rustc_bin" --groups scalar --only match_case

  self_expect unsupported_reject 0 'rejected=1' "${common[@]}" --emit-adapter "$stub_adapter" --groups unsupported --only reject_case

  self_expect directive_unsupported 0 'rejected=1' "${common[@]}" --emit-adapter "$stub_adapter" --groups scalar --only directive_unsupported

  self_expect unsupported_accept 1 'ACCEPTED' "${common[@]}" --emit-adapter "$stub_adapter" --groups unsupported --only accept_case

  printf 'self-test: %s passed, %s failed' "$checks_passed" "$checks_failed"
  echo
  if [ "$checks_failed" -ne 0 ]; then
    return 1
  fi
  echo 'self-test: PASS (synthetic harness checks; not a Rust backend verdict)'
  return 0
}

# Parse long options, normalizing --opt=value into two arguments.
if [ "$#" -gt 0 ]; then
  NEW_ARGS=()
  for arg in "$@"; do
    case "$arg" in
      --blood=*|--clang=*|--rustc=*|--emit-adapter=*|--fixtures=*|--groups=*|--only=*|--timeout=*|--native-timeout=*|--compile-timeout=*)
        NEW_ARGS+=("${arg%%=*}" "${arg#*=}")
        ;;
      *)
        NEW_ARGS+=("$arg")
        ;;
    esac
  done
  set -- "${NEW_ARGS[@]}"
fi

while [ "$#" -gt 0 ]; do
  case "$1" in
    --blood)
      [ "$#" -ge 2 ] || die '--blood needs a value'
      BLOOD_ARG="$2"
      shift 2
      ;;
    --clang)
      [ "$#" -ge 2 ] || die '--clang needs a value'
      CLANG_ARG="$2"
      shift 2
      ;;
    --rustc)
      [ "$#" -ge 2 ] || die '--rustc needs a value'
      RUSTC_ARG="$2"
      shift 2
      ;;
    --emit-rust)
      EMIT_RUST=1
      shift
      ;;
    --emit-adapter)
      [ "$#" -ge 2 ] || die '--emit-adapter needs a value'
      ADAPTER_ARG="$2"
      shift 2
      ;;
    --fixtures)
      [ "$#" -ge 2 ] || die '--fixtures needs a value'
      FIXTURES_ARG="$2"
      shift 2
      ;;
    --groups)
      [ "$#" -ge 2 ] || die '--groups needs a value'
      if [ -z "$GROUPS_ARG" ]; then
        GROUPS_ARG="$2"
      else
        GROUPS_ARG="$GROUPS_ARG,$2"
      fi
      shift 2
      ;;
    --only)
      [ "$#" -ge 2 ] || die '--only needs a value'
      only_parts=()
      IFS=',' read -r -a only_parts <<< "$2"
      for pat in "${only_parts[@]}"; do
        if [ -n "$pat" ]; then
          ONLY_PATTERNS+=("$pat")
        fi
      done
      shift 2
      ;;
    --timeout)
      [ "$#" -ge 2 ] || die '--timeout needs a value'
      RUN_TIMEOUT="$2"
      shift 2
      ;;
    --native-timeout)
      [ "$#" -ge 2 ] || die '--native-timeout needs a value'
      NATIVE_TIMEOUT="$2"
      shift 2
      ;;
    --compile-timeout)
      [ "$#" -ge 2 ] || die '--compile-timeout needs a value'
      COMPILE_TIMEOUT="$2"
      shift 2
      ;;
    --native-only)
      MODE="native"
      shift
      ;;
    --self-test)
      SELF_TEST=1
      shift
      ;;
    --list)
      LIST_ONLY=1
      shift
      ;;
    --keep)
      KEEP_WORK=1
      shift
      ;;
    --verbose|-v)
      VERBOSE=1
      shift
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    --)
      shift
      break
      ;;
    -*)
      die "unknown option: $1 (try --help)"
      ;;
    *)
      die "unexpected argument: $1 (try --help)"
      ;;
  esac
done
if [ "$#" -gt 0 ]; then
  die "unexpected argument: $1 (try --help)"
fi

is_uint "$RUN_TIMEOUT" || die '--timeout must be a positive integer'
is_uint "$NATIVE_TIMEOUT" || die '--native-timeout must be a positive integer'
is_uint "$COMPILE_TIMEOUT" || die '--compile-timeout must be a positive integer'

if [ "$SELF_TEST" -eq 1 ]; then
  SELFTEST_RUSTC="$(discover_rustc)" || die 'rustc not found or not executable (use --rustc PATH or set RUSTC)'
  run_self_test "$SELFTEST_RUSTC"
  exit $?
fi

FIXTURES_DIR="$(cd "$FIXTURES_ARG" 2>/dev/null && pwd)" || die "fixtures directory not found: $FIXTURES_ARG"

ACTIVE_GROUPS=()
if [ -z "$GROUPS_ARG" ]; then
  ACTIVE_GROUPS=("${ALL_GROUPS[@]}")
else
  req_groups=()
  IFS=',' read -r -a req_groups <<< "$GROUPS_ARG"
  for g in "${req_groups[@]}"; do
    [ -n "$g" ] || continue
    known_ok=0
    for known in "${ALL_GROUPS[@]}"; do
      if [ "$g" = "$known" ]; then
        known_ok=1
        break
      fi
    done
    if [ "$known_ok" -eq 0 ]; then
      die "unknown group: $g (expected one of: ${ALL_GROUPS[*]})"
    fi
  done
  for known in "${ALL_GROUPS[@]}"; do
    for g in "${req_groups[@]}"; do
      if [ "$g" = "$known" ]; then
        ACTIVE_GROUPS+=("$known")
        break
      fi
    done
  done
fi

SEL_GROUPS=()
SEL_NAMES=()
SEL_PATHS=()
has_only_filter=0
if [ "${#ONLY_PATTERNS[@]}" -gt 0 ]; then
  has_only_filter=1
fi
for g in "${ACTIVE_GROUPS[@]}"; do
  gdir="$FIXTURES_DIR/$g"
  [ -d "$gdir" ] || continue
  for f in "$gdir"/*.blood; do
    [ -e "$f" ] || continue
    name="$(basename "$f" .blood)"
    id="$g/$name"
    if [ "$has_only_filter" -eq 1 ]; then
      matched=0
      for pat in "${ONLY_PATTERNS[@]}"; do
        if [[ "$id" == $pat || "$name" == $pat ]]; then
          matched=1
          break
        fi
      done
      if [ "$matched" -eq 0 ]; then
        continue
      fi
    fi
    SEL_GROUPS+=("$g")
    SEL_NAMES+=("$name")
    SEL_PATHS+=("$f")
  done
done

if [ "${#SEL_GROUPS[@]}" -eq 0 ]; then
  printf 'error: empty fixture selection under %s (groups: %s)' "$FIXTURES_DIR" "${ACTIVE_GROUPS[*]:-(none)}" >&2
  echo >&2
  exit 2
fi

if [ "$LIST_ONLY" -eq 1 ]; then
  for idx in "${!SEL_NAMES[@]}"; do
    printf '%s/%s' "${SEL_GROUPS[$idx]}" "${SEL_NAMES[$idx]}"
    echo
  done
  exit 0
fi

ADAPTER_BIN=""
if [ "$MODE" = "diff" ]; then
  if [ "$EMIT_RUST" -eq 1 ] && [ -n "$ADAPTER_ARG" ]; then
    die 'choose either --emit-rust or --emit-adapter, not both'
  elif [ "$EMIT_RUST" -eq 0 ]; then
    if [ -z "$ADAPTER_ARG" ]; then
      die 'differential mode requires --emit-adapter PATH or --emit-rust (or use --native-only); refusing to pass without a real Rust emitter'
    fi
    adapter_abs="$(abs_tool_path "$ADAPTER_ARG")" || die "emit adapter not found: $ADAPTER_ARG"
    ADAPTER_BIN="$(resolve_executable "$adapter_abs")" || die "emit adapter is not executable: $ADAPTER_ARG"
  fi
fi

BLOOD_BIN="$(discover_blood)" || die 'blood compiler not found or not executable (use --blood PATH or set BLOOD)'
CLANG_BIN="$(discover_clang)" || die 'clang not found or not executable (use --clang PATH or set BLOOD_CC)'
RUSTC_BIN=""
if [ "$MODE" = "diff" ]; then
  RUSTC_BIN="$(discover_rustc)" || die 'rustc not found or not executable (use --rustc PATH or set RUSTC)'
fi
TIMEOUT_BIN="$(command -v timeout 2>/dev/null || true)"
if [ -z "$TIMEOUT_BIN" ] || [ ! -x "$TIMEOUT_BIN" ]; then
  die 'GNU timeout command not found'
fi

export BLOOD_CC="$CLANG_BIN"
CLANG_DIR="$(dirname "$CLANG_BIN")"
case ":$PATH:" in
  *":$CLANG_DIR:"*) ;;
  *) PATH="$CLANG_DIR:$PATH"; export PATH ;;
esac

TOTAL="${#SEL_GROUPS[@]}"
NATIVE_OK=0
NATIVE_FAIL=0
MATCHED=0
REJECTED=0
FAILED=0

WORK_DIR="$(mktemp -d "${TMPDIR:-/tmp}/blood-rust-diff.XXXXXX")" || die 'cannot create temporary work directory'
cleanup_work() {
  if [ "$KEEP_WORK" -eq 1 ]; then
    printf 'work dir kept: %s' "$WORK_DIR"
    echo
  else
    rm -rf -- "$WORK_DIR"
  fi
}
trap cleanup_work EXIT

run_capture() {
  local t="$1" out="$2" err="$3" cwd="$4"
  shift 4
  if [ "${1:-}" = "--" ]; then
    shift
  fi
  mkdir -p "$(dirname "$out")" "$(dirname "$err")"
  (
    cd "$cwd" || exit 127
    exec "$TIMEOUT_BIN" --kill-after=2 "${t}s" "$@"
  ) >"$out" 2>"$err"
}

is_timeout_status() {
  [ "$1" -eq 124 ] || [ "$1" -eq 137 ]
}

show_bounded() {
  local f="$1" n="$2"
  if [ ! -s "$f" ]; then
    echo '  | (empty)'
    return 0
  fi
  head -n "$n" -- "$f" | sed 's/^/  | /'
}

show_diff() {
  local title="$1" la="$2" lb="$3" a="$4" b="$5"
  printf '  %s:' "$title"
  echo
  diff -u --label "$la" --label "$lb" "$a" "$b" | head -n 40 | sed 's/^/  | /' || true
}

fixture_expect_exit() {
  local f="$1" line val=""
  while IFS= read -r line; do
    case "$line" in
      "// diff: expect-exit"*)
        val="${line#// diff: expect-exit}"
        val="${val# }"
        val="${val%% *}"
        break
        ;;
    esac
  done < "$f"
  if [ -z "$val" ]; then
    val=0
  fi
  case "$val" in
    ''|*[!0-9]*)
      printf 'INVALID:%s' "$val"
      echo
      return 0
      ;;
  esac
  if [ "$val" -gt 255 ]; then
    printf 'INVALID:%s' "$val"
    echo
    return 0
  fi
  printf '%s' "$val"
  echo
}

fixture_expect_rust_unsupported() {
  local f="$1" line
  while IFS= read -r line; do
    case "$line" in
      "// diff: expect-rust unsupported"*)
        return 0
        ;;
    esac
  done < "$f"
  return 1
}

echo 'blood rust-backend differential harness'
printf '  mode:     %s' "$MODE"
if [ "$MODE" = "native" ]; then
  printf ' (native-only)'
fi
echo
printf '  fixtures: %s' "$FIXTURES_DIR"
echo
printf '  selected: %s' "$TOTAL"
echo
printf '  blood:    %s' "$BLOOD_BIN"
echo
printf '  clang:    %s' "$CLANG_BIN"
echo
if [ "$MODE" = "diff" ]; then
  if [ "$EMIT_RUST" -eq 1 ]; then
    printf '  emitter:  %s' 'blood build --emit=rust'
  else
    printf '  adapter:  %s' "$ADAPTER_BIN"
  fi
  echo
  printf '  rustc:    %s' "$RUSTC_BIN"
  echo
fi

for idx in "${!SEL_NAMES[@]}"; do
  group="${SEL_GROUPS[$idx]}"
  name="${SEL_NAMES[$idx]}"
  fixture="${SEL_PATHS[$idx]}"
  expect="$(fixture_expect_exit "$fixture")"
  case "$expect" in
    INVALID:*)
      printf '[FAIL] %s/%s: invalid expect-exit metadata (%s)' "$group" "$name" "$expect"
      echo
      FAILED=$((FAILED + 1))
      continue
      ;;
  esac
  rust_unsupported=0
  if [ "$group" = "unsupported" ]; then
    rust_unsupported=1
  fi
  if fixture_expect_rust_unsupported "$fixture"; then
    rust_unsupported=1
  fi

  ndir="$WORK_DIR/native/$group"
  mkdir -p "$ndir"
  nout="$ndir/$name.out"
  nerr="$ndir/$name.err"
  nstatus_file="$ndir/$name.status"
  if [ "$VERBOSE" -eq 1 ]; then
    printf '[run] %s/%s: blood run --dev --offline %s' "$group" "$name" "$fixture"
    echo
  fi
  run_capture "$NATIVE_TIMEOUT" "$nout" "$nerr" "$REPO_ROOT" "$BLOOD_BIN" run --dev --offline "$fixture"
  nst=$?
  if is_timeout_status "$nst"; then
    printf '[FAIL] %s/%s: TIMEOUT native blood run exceeded %ss' "$group" "$name" "$NATIVE_TIMEOUT"
    echo
    NATIVE_FAIL=$((NATIVE_FAIL + 1))
    FAILED=$((FAILED + 1))
    continue
  fi
  printf '%s' "$nst" > "$nstatus_file"
  echo >> "$nstatus_file"
  if [ "$nst" -ne "$expect" ]; then
    printf '[FAIL] %s/%s: native exit %s != expected %s' "$group" "$name" "$nst" "$expect"
    echo
    show_bounded "$nerr" 12
    NATIVE_FAIL=$((NATIVE_FAIL + 1))
    FAILED=$((FAILED + 1))
    continue
  fi
  NATIVE_OK=$((NATIVE_OK + 1))

  if [ "$MODE" = "native" ]; then
    printf '[native] %s/%s (exit %s)' "$group" "$name" "$nst"
    echo
    continue
  fi

  rdir="$WORK_DIR/rust/$group/$name"
  mkdir -p "$rdir"
  rs="$rdir/emitted.rs"
  emit_out="$rdir/emit.out"
  emit_err="$rdir/emit.err"
  if [ "$EMIT_RUST" -eq 1 ]; then
    # build selects a qualified entry, whereas run accepts a standalone script.
    pkg="$rdir/pkg"
    mkdir -p "$pkg" || die "cannot stage Rust fixture $fixture"
    printf 'Package { name: "rust_diff", entry: "rust_diff.main" }\n' > "$pkg/package.blood"
    { printf 'namespace rust_diff;\n'; cat "$fixture"; } > "$pkg/main.blood"
    run_capture "$COMPILE_TIMEOUT" "$emit_out" "$emit_err" "$pkg" "$BLOOD_BIN" build --dev --offline --emit=rust rust_diff.main -o "$rs"
  else
    run_capture "$COMPILE_TIMEOUT" "$emit_out" "$emit_err" "$REPO_ROOT" env DIFF_BLOOD="$BLOOD_BIN" DIFF_FIXTURE="$fixture" DIFF_OUT="$rs" DIFF_GROUP="$group" DIFF_NAME="$name" DIFF_REPO_ROOT="$REPO_ROOT" "$ADAPTER_BIN" "$fixture" "$rs"
  fi
  est=$?

  if [ "$rust_unsupported" -eq 1 ]; then
    if is_timeout_status "$est"; then
      printf '[FAIL] %s/%s: TIMEOUT emit adapter exceeded %ss on unsupported fixture' "$group" "$name" "$COMPILE_TIMEOUT"
      echo
      FAILED=$((FAILED + 1))
      continue
    fi
    if [ "$est" -eq 0 ]; then
      printf '[FAIL] %s/%s: unsupported fixture ACCEPTED by adapter (exit 0; expected explicit rejection)' "$group" "$name"
      echo
      FAILED=$((FAILED + 1))
      continue
    fi
    if [ -e "$rs" ]; then
      printf '[FAIL] %s/%s: unsupported fixture left partial output at %s' "$group" "$name" "$rs"
      echo
      FAILED=$((FAILED + 1))
      continue
    fi
    if [ ! -s "$emit_err" ]; then
      printf '[FAIL] %s/%s: unsupported rejection had no diagnostic on stderr' "$group" "$name"
      echo
      FAILED=$((FAILED + 1))
      continue
    fi
    REJECTED=$((REJECTED + 1))
    diag="$(head -n 1 -- "$emit_err" | cut -c1-160)"
    printf '[reject] %s/%s (adapter exit %s: %s)' "$group" "$name" "$est" "$diag"
    echo
    continue
  fi

  if is_timeout_status "$est"; then
    printf '[FAIL] %s/%s: TIMEOUT emit adapter exceeded %ss' "$group" "$name" "$COMPILE_TIMEOUT"
    echo
    FAILED=$((FAILED + 1))
    continue
  fi
  if [ "$est" -ne 0 ]; then
    printf '[FAIL] %s/%s: emit failed (exit %s)' "$group" "$name" "$est"
    echo
    show_bounded "$emit_err" 12
    FAILED=$((FAILED + 1))
    continue
  fi
  if [ ! -s "$rs" ]; then
    printf '[FAIL] %s/%s: emitter produced no Rust source' "$group" "$name"
    echo
    FAILED=$((FAILED + 1))
    continue
  fi

  rbin="$rdir/program"
  rc_out="$rdir/rustc.out"
  rc_err="$rdir/rustc.err"
  run_capture "$COMPILE_TIMEOUT" "$rc_out" "$rc_err" "$WORK_DIR" "$RUSTC_BIN" -F unsafe-code --edition 2021 "$rs" -o "$rbin"
  cst=$?
  if is_timeout_status "$cst"; then
    printf '[FAIL] %s/%s: TIMEOUT rustc exceeded %ss' "$group" "$name" "$COMPILE_TIMEOUT"
    echo
    FAILED=$((FAILED + 1))
    continue
  fi
  if [ "$cst" -ne 0 ]; then
    printf '[FAIL] %s/%s: rustc failed (exit %s)' "$group" "$name" "$cst"
    echo
    show_bounded "$rc_err" 12
    FAILED=$((FAILED + 1))
    continue
  fi
  if [ ! -x "$rbin" ]; then
    printf '[FAIL] %s/%s: rustc produced no executable' "$group" "$name"
    echo
    FAILED=$((FAILED + 1))
    continue
  fi

  rout="$rdir/$name.out"
  rerr="$rdir/$name.err"
  rstatus_file="$rdir/$name.status"
  run_capture "$RUN_TIMEOUT" "$rout" "$rerr" "$rdir" "$rbin"
  rst=$?
  if is_timeout_status "$rst"; then
    printf '[FAIL] %s/%s: TIMEOUT Rust program exceeded %ss' "$group" "$name" "$RUN_TIMEOUT"
    echo
    FAILED=$((FAILED + 1))
    continue
  fi
  printf '%s' "$rst" > "$rstatus_file"
  echo >> "$rstatus_file"

  mismatch=""
  if [ "$nst" -ne "$rst" ]; then
    mismatch="status"
  fi
  if ! cmp -s "$nout" "$rout"; then
    if [ -n "$mismatch" ]; then mismatch="$mismatch,stdout"; else mismatch="stdout"; fi
  fi
  if ! cmp -s "$nerr" "$rerr"; then
    if [ -n "$mismatch" ]; then mismatch="$mismatch,stderr"; else mismatch="stderr"; fi
  fi
  if [ -n "$mismatch" ]; then
    printf '[FAIL] %s/%s: MISMATCH (%s; native status=%s rust status=%s)' "$group" "$name" "$mismatch" "$nst" "$rst"
    echo
    if [ "$nst" -ne "$rst" ]; then
      printf '  status: native=%s rust=%s' "$nst" "$rst"
      echo
    fi
    if ! cmp -s "$nout" "$rout"; then
      show_diff 'stdout' 'native/stdout' 'rust/stdout' "$nout" "$rout"
    fi
    if ! cmp -s "$nerr" "$rerr"; then
      show_diff 'stderr' 'native/stderr' 'rust/stderr' "$nerr" "$rerr"
    fi
    FAILED=$((FAILED + 1))
    continue
  fi

  MATCHED=$((MATCHED + 1))
  printf '[match] %s/%s (exit %s)' "$group" "$name" "$nst"
  echo
done

printf 'Summary: selected=%s native_ok=%s matched=%s rejected=%s failed=%s' "$TOTAL" "$NATIVE_OK" "$MATCHED" "$REJECTED" "$FAILED"
echo
if [ "$FAILED" -ne 0 ]; then
  printf '%s: FAIL (%s failed)' "$MODE" "$FAILED"
  echo
  exit 1
fi
if [ "$MODE" = "native" ]; then
  printf 'native-only: PASS (%s fixtures)' "$TOTAL"
  echo
else
  printf 'differential: PASS (matched=%s rejected=%s selected=%s)' "$MATCHED" "$REJECTED" "$TOTAL"
  echo
fi
exit 0

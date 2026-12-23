#!/usr/bin/env bash
# Run test binaries the way embedded-device-rules requires
# (testing-verify-flows.mdc, "Test run isolation"):
#
#   - each run gets a fresh run folder in the system temp folder, exported as
#     {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR, holding every run-time file (store, flags,
#     captures, outbound logs); build products stay in the build folder;
#   - the folder is removed when the run passes and kept, with its path
#     printed, when it fails;
#   - a failure leaves a bundle in build/test-failures and is rerun in fresh
#     folders to say whether it is deterministic or intermittent.
#
# Usage: scripts/run_tests.sh <test binary>...
#   REPEAT=N         run the binaries N times, stopping at the first failure
#   LOAD=1           keep every CPU busy, so timing races show up sooner
#   TEST_RERUNS=N    isolated reruns of a failed test (default 5, 0 = off)
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

RUN_VAR="{{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR"
FAILURES="build/test-failures"

# A run folder already set by the caller is kept as it is and left in place.
OWN_RUN=""
setup_run_dir() {
  if [ -z "${!RUN_VAR:-}" ]; then
    OWN_RUN="$(mktemp -d "${TMPDIR:-/tmp}/{{ cookiecutter.library_name }}-run.XXXXXX")"
    export "${RUN_VAR}=${OWN_RUN}"
  fi
}

LOAD_PIDS=""
start_load() {
  local n
  local i
  if [ "${LOAD:-0}" != "1" ]; then
    return 0
  fi
  n="$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)"
  for i in $(seq 1 "$n"); do
    yes >/dev/null &
    LOAD_PIDS="${LOAD_PIDS} $!"
  done
  echo "load: ${n} busy loops"
}

finish_run() {
  local rc=$?
  if [ -n "$LOAD_PIDS" ]; then
    # shellcheck disable=SC2086
    kill $LOAD_PIDS 2>/dev/null || true
    # shellcheck disable=SC2086
    wait $LOAD_PIDS 2>/dev/null || true
  fi
  if [ -n "$OWN_RUN" ]; then
    if [ "$rc" -eq 0 ]; then
      rm -rf "$OWN_RUN"
    else
      echo "run folder kept for inspection: ${OWN_RUN}"
    fi
  fi
  return "$rc"
}

# Everything needed to see why a test failed, without running it again: its
# output and each run-time file with its size and first 16 bytes, plus a copy
# of the run folder.
failure_bundle() {
  local bin="$1"
  local out="$2"
  local name
  local dir
  local f
  name="$(basename "$bin")"
  dir="${FAILURES}/${name}.$(date +%Y%m%d-%H%M%S)"
  mkdir -p "$dir"
  cp "$out" "$dir/output.txt"
  {
    echo "test: ${bin}"
    echo "run folder: ${!RUN_VAR}"
    echo "commit: $(git rev-parse --short HEAD 2>/dev/null || echo unknown) (working tree may differ)"
    echo
    echo "== run-time files (size, first 16 bytes)"
    while IFS= read -r f; do
      printf '%-40s %8s  %s\n' "${f#"${!RUN_VAR}"/}" "$(wc -c <"$f" | tr -d ' ')" \
        "$(od -An -tx1 -N16 "$f" | tr -s ' ' | sed 's/^ //')"
    done < <(find "${!RUN_VAR}" -type f | sort)
  } >"$dir/summary.txt" 2>&1
  cp -R "${!RUN_VAR}" "$dir/run" 2>/dev/null || true
  echo "failure bundle: ${dir}"
  sed -n '1,60p' "$dir/summary.txt"
}

# Rerun the failed test alone, each time in a fresh run folder, to tell a
# deterministic failure from an intermittent one. The run still fails.
classify_failure() {
  local bin="$1"
  local runs="${TEST_RERUNS:-5}"
  local i
  local fails=0
  local run
  if [ "$runs" -eq 0 ]; then
    return 0
  fi
  for i in $(seq 1 "$runs"); do
    run="$(mktemp -d "${TMPDIR:-/tmp}/{{ cookiecutter.library_name }}-rerun.XXXXXX")"
    if ! env "${RUN_VAR}=${run}" "$bin" >/dev/null 2>&1; then
      fails=$((fails + 1))
    fi
    rm -rf "$run"
  done
  if [ "$fails" -eq "$runs" ]; then
    echo "classification: deterministic (failed ${fails}/${runs} isolated reruns)"
  elif [ "$fails" -eq 0 ]; then
    echo "classification: passes alone (failed 0/${runs} isolated reruns); depends on earlier tests, timing or load"
  else
    echo "classification: intermittent (failed ${fails}/${runs} isolated reruns)"
  fi
}

run_one() {
  local bin="$1"
  local out
  mkdir -p build
  out="build/$(basename "$bin").out"
  echo "run ${bin}"
  if ! "$bin" 2>&1 | tee "$out"; then
    echo "test failed: ${bin}"
    failure_bundle "$bin" "$out"
    classify_failure "$bin"
    exit 1
  fi
}

if [ "$#" -eq 0 ]; then
  echo "usage: scripts/run_tests.sh <test binary>..."
  exit 1
fi

setup_run_dir
trap finish_run EXIT
start_load
for repeat_i in $(seq 1 "${REPEAT:-1}"); do
  if [ "${REPEAT:-1}" -gt 1 ]; then
    echo "repeat ${repeat_i}/${REPEAT}"
  fi
  for bin in "$@"; do
    run_one "$bin"
  done
done

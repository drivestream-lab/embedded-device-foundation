#!/usr/bin/env bash
# Fail if tests or host ports use a literal run-time path (embedded-device-rules,
# testing-verify-flows.mdc, "Test run isolation"). Run-time files are opened by
# name through host_run_dir.h or tests/support/test_run_dir.h, so they land in
# the run folder, never in the checkout.
#
# Flagged: a string literal that starts with "build/" or "./", and a file call
# (fopen, remove, rename, unlink, mkdir, open, opendir) whose first argument is
# a string literal. host_run_dir.h, which defines the manual-run fallback, is
# the one file not scanned. A product that must keep one cites its ADR on the
# line:
#   /* run-path-exception: ADR-0007 */
set -euo pipefail

violations=0
pattern='"(build|\.)/|(^|[^[:alnum:]_])(fopen|remove|rename|unlink|mkdir|open|opendir)[[:space:]]*\([[:space:]]*"'
while IFS= read -r f; do
  while IFS= read -r hit; do
    code="${hit#*:}"
    # skip comment lines and lines with a cited exception
    case "$code" in
      *run-path-exception:\ ADR-*) continue ;;
    esac
    if printf '%s\n' "$code" | grep -qE '^[[:space:]]*(/\*|\*|//)'; then
      continue
    fi
    echo "FAIL: literal run-time path in ${f}:${hit%%:*}:${code}"
    violations=1
  done < <(grep -nE "$pattern" "$f" || true)
done < <(find tests src/ports/host -type f \( -name '*.c' -o -name '*.h' \) \
  ! -name host_run_dir.h | sort)

if [ "$violations" -ne 0 ]; then
  echo "Open run-time files by name from the run folder (host_run_dir.h, tests/support/test_run_dir.h),"
  echo "or cite the product ADR: /* run-path-exception: ADR-NNNN */"
  exit 1
fi
echo "OK: run path check passed"

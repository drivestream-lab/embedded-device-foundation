#!/usr/bin/env bash
# Fail if core sources include OS, RTOS, vendor, or stdio headers.
set -euo pipefail

violations=0
while IFS= read -r f; do
  if grep -nE '#include[[:space:]]*[<"](stdio\.h|pthread\.h|unistd\.h|sys/socket\.h|zephyr/|FreeRTOS\.h)' "$f"; then
    echo "FAIL: banned include in $f"
    violations=1
  fi
  if grep -nE '^static[[:space:]]+' "$f" | grep -vE 'static void|static .*_err_t|static .*_t \*|static host_'; then
    :
  fi
done < <(find src/core -name '*.c' -o -name '*.h')

if grep -RInE '^static[[:space:]]+(uint|int|atomic|struct)' src/core >/dev/null 2>&1; then
  echo "FAIL: file-scope mutable state in src/core"
  grep -RInE '^static[[:space:]]+(uint|int|atomic|struct)' src/core
  violations=1
fi

if [ "$violations" -ne 0 ]; then
  exit 1
fi
echo "OK: core isolation check passed"

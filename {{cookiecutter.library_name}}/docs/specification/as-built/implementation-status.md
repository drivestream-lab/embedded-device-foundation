# As-built — {{ cookiecutter.library_name }}

| Capability | Status | Verification |
|---|---|---|
| Caller-owned context lifecycle | chassis | `test_lifecycle.c` |
| Host OS / storage / bus / messaging / platform / codec ports | chassis stubs | `test_lifecycle.c`, `make run` |
| Null cloud profile | chassis | `make check` |
| Bounded queue drop-and-count | chassis | `test_lifecycle.c` |
| Zephyr / FreeRTOS ports | deferred | empty `src/ports/*` stubs |

_No product features yet — chassis only._

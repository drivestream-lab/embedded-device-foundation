# Tests

| Directory | Purpose |
|-----------|---------|
| `unit/` | Host unit tests — run via `make test` |
| `verify/` | Integration and fault-injection stubs |

Day-one CI runs `tests/unit/` only.

## Feature map

| Capability | Unit | Verify |
|------------|------|--------|
| Lifecycle init / start / stop | `test_lifecycle.c` | host `make run` |
| Null context and rejected settings | `test_lifecycle.c` | — |
| Bounded queue drop-and-count | `test_lifecycle.c` | — |
| Stop budget and clock port | `test_lifecycle.c` | — |

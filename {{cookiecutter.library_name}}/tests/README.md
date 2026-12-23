# Tests

| Directory | Purpose |
|-----------|---------|
| `unit/` | Host unit tests — run via `make test` |
| `verify/` | Integration and fault-injection stubs |

Day-one CI runs `tests/unit/` only.

## Run folder

`make test` runs each test binary through `scripts/run_tests.sh`, which gives
the run a fresh folder in the system temp folder and exports it as
`{{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR`. Everything a test or a host port writes while
running (store, flags, captures, outbound logs) goes there; build products stay
in `build/`. Use `test_run_path("name")` from `tests/support/test_run_dir.h` in
tests and `host_run_open("name", mode)` from `src/ports/host/host_run_dir.h` in
host ports. `make check` rejects literal run-time paths.

| When a run | The runner |
|------------|------------|
| passes | removes the run folder |
| fails | keeps it, writes a bundle to `build/test-failures/`, and reruns the test 5 times in fresh folders to report deterministic, intermittent or passes-alone |

Knobs: `REPEAT=N` repeats the run, `LOAD=1` keeps every CPU busy,
`TEST_RERUNS=N` sets the rerun count (`0` turns it off).

## Feature map

| Capability | Unit | Verify |
|------------|------|--------|
| Lifecycle init / start / stop | `test_lifecycle.c` | host `make run` |
| Null context and rejected settings | `test_lifecycle.c` | — |
| Bounded queue drop-and-count | `test_lifecycle.c` | — |
| Stop budget and clock port | `test_lifecycle.c` | — |
| Run folder outside the checkout | `test_lifecycle.c` | — |

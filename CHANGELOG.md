# Changelog

All notable changes to `embedded-device-foundation` are documented here.

---

## v0.3.0

### Changed

- Align chassis with `embedded-device-rules` v0.4.0 (test run isolation).
- `scripts/run_tests.sh` gives each test run a fresh run folder in the
  system temp folder, exported as `<PREFIX>_RUN_DIR`; removed on pass, kept on
  failure.
- On failure the runner writes a bundle (output, run-time files with size and
  first bytes, a copy of the run folder) to `build/test-failures/` and reruns
  the test in fresh folders to classify it as deterministic, intermittent or
  passes-alone. `REPEAT=N`, `LOAD=1` and `TEST_RERUNS=N` are available.
- `src/ports/host/host_run_dir.h` and `tests/support/test_run_dir.h` resolve
  run-time files by name inside the run folder.
- `make check` runs `scripts/check_run_paths.sh`, which rejects literal
  run-time paths in tests and host ports unless the line cites a product ADR.
- Unit tests, plain and sanitized, run through the runner; `test_lifecycle`
  checks that its run folder is outside the checkout.

### Migration guide

- Copy `scripts/run_tests.sh`, `scripts/check_run_paths.sh`,
  `src/ports/host/host_run_dir.h` and `tests/support/test_run_dir.h`, with
  your prefix; route `make test` through the runner; add `run-paths` to
  `make check`.
- Replace literal run-time paths in tests and host ports with the helpers.

## v0.2.0

### Changed

- Align chassis with `embedded-device-rules` v0.3.0.
- Caller-owned context; no core file-scope mutable state.
- Host runtime starts and joins one worker within the stop budget.
- Nine adapter-point headers with host stubs and a null cloud profile.
- Bounded queue with drop-and-count.
- Clock and other ports return errors.
- `make check` requires clang-format and cppcheck and checks core isolation.
- Unit tests cover null context, queue drop, stop budget, and clock errors.

## v0.1.1

### Changed

- Align chassis with `embedded-device-rules` v0.2.0: fixed-width flags,
  `NULL` checks, private diag header, `clang-format`, optional `cppcheck`,
  and host ASan/UBSan unit run.

## v0.1.0

### Summary

Initial cookiecutter: C17 static library with core, host port, empty RTOS
port stubs, profile and app seams, Makefile check/test/run, day-one-green
on host targets.

### Migration guide

- Greenfield: `cookiecutter` this repo; pin `embedded-device-rules` v0.1.0

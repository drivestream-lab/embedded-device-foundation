# Agent notes — {{ cookiecutter.library_name }}

- Mount **embedded-device-rules** @ **v0.4.0** under `.cursor/rules`.
- Keep cloud profiles, OEM facades, and RAM budgets in **product ADRs**, not chassis sources.
- Core stays OS-free; host and RTOS specifics live under `src/ports/`.
- Library state lives in the caller-owned context.
- Day-one gate: `make check && make test`.
- Tests run through `scripts/run_tests.sh`: each run gets a fresh run folder in
  the system temp folder (`{{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR`). Open run-time files by name
  through `src/ports/host/host_run_dir.h` or `tests/support/test_run_dir.h`;
  `make check` rejects literal run-time paths. A departure needs a product ADR.
- Required host tools: `cmake`, `clang-format`, `cppcheck`.

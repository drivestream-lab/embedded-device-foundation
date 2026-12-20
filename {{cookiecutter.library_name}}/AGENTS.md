# Agent notes — {{ cookiecutter.library_name }}

- Mount **embedded-device-rules** @ **v0.3.0** under `.cursor/rules`.
- Keep cloud profiles, OEM facades, and RAM budgets in **product ADRs**, not chassis sources.
- Core stays OS-free; host and RTOS specifics live under `src/ports/`.
- Library state lives in the caller-owned context.
- Day-one gate: `make check && make test`.
- Required host tools: `cmake`, `clang-format`, `cppcheck`.

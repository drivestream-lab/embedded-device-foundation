# {{ cookiecutter.library_name }}

{{ cookiecutter.library_description }}

Generated from [`embedded-device-foundation`](https://github.com/drivestream-lab/embedded-device-foundation).

## Constitution

```bash
git submodule add https://github.com/drivestream-lab/embedded-device-rules.git .cursor/rules
cd .cursor/rules && git checkout v0.4.0
```

## Develop

```bash
make check   # clang-format, cppcheck, core isolation, host CMake build
make test
make run     # init / start / stop smoke
```

Required host tools: `cmake`, `clang-format`, `cppcheck`.

## Layout

```
include/                 public library, extension, profile, and port contracts
src/core/                OS-free lifecycle, runtime, queue, diagnostics
src/ports/host/          POSIX host ports
src/ports/zephyr/        empty stub
src/ports/freertos/      empty stub
src/profiles/null/       day-one cloud profile seam
src/app/                 host main
docs/specification/      product / adr / as-built
tests/unit/              day-one unit tests
tests/verify/            integration stubs
```

Product concerns (cloud wire, OEM binding, budgets) belong in ADRs — not this chassis.

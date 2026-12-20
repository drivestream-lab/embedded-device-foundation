# Changelog

All notable changes to `embedded-device-foundation` are documented here.

---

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

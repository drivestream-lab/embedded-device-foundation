# embedded-device-foundation

**Cookiecutter chassis for static C device libraries** — day-one-green C17
library with caller-owned context, host ports for the nine adapter points,
a null cloud profile, and pin instructions for
[`embedded-device-rules`](https://github.com/drivestream-lab/embedded-device-rules).

| | |
|---|---|
| **Template engine** | Cookiecutter |
| **Version** | see [`VERSION`](VERSION) (currently **0.2.0**) · [CHANGELOG](CHANGELOG.md) |
| **License** | [MIT](LICENSE) |
| **Constitution** | Pin **`embedded-device-rules`** @ **v0.3.0** at `.cursor/rules` |
| **Stack** | C17 · CMake · host POSIX stubs |
| **Host tools** | `cmake`, `clang-format`, `cppcheck` |

## What the chassis guarantees

1. **Shape** — `src/core` (OS-free) + host ports + empty RTOS stubs + null profile + `src/app`
2. **Constitution alignment** — consumers mount `embedded-device-rules`
3. **Day-one-green** — `make check` and `make test` pass on macOS / Linux hosts with the required tools
4. **No product topology** — cloud profiles, OEM facades, and RAM budgets stay in product ADRs

## Usage

```bash
pip install cookiecutter
cookiecutter gh:drivestream-lab/embedded-device-foundation
# or local:
cookiecutter /path/to/embedded-device-foundation

cd <library_name>
make check && make test
make run
```

## Options

| Option | Meaning |
|--------|---------|
| `library_name` | Repo / library name (kebab-case) |
| `library_description` | Human-readable description |

## Related

| Repo | Role |
|------|------|
| [`embedded-device-rules`](https://github.com/drivestream-lab/embedded-device-rules) | Constitution |
| `rust-device-foundation` | Rust device daemon chassis (different craft) |
| `edge-agent-foundation` | Python Edge Agent chassis (different craft) |

## License

MIT — see [LICENSE](LICENSE).

#!/usr/bin/env python3
"""Post-generation hook: format generated C and print next steps."""

from pathlib import Path
import shutil
import subprocess

LIBRARY = "{{ cookiecutter.library_name }}"
ROOT = Path(".")

clang_format = shutil.which("clang-format")
if clang_format is not None:
    files = [str(p) for p in list(ROOT.rglob("*.c")) + list(ROOT.rglob("*.h"))]
    if files:
        subprocess.check_call([clang_format, "-i", *files])

print(
    f"""
{LIBRARY} scaffold generated successfully.

Next steps:
  cd {LIBRARY}
  make check && make test
  make run

Required host tools: cmake, clang-format, cppcheck.
Mount embedded-device-rules @ v0.3.0 as a git submodule at .cursor/rules (see README).
"""
)

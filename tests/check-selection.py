#!/usr/bin/env python3
"""Check actual Material selection CSS using the production native cascade, no display."""
from pathlib import Path
import re
import subprocess
import tempfile

module = Path(__file__).resolve().parents[1]
sdk = module.parents[1]
with tempfile.TemporaryDirectory(prefix="mui-selection-") as temporary:
    binary = Path(temporary) / "selection-style"
    subprocess.run([
        "cc", "-std=gnu11", "-O0", "-Wall", "-Wextra", "-Werror", "-Isrc",
        str(module / "tests/selection-style.c"),
        *map(str, sorted((sdk / "src/ui/css").glob("*.c"))),
        "-lm", "-o", str(binary),
    ], cwd=sdk, check=True)
    sheets = re.findall(r'import "\./([^\"]+\.css)";', (module / "material.ts").read_text())
    subprocess.run([str(binary), *sheets], cwd=module, check=True)

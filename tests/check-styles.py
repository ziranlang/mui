#!/usr/bin/env python3
"""Check the actual Material CSS using the production native cascade, no display."""
from pathlib import Path
import re
import subprocess
import tempfile

module = Path(__file__).resolve().parents[1]
sdk = module.parents[1]
imports = re.findall(r'import "\./([^\"]+\.css)";', (module / "material.ts").read_text())
every = sorted(path.name for path in module.glob("*.css"))
with tempfile.TemporaryDirectory(prefix="mui-styles-") as temporary:
    for name, sheets in (("selection-style", imports), ("platform-style", every)):
        binary = Path(temporary) / name
        subprocess.run([
            "cc", "-std=gnu11", "-O0", "-Wall", "-Wextra", "-Werror", "-Isrc",
            str(module / f"tests/{name}.c"),
            *map(str, sorted((sdk / "src/ui/css").glob("*.c"))),
            "-lm", "-o", str(binary),
        ], cwd=sdk, check=True)
        subprocess.run([str(binary), *sheets], cwd=module, check=True)

"""Check standalone Snackbar styles and linking with consumers of Popover."""
from pathlib import Path
import os
import subprocess
import tempfile

mui = Path(__file__).resolve().parents[1]
sdk = mui.parents[1]


def build(source, image):
    subprocess.run([sdk / 'build/ziran-compile', 'build', source.name, '--target', 'zx', '-o', image],
                   env=dict(os.environ, ZIRAN_ROOT=str(sdk)), cwd=source.parent, check=True,
                   stdout=subprocess.DEVNULL)


with tempfile.TemporaryDirectory(prefix='mui-snackbar-') as tmp:
    directory = Path(tmp)
    for source in (mui / 'snackbar.tsx', mui / 'language-menu.tsx', mui.parent / 'ui/popover.tsx'):
        build(source, directory / (source.stem + '.zx'))
    snackbar = (directory / 'snackbar.zx').read_bytes()
    for selector in (b':where(.ziran-popover)', b'.mui-snackbar-message'):
        if selector not in snackbar:
            raise AssertionError(f'Missing Snackbar style {selector!r}')
    for order in (('snackbar', 'language-menu', 'popover'), ('popover', 'language-menu', 'snackbar'),
                  ('language-menu', 'snackbar', 'popover')):
        entry = directory / 'main.ts'
        entry.write_text(''.join(f'import "./{name}.zx";\n' for name in order) + 'export function main() {}\n')
        build(entry, directory / 'main.zx')
    print('PASS Snackbar styles and three link orders with Language Menu and Popover')

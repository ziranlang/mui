"""Run with python3 tests/check-dialog-close.py from the MUI checkout."""
import os
from pathlib import Path
import select
import subprocess
import sys

mui = Path(__file__).resolve().parents[1]
sdk = mui.parents[1]
binary = mui / 'build/dialog-close'


def check():
    app = subprocess.Popen(['stdbuf', '-oL', binary], stdout=subprocess.PIPE, bufsize=0)
    try:
        window = subprocess.check_output(
            ['xdotool', 'search', '--sync', '--onlyvisible', '--name', 'MUI dialog close reasons'],
            text=True, timeout=15).split()[-1]
        subprocess.run(['xdotool', 'windowfocus', '--sync', window], check=True)

        def expect(action, reason=None):
            subprocess.run(['xdotool', *action.split()], check=True)
            ready = select.select([app.stdout], [], [], 3 if reason else 0.5)[0]
            actual = app.stdout.readline().decode().strip() if ready else None
            if actual != reason or app.poll() is not None:
                raise AssertionError((action, reason, actual, app.poll()))

        outside = f'mousemove --window {window} 780 580 click 1'
        expect(f'mousemove --window {window} 400 300 click 1')
        expect(outside, 'backdropClick')
        expect('key Escape', 'escapeKeyDown')
        # The first Escape disables subsequent Escape requests only.
        expect('key Escape')
        expect(outside, 'backdropClick')
    finally:
        app.terminate()
        app.wait(timeout=10)


if __name__ == '__main__':
    if sys.argv[1:] == ['--inside']:
        check()
        sys.exit()
    subprocess.run([sdk / 'ziran', 'build', 'tests/dialog-close.tsx', '--target', 'native',
                    '-o', binary], cwd=mui, check=True)
    env = os.environ.copy()
    for key in ('DISPLAY', 'WAYLAND_DISPLAY', 'XAUTHORITY', 'DBUS_SESSION_BUS_ADDRESS'):
        env.pop(key, None)
    env['HARMONY_DESKTOP_RECOVERY'] = '0'
    subprocess.run([sdk / 'tools/private-display', sys.executable, __file__, '--inside'],
                   cwd=mui, env=env, check=True, timeout=60)
    print('PASS Dialog backdropClick, escapeKeyDown and disableEscapeKeyDown')

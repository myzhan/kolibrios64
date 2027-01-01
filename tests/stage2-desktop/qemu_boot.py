"""Wait for a serial boot marker without sampling the screen during mode changes."""
from contextlib import contextmanager
import os
from pathlib import Path
import subprocess
import sys
import time


def wait_for_boot(proc, serial, timeout=45):
    # A serial marker needs no HMP screendump. In particular, OVMF may
    # still be switching display modes while the monitor is responsive.
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if proc.poll() is not None:
            raise RuntimeError(f'QEMU exited during boot ({proc.returncode})')
        if serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes():
            return
        time.sleep(.1)
    raise TimeoutError(f'no K64-FOUNDATION-OK in {serial} within {timeout}s')


def failure_logs(art):
    # Several callers run in a TemporaryDirectory. Save evidence before
    # it disappears, even when no screenshot could be obtained.
    failure_dir = os.environ.get('K64_TEST_FAILURE_DIR')
    for name in ('serial.log', 'qemu.log'):
        try:
            with (art/name).open('rb') as stream:
                stream.seek(max(0, os.fstat(stream.fileno()).st_size - 65536))
                tail = stream.read(65536)
            print(f'{name} tail', tail[-4096:].decode(errors='replace'), file=sys.stderr)
            if failure_dir:
                dest = Path(failure_dir) / art.name
                dest.mkdir(parents=True, exist_ok=True)
                (dest/name).write_bytes(tail)
        except OSError as error:
            print(f'Cannot preserve {name}', error, file=sys.stderr)


def stop_qemu(proc):
    if proc.poll() is not None:
        return
    proc.terminate()
    try:
        # Allow time for the block backend to flush under shared CI load.
        proc.wait(timeout=30)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait(timeout=5)
        raise


@contextmanager
def booted_qemu(art, command):
    serial = art / 'serial.log'
    serial.unlink(missing_ok=True)
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(command, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        completed = False
        try:
            wait_for_boot(proc, serial)
            yield proc
            completed = True
        finally:
            try:
                stop_qemu(proc)
            except (OSError, subprocess.TimeoutExpired) as error:
                if completed:
                    failure_logs(art)
                    raise
                # Keep the original boot or test failure as the cause.
                print('QEMU cleanup failed', error, file=sys.stderr)
            if not completed:
                failure_logs(art)

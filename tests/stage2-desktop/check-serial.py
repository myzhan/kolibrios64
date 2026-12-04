#!/usr/bin/env python3
"""Verify COM2 data, process ownership or desktop Terminal in an isolated VM."""
import argparse
from pathlib import Path
import runpy
import shutil
import socket
import subprocess
import tempfile
import time
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
root = desktop['ROOT']
runtime = desktop['runtime']
launcher = runtime['runner']
Fat32 = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']
TOTAL = 2351


def payload(multiplier, offset):
    return bytes((((i * multiplier) ^ (i >> 8)) + offset) & 255 for i in range(TOTAL))


def check_terminal(ui, peer):
    font = (root / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()

    def matches(rgb, pixels, x, y, chars):
        width = chars * 8 * 3
        start = 3 * (y * 1024 + x)
        return all(rgb[start + row * 3072:start + row * 3072 + width] ==
                   pixels[row * width:(row + 1) * width] for row in range(16))

    def interface(label, x, y, fg, bg):
        literal = runtime['glyph_line'](label, bytes.fromhex(fg), bytes.fromhex(bg))
        return lambda rgb: matches(rgb, literal, x, y, len(label))

    def serial_text(label, x, y, fg):
        encoded = label.encode('cp866')
        color = bytes.fromhex(fg)
        literal = b''.join(color if font[byte * 16 + row] & (0x80 >> bit) else bytes(3)
                           for row in range(16) for byte in encoded for bit in range(8))
        return lambda rgb: matches(rgb, literal, x, y, len(label))

    ui.click(854, 160)
    ui.click(854, 160)
    prompt = interface('0:/> ', 204, 266, 'e9edf2', '10171f')
    ui.wait('default Shell prompt', prompt)

    ui.key('f2')
    setup = interface('Serial Terminal', 216, 246, 'ade8f4', '182532')
    ui.wait('serial setup', setup)
    ui.key('down')
    for _ in range(4):
        ui.key('backspace')
    ui.key('ret')
    ui.wait('invalid baud status', interface('Could not open port.', 216, 532, 'ade8f4', '182532'))
    for key in '9600':
        ui.key(key)
    # Use the mouse to enable echo and open COM2.
    ui.click(300, 224 + 70 + 5 * 32 + 10)
    ui.wait('echo enabled', interface('On', 450, 224 + 70 + 5 * 32 + 7, 'e9edf2', '365672'))
    ui.click(264, 224 + 70 + 6 * 32 + 10)
    ui.move(910, 160)
    ui.wait('serial screen', lambda rgb: desktop['pixels'](rgb, ((192, 224),)) == ((0, 0, 0),))

    peer.sendall(b'\x1b[2J\x1b[4;5H\x1b[31m' + 'UART ПРИВЕТ'.encode('cp866'))
    ui.wait('CP866 and ANSI over COM2', serial_text('UART ПРИВЕТ', 224, 272, 'aa0000'))
    ui.key('x')
    ui.wait('local echo', serial_text('x', 224 + 8 * len('UART ПРИВЕТ'), 272, 'aa0000'))
    ui.key('ret')
    ui.key('up')
    ui.key('backspace')
    ui.key('ctrl-c')
    peer.settimeout(8)
    expected = b'x\r\x1b[A\x08\x03'
    actual = bytearray()
    while len(actual) < len(expected):
        chunk = peer.recv(len(expected) - len(actual))
        if not chunk:
            raise ValueError('COM2 closed during keyboard transmission')
        actual.extend(chunk)
    if actual != expected:
        raise ValueError(f'Terminal keyboard bytes were {actual!r}, expected {expected!r}')

    ui.key('esc')
    ui.wait('port closed', interface('Serial port closed.', 216, 532, 'ade8f4', '182532'))
    ui.key('ret')
    ui.wait('port reopened', lambda rgb: desktop['pixels'](rgb, ((192, 224),)) == ((0, 0, 0),))
    peer.sendall(b'REOPEN')
    ui.wait('bytes after reopen', serial_text('REOPEN', 192, 224, 'aaaaaa'))
    ui.key('esc')
    ui.wait('setup after reopen', setup)
    ui.key('esc')
    ui.wait('same Shell prompt', prompt)

    # The Run command opens serial setup before starting a local Shell.
    ui.key('esc')
    ui.click(32, 754)
    ui.click(100, 699)
    for key in ('t', 'e', 'r', 'm', 'spc', 's', 'e', 'r', 'i', 'a', 'l', 'ret'):
        ui.key(key)
    ui.wait('serial setup from Run', setup)
    print('PASS Terminal serial setup, baud validation, ANSI/CP866, local echo, raw keys, reopen and Shell return')


def check(art, bin_dir, terminal=False):
    disk = art / 'disk.img'
    shutil.copyfile(root / 'build/native-test/disk.img', disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', hold_power=True)
    with socket.socket() as listener, (art / 'qemu.log').open('w') as log:
        listener.bind(('127.0.0.1', 0))
        listener.listen(1)
        listener.settimeout(25)
        port = listener.getsockname()[1]
        args = launcher['qemu_argv'](opts, str(art), esp)
        args.extend(('-chardev', f'socket,id=uart2,host=127.0.0.1,port={port}', '-serial', 'chardev:uart2'))
        vm = subprocess.Popen(args, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            peer, _ = listener.accept()
            with peer:
                serial = art / 'serial.log'
                deadline = time.monotonic() + 30
                while time.monotonic() < deadline:
                    if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text():
                        break
                    time.sleep(.1)
                else:
                    raise ValueError('guest did not boot')

                # OVMF can use COM2 as an EFI console. Drain that output
                # after the kernel announces boot and before launching the probe.
                peer.setblocking(False)
                while True:
                    try:
                        if not peer.recv(65536):
                            raise ValueError('COM2 disconnected during boot')
                    except BlockingIOError:
                        break
                ui = desktop['Desktop'](art)
                if terminal:
                    check_terminal(ui, peer)
                    return
                ui.click(32, 754)
                ui.click(100, 699)
                for key in 'serprobe':
                    ui.key(key)
                ui.key('ret')

                peer.settimeout(14)
                written = bytearray()
                while len(written) < TOTAL:
                    chunk = peer.recv(TOTAL - len(written))
                    if not chunk:
                        raise ValueError('COM2 disconnected early')
                    written.extend(chunk)
                expected = payload(17, 3)
                if written != expected:
                    first = next(index for index, (got, want) in enumerate(zip(written, expected)) if got != want)
                    actual_slice = written[first:first + 16].hex()
                    expected_slice = expected[first:first + 16].hex()
                    raise ValueError(f'COM2 mismatch at byte {first}: got {actual_slice}, expected {expected_slice}')
                peer.sendall(payload(31, 9))

                deadline = time.monotonic() + 14
                while time.monotonic() < deadline:
                    fs = Fat32(disk.read_bytes())
                    if any(item.name == 'SERIAL.TXT' for item in fs.root()):
                        status = fs.read('/SERIAL.TXT')
                        if status == b'P':
                            print('PASS COM2 full-duplex wraparound, framing, exclusive ownership and exit cleanup')
                            return
                        raise ValueError(f'Ring 3 serial probe failed at {status!r}')
                    time.sleep(.25)
                raise ValueError('guest did not finish reading COM2')
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--terminal', action='store_true', help='exercise the desktop Terminal')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-uart-') as work:
        check(Path(work), args.bin_dir.resolve(), args.terminal)

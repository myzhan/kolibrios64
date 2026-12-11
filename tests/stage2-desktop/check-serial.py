#!/usr/bin/env python3
"""Verify native serial protocols and desktop Terminal in isolated VMs."""
import argparse
import os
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


def check_acm_fixture(art):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    boot = art / 'EFI' / 'BOOT'
    boot.mkdir(parents=True)
    subprocess.run([host, "-iInclude 'fasm2.inc'", HERE / 'cdc-acm-fixture.asm', boot / 'BOOTX64.EFI'],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    result = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                             '-bios', root / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{art}',
                             '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                             '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                            timeout=30)
    if result.returncode != 67:
        raise SystemExit(f'CDC-ACM fixture exited with status {result.returncode}')
    print('PASS CDC-ACM interface binding, line coding and DTR/RTS TRBs, bulk data, queue wrap and RX cancellation')


def payload(multiplier, offset):
    return bytes((((i * multiplier) ^ (i >> 8)) + offset) & 255 for i in range(TOTAL))


def check_terminal(ui, peer, usb=False):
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
    if usb:
        ui.key('left')  # The port range wraps through COM6 (CDC-ACM).
        ui.key('left')
        ui.wait('COM5 selection', interface('5', 450, 301, 'e9edf2', '365672'))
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
    ui.wait('CP866 and ANSI over serial', serial_text('UART ПРИВЕТ', 224, 272, 'aa0000'))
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
    # The next desktop application can occupy the second cascade position.
    cascaded_setup = interface('Serial Terminal', 344, 362, 'ade8f4', '182532')
    ui.wait('serial setup from Run', lambda rgb: setup(rgb) or cascaded_setup(rgb))
    port = 'COM5' if usb else 'COM2'
    print(f'PASS Terminal {port} setup, baud validation, ANSI/CP866, local echo, raw keys, reopen and Shell return')


def check(art, bin_dir, terminal=False, usb=False):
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
        args.extend(('-chardev', f'socket,id=serialpeer,host=127.0.0.1,port={port}'))
        if usb:
            args.extend(('-device', 'qemu-xhci,id=xhci'))
        else:
            args.extend(('-serial', 'chardev:serialpeer'))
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
                def attach_ftdi(device_id, previous=0):
                    reply = runtime['monitor'](
                        art, f'device_add usb-serial,id={device_id},chardev=serialpeer,'
                             'always-plugged=on,bus=xhci.0')
                    if 'Error' in reply:
                        raise ValueError(f'could not attach the USB serial port: {reply}')
                    deadline = time.monotonic() + 10
                    while serial.read_text().count('vid=0403 pid=6001') <= previous:
                        if time.monotonic() >= deadline:
                            raise ValueError('the FT232 descriptor was not discovered')
                        time.sleep(.1)

                def run_probe(mode=None):
                    ui.click(32, 754)
                    ui.click(100, 699)
                    for key in 'serprobe':
                        ui.key(key)
                    if mode:
                        ui.key('spc')
                        ui.key(mode)
                    ui.key('ret')

                def wait_status(expected, previous=None):
                    deadline = time.monotonic() + 14
                    while time.monotonic() < deadline:
                        fs = Fat32(disk.read_bytes())
                        if any(item.name == 'SERIAL.TXT' for item in fs.root()):
                            status = fs.read('/SERIAL.TXT')
                            if status == expected:
                                return
                            if status != previous:
                                raise ValueError(f'Ring 3 serial probe failed at {status!r}')
                        time.sleep(.25)
                    raise ValueError(f'Ring 3 serial probe did not report {expected!r}')

                if usb:
                    attach_ftdi('ftdi')
                if terminal:
                    check_terminal(ui, peer, usb)
                    return
                run_probe('u' if usb else None)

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

                if usb:
                    wait_status(b'W')
                    peer.sendall(b'NEXT')
                wait_status(b'P', b'W' if usb else None)
                device = 'FT232 COM5' if usb else 'COM2'
                print(f'PASS {device} full-duplex wraparound, framing, exclusive ownership and exit cleanup')
                if usb:
                    run_probe('d')
                    wait_status(b'D', b'P')
                    runtime['monitor'](art, 'device_del ftdi')
                    wait_status(b'Q', b'D')
                    # Attach after the controller acknowledges retirement of the old slot.
                    deadline = time.monotonic() + 10
                    while 'K64-USB-SLOT-RELEASED' not in serial.read_text():
                        if time.monotonic() >= deadline:
                            raise ValueError('the old FT232 slot was not retired')
                        time.sleep(.1)
                    attach_ftdi('ftdi2', previous=1)
                    run_probe('r')
                    wait_status(b'B', b'Q')
                    print('PASS FT232 removal invalidates open COM5 and a replacement opens after DMA retirement')
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path)
    parser.add_argument('--terminal', action='store_true', help='exercise the desktop Terminal')
    parser.add_argument('--usb', action='store_true', help='hot-plug an emulated FT232 USB serial device on COM5')
    parser.add_argument('--acm-fixture', action='store_true', help='exercise CDC-ACM control and bulk TRBs with a fixture')
    args = parser.parse_args()
    if args.acm_fixture and (args.terminal or args.usb):
        parser.error('--acm-fixture runs separately from the desktop checks')
    if not args.acm_fixture and args.bin_dir is None:
        parser.error('--bin-dir is required for desktop checks')
    with tempfile.TemporaryDirectory(prefix='k64-uart-') as work:
        if args.acm_fixture:
            check_acm_fixture(Path(work))
        else:
            check(Path(work), args.bin_dir.resolve(), args.terminal, args.usb)

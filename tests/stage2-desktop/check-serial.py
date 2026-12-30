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
fat_model = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))
Fat32 = fat_model['Fat32']
Fat32Error = fat_model['Fat32Error']
TOTAL = 2351


def check_serial_fixture(art, source, passed, serial='none'):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    boot = art / 'EFI' / 'BOOT'
    boot.mkdir(parents=True)
    subprocess.run([host, "-iInclude 'fasm2.inc'", HERE / source, boot / 'BOOTX64.EFI'],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    result = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                             '-bios', root / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{art}',
                             '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                             '-serial', serial, '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                            timeout=30)
    if result.returncode != 67:
        raise SystemExit(f'{source} exited with status {result.returncode}')
    print(f'PASS {passed}')


def payload(multiplier, offset):
    return bytes((((i * multiplier) ^ (i >> 8)) + offset) & 255 for i in range(TOTAL))


def check_rtdata(ui, peer):
    font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()

    def line(y, text, left=120):
        def matches(rgb):
            start = ((100 + 24 + y) * 1024 + left) * 3
            bg = rgb[start-3:start]
            for index, ch in enumerate(text):
                for row in range(9):
                    bits = font[ch * 9 + row]
                    for x in range(6):
                        off = start + 3 * (row * 1024 + 6 * index + x)
                        if (rgb[off:off+3] != bg) != bool(bits & (1 << x)):
                            return False
            return True
        return matches

    ui.key('meta_l-r')
    for ch in 'rtdata':
        ui.key(ch)
    ui.key('ret')
    ui.wait('RTDATA ready', line(9, b'TYPED CHARACTERS ARE SENT TO MODEM.'))
    peer.settimeout(5)
    ui.key('a')
    assert peer.recv(1) == b'a'
    # Leave the keyboard idle during input. Only RX can wake the example.
    cells = bytearray(b' ' * 32)
    pos = 0
    for data in (b'MODEM', b'0123456789abcdef', b'ghijklmnop', b'Q\0RS'):
        peer.sendall(data)
        for ch in data:
            pos = (pos + 1) & 31
            cells[pos] = ch or 32
        ui.wait('RTDATA receive and wrap', line(41, cells))
    ui.key('esc')
    print('PASS RTDATA COM2 key output, RX wakeup, circular text and embedded NUL')

    # The second example must reclaim COM2, perform the IRMan handshake,
    # and scroll by exactly one ten-cell row on the 201st input byte.
    ui.key('meta_l-r')
    ui.key('i')
    ui.key('r')
    ui.key('ret')
    assert peer.recv(1) == b'I'
    assert peer.recv(1) == b'R'
    for n in range(20):
        chunk = bytes((n, 0, 255, 1, 2, 3, 4, 5, 6, 7))
        peer.sendall(chunk)
        text = ''.join(f' {ch:03d}' for ch in chunk).encode()
        ui.wait(f'IRMan row {n}', line(11 + 10*n, text, 125))
    peer.sendall(bytes([200]))
    ui.wait('IRMan scroll', lambda rgb: line(11, b' 001 000 255', 125)(rgb)
            and line(201, b' 200' + b' ' * 36, 125)(rgb))
    peer.sendall(bytes([80]))
    ui.wait('IRMan launches CDP', lambda rgb: line(43, b'Please, define your CD-ROM', 70)(rgb)
            or line(43, b'Audio CD not found', 97)(rgb))
    ui.key('esc')
    ui.wait('IRMan remains after CDP closes', line(201, b' 200 080', 125))
    ui.key('esc')
    print('PASS IRMan handshake, decimal input, scroll and CDP launch')


def check_kterm(ui, peer, usb):
    def label(text, x, y, bg='f3f3f3'):
        literal = runtime['glyph_line'](text, bytes.fromhex('111111'), bytes.fromhex(bg))
        start = ((184+y)*1024 + 200+x)*3
        pitch = len(text)*24
        return lambda rgb: all(rgb[start+i*3072:start+i*3072+pitch] ==
                               literal[i*pitch:(i+1)*pitch] for i in range(16))

    def click(x, y):
        ui.click(200+x, 184+y)
        ui.move(840, 560)

    def send(text, ending, button=False):
        for ch in text:
            ui.key(ch)
        if button:
            click(362, 180)
        else:
            ui.key('ret')
        expected = text.encode()+ending
        received = peer.recv(len(expected), socket.MSG_WAITALL)
        assert received == expected, (received, expected)

    ui.key('meta_l-r')
    for ch in 'kterm':
        ui.key(ch)
    ui.key('ret')
    peer.settimeout(6)
    off = label('Not connected', 5, 201)
    ui.wait('kterm startup', off)
    click(14, 14)
    ui.wait('port settings', label('Port settings', 22, 10))
    click(189, 44)
    driver = 'usbftdi' if usb else 'uart16550'
    ui.wait('reserved COM1 and serial peer', label(driver, 134, 74, 'ffffff' if usb else 'e1e1e1'))
    click(146, 81)
    click(266, 200)
    click(46, 18)
    port = 5 if usb else 2
    ui.wait('opened', label(f'Port{port} 9600 8n1', 5, 201))
    send('hello', b'\n')
    ui.wait('outgoing message', label('> hello.', 79, 35, 'ffffff'))
    peer.sendall(b'OK\x00\r\n')
    ui.wait('incoming message', label('< OK...', 79, 51, 'ffffff'))
    for y, suffix in [(100, b'\r\n'), (42, b'')]:
        click(14, 14)
        click(224, y)
        click(266, 200)
        send('test', suffix, button=True)
    click(72, 15)
    ui.wait('cleared', label(' '*45, 7, 35, 'ffffff'))
    click(46, 18)
    ui.wait('closed', off)
    click(14, 14)
    click(118, 105)
    ui.key('9')
    ui.key('ret')
    ui.wait('reject invalid word length', label('Invalid port configuration', 5, 201))
    click(46, 18)
    ui.wait('reopened with old settings', label(f'Port{port} 9600 8n1', 5, 201))
    send('end', b'')
    ui.key('esc')
    print(f'PASS kterm COM{port} popup, TX/RX, control bytes, all suffixes, clear and reopen')


def check_terminal(ui, peer, usb=False, secondary=False):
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
    ui.wait('modem key help', interface('Connected', 216, 622, 'acbccd', '182532'))
    ui.key('f5')
    if not usb:
        ui.wait('COM2 driver', interface('16550-compatible UART',492,301,'e9edf2','365672'))
    if usb:
        for _ in range(2 if secondary else 4):
            ui.key('left')  # COM2 wraps to COM8.
        number = '7' if secondary else '5'
        ui.wait('FTDI driver', interface('FTDI USB serial bridge',492,301,'e9edf2','365672'))
        ui.wait(f'COM{number} selection', interface(number, 450, 301, 'e9edf2', '365672'))
        ui.key('up')
        ui.wait('bridge timer unchanged by default',interface('Keep',710,552,'e9edf2','365672'))
        ui.key('left')
        ui.wait('maximum latency',interface('255',710,552,'e9edf2','365672'))
        ui.key('right')
        for key in ('2','5','6'):
            ui.key(key)
        ui.wait('out-of-range latency digit ignored',interface('25 ',710,552,'e9edf2','365672'))
        ui.key('backspace')
        ui.wait('latency edit',interface('2 ',710,552,'e9edf2','365672'))
        ui.key('down')
        other, back = ('left', 'right') if secondary else ('right', 'left')
        for _ in range(2):
            ui.key(other)
        ui.key('up')
        ui.wait('other FTDI timer untouched', interface('Keep',710,552,'e9edf2','365672'))
        ui.click(640, 560)
        ui.move(910, 160)
        ui.wait('mouse changes other timer', interface('1 ',710,552,'e9edf2','365672'))
        ui.key('down')
        for _ in range(2):
            ui.key(back)
        ui.key('up')
        ui.wait('timer retained per port', interface('2 ',710,552,'e9edf2','365672'))
        ui.key('up')
        ui.wait(f'COM{number} flow control defaults to None', interface('None', 450, 552, 'e9edf2', '365672'))
        ui.key('down')
        ui.key('down')
    ui.key('down')
    for _ in range(4):
        ui.key('backspace')
    ui.key('ret')
    ui.wait('invalid baud status', interface('Could not open port.', 216, 532, 'ade8f4', '182532'))
    baud = '230400' if usb else '9600'
    for key in baud:
        ui.key(key)
    if usb:
        ui.click(300, 560)
        ui.wait('RTS/CTS flow control', interface('RTS/CTS', 450, 552, 'e9edf2', '365672'))
        ui.key('right')
        ui.wait('DTR/DSR flow control', interface('DTR/DSR', 450, 552, 'e9edf2', '365672'))
        ui.key('right')
        ui.wait('XON/XOFF flow control', interface('XON/XOFF', 450, 552, 'e9edf2', '365672'))
    # Use the mouse to enable echo and open the selected port.
    ui.click(300, 224 + 70 + 5 * 32 + 10)
    ui.wait('echo enabled', interface('On', 450, 224 + 70 + 5 * 32 + 7, 'e9edf2', '365672'))
    ui.click(264, 224 + 70 + 6 * 32 + 10)
    ui.move(910, 160)
    ui.wait('serial screen', lambda rgb: desktop['pixels'](rgb, ((192, 224),)) == ((0, 0, 0),))

    def line(label, x):
        return interface(label, x, 628, 'ade8f4', '365672')

    ui.wait('DTR asserted', line('On', 264))
    ui.wait('RTS asserted', line('On', 388))
    ui.wait('modem input labels', interface('CTS', 456, 628, 'acbccd', '182532'))
    if usb:
        carrier = interface('1', 704, 628, 'ade8f4', '182532')
        ui.wait('FTDI carrier', carrier)
        ui.key('f5')
        ui.key('f6')
        ui.wait('modem inputs after queue purge', carrier)
    if not usb:
        ui.key('f7')
        ui.wait('BREAK asserted', interface('BREAK active', 456, 628, 'ade8f4', '182532'))
        ui.key('z')  # Do not emit data while the line is held low.
        ui.key('f7')
        ui.wait('BREAK released', interface('CTS', 456, 628, 'acbccd', '182532'))
    ui.key('f3')
    ui.wait('DTR dropped independently', lambda rgb: line('Off', 264)(rgb) and line('On', 388)(rgb))
    ui.click(334, 635)
    ui.move(910, 160)
    ui.wait('RTS dropped by click', line('Off', 388))
    ui.key('f4')
    ui.wait('RTS asserted independently', lambda rgb: line('Off', 264)(rgb) and line('On', 388)(rgb))
    ui.click(214, 635)
    ui.move(910, 160)
    ui.wait('DTR asserted by click', line('On', 264))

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
    if usb:
        ui.click(300, 560)  # XON/XOFF -> None
        ui.key('right')
        ui.key('ret')
        ui.move(910, 160)
        ui.wait('hardware owns RTS', line('Auto', 388))
        ui.key('f4')
        ui.key('f3')
        ui.wait('RTS stays automatic', lambda rgb: line('Auto', 388)(rgb) and line('Off', 264)(rgb))
        ui.key('esc')
        ui.wait('flow test closed', setup)

    ui.key('esc')
    ui.wait('same Shell prompt', prompt)

    # The Run command opens serial setup before starting a local Shell.
    ui.key('esc')
    ui.click(32, 754)
    ui.click(100, 699)
    for key in ('t', 'e', 'r', 'm', 'spc', 's', 'e', 'r', 'i', 'a', 'l', 'ret'):
        ui.key(key)
    # The second cascade position is clamped above the 28px taskbar.
    serial_height = 25 * 16 + 24
    cascaded_y = min(340, 768 - 28 - serial_height)
    cascaded_setup = interface('Serial Terminal', 344, cascaded_y + 22, 'ade8f4', '182532')
    ui.wait('serial setup from Run', lambda rgb: setup(rgb) or cascaded_setup(rgb))
    port = f'COM{number}' if usb else 'COM2'
    print(f'PASS Terminal {port} setup, modem signals, DTR/RTS, baud validation, ANSI/CP866, local echo, raw keys, reopen and Shell return')


def check(art, bin_dir, terminal=False, usb=False, secondary=False, source=None, rtdata=False, kterm=False):
    disk = art / 'disk.img'
    default = 'build/fs-v1/disk-desktop.img' if kterm else 'build/native-test/disk.img'
    shutil.copyfile(source or root / default, disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', hold_power=True)
    with socket.socket() as listener, (art / 'qemu.log').open('w') as log:
        listener.bind(('127.0.0.1', 0))
        listener.listen(1)
        listener.settimeout(25)
        port = listener.getsockname()[1]
        args = launcher['qemu_argv'](opts, str(art), esp, input_devices=not usb)
        args.extend(('-chardev', f'socket,id=serialpeer,host=127.0.0.1,port={port}'))
        if usb:
            if secondary:
                args.extend(('-device', 'qemu-xhci,id=first', '-chardev', 'null,id=other',
                             '-device', 'usb-serial,bus=first.0,chardev=other,always-plugged=on'))
            args.extend(('-device', 'qemu-xhci,id=xhci',
                         '-trace', 'enable=usb_serial_set_flow_control',
                         '-trace', 'enable=usb_serial_set_xonxoff'))
            # Exercise cold enumeration for Terminal. The dedicated USB
            # probe below still hot-adds, removes and replaces the FT232.
            if terminal or kterm:
                args.extend(('-device', 'usb-serial,id=ftdi,chardev=serialpeer,'
                             'always-plugged=on,bus=xhci.0'))
            for hid in launcher['usb_input_devices']('xhci', first_port=3):
                args.extend(('-device', hid))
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
                    wait_ftdi(previous)

                def wait_ftdi(previous):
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
                    if terminal or kterm:
                        wait_ftdi(int(secondary))
                    else:
                        attach_ftdi('ftdi')
                if kterm:
                    return check_kterm(ui, peer, usb)
                if rtdata:
                    return check_rtdata(ui, peer)
                if terminal:
                    check_terminal(ui, peer, usb, secondary)
                    if usb:
                        require_xon_xoff(art, opens=2)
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
                if usb:
                    require_xon_xoff(art)
                details = ', modem status, DTR control and flow settings' if usb else ''
                print(f'PASS {device} full-duplex wraparound, framing, exclusive ownership and exit cleanup{details}')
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
                try:
                    vm.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    # Preserve the original failure if QEMU stops responding.
                    vm.kill()
                    vm.wait()


def require_xon_xoff(art, opens=1):
    trace = (art / 'qemu.log').read_text()
    observed = sum('usb_serial_set_flow_control' in line and line.endswith('flow control 4')
                   for line in trace.splitlines())
    if observed < opens:
        raise ValueError('QEMU did not observe the FTDI XON/XOFF protocol')
    if trace.count('xon 0x11 xoff 0x13') < opens:
        raise ValueError('QEMU did not observe the FTDI XON and XOFF bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path)
    parser.add_argument('--disk', type=Path, help='copy this FAT32 test image into the isolated VM')
    parser.add_argument('--kterm', action='store_true', help='exercise kterm on COM2 or COM5')
    parser.add_argument('--rtdata', action='store_true', help='exercise the RTDATA COM2 example')
    parser.add_argument('--terminal', action='store_true', help='exercise the desktop Terminal')
    parser.add_argument('--usb', action='store_true', help='use FT232 on COM5 (cold boot for Terminal, hot-plug for the probe)')
    parser.add_argument('--secondary', action='store_true', help='run USB Terminal on COM7 with COM5 occupied')
    fixtures = parser.add_mutually_exclusive_group()
    fixtures.add_argument('--uart-fixture', action='store_true', help='exercise the UART against an emulated 16550')
    fixtures.add_argument('--acm-fixture', action='store_true', help='exercise CDC-ACM control and bulk TRBs with a fixture')
    fixtures.add_argument('--ftdi-fixture', action='store_true', help='exercise FTDI UART model selection and high-speed TRBs')
    args = parser.parse_args()
    if args.secondary and not (args.terminal and args.usb):
        parser.error('--secondary requires --terminal and --usb')
    fixture = args.uart_fixture or args.acm_fixture or args.ftdi_fixture
    if args.kterm and (args.terminal or args.rtdata or fixture):
        parser.error('--kterm requires a dedicated desktop session')
    if args.rtdata and (args.terminal or args.usb or fixture):
        parser.error('--rtdata uses a dedicated COM2 session')
    if fixture and (args.terminal or args.usb):
        parser.error('fixtures run separately from the desktop checks')
    if not fixture and args.bin_dir is None:
        parser.error('--bin-dir is required for desktop checks')
    with tempfile.TemporaryDirectory(prefix='k64-uart-') as work:
        if args.uart_fixture:
            check_serial_fixture(Path(work), 'uart-fixture.asm',
                                 'UART scratch and modem loopback, RX/TX purge with FIFO on and off', serial='null')
        elif args.acm_fixture:
            check_serial_fixture(Path(work), 'cdc-acm-fixture.asm',
                              'CDC-ACM interface binding, line coding, masked DTR/RTS, split and complete SERIAL_STATE, notification recovery at ring wrap, repeated faults, removal during reset, bulk data, queue wrap and RX cancellation')
        elif args.ftdi_fixture:
            check_serial_fixture(Path(work), 'ftdi-fixture.asm',
                              'FTDI model selection, AM/BM recovery, bulk, modem and flow control, synchronous GPIO, MPSSE and mode cancellation')
        else:
            check(Path(work), args.bin_dir.resolve(), args.terminal, args.usb, args.secondary, args.disk, args.rtdata, args.kterm)

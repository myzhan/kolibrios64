"""Send Consumer Control packets through an independent QEMU USB endpoint."""
from contextlib import contextmanager
from functools import cache
import json
from pathlib import Path
import re
import runpy
import socket
import tempfile
import time

HERE = Path(__file__).resolve().parent

# QEMU's boot keyboard has no playback reports. Use the USB tablet as
# a packet transport. Bits 9..14 of the 16-bit X field are six separate
# Consumer usages. Ignore the buttons, Y and wheel. The guest never binds
# this interface as a pointer, and no scan code is injected into the guest.
CONTROLS = {
    'audionext': (0xb5, 0x119),
    'audioprev': (0xb6, 0x110),
    'audiostop': (0xb7, 0x124),
    'audioplay': (0xcd, 0x122),
    'ac_back': (0x224, 0x16a),
    'ac_forward': (0x225, 0x169),
}


@cache
def xhci():
    return runpy.run_path(str(HERE / 'check-xhci.py'))


@contextmanager
def kernel(bin_dir):
    fields = [0x95, 17, 0x81, 3, 0x95, len(CONTROLS)]
    for usage, _ in CONTROLS.values():
        fields.extend((10, usage & 255, usage >> 8))
    fields.extend((0x81, 2, 0x95, 25, 0x81, 3))
    with tempfile.TemporaryDirectory(prefix='k64-consumer-') as tmp:
        yield xhci()['consumer_kernel'](Path(tmp), bin_dir, fields)


def configure(argv, art):
    argv.extend(('-device', 'usb-tablet,id=media,bus=k64usb.0,port=3',
                 '-qmp', f'unix:{art / "qmp.sock"},server=on,wait=off'))


def mouse(art):
    xhci()['select_mouse'](art, r'(?:USB|HID) Mouse')


def ready(art):
    if (art / 'serial.log').read_bytes().splitlines().count(b'K64-TEST-MEDIA-BOUND') != 1:
        raise ValueError('expected one xHCI Consumer Control endpoint')
    mouse(art)


def key(ui, name):
    """Wait for the guest decoder to observe both edges before continuing."""
    qmp = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']
    art = ui.art
    serial = art / 'serial.log'
    make = CONTROLS[name][1]
    index = tuple(CONTROLS).index(name)
    xhci()['select_mouse'](art, 'Tablet')
    try:
        with socket.socket(socket.AF_UNIX) as connection:
            connection.settimeout(10)
            connection.connect(str(art / 'qmp.sock'))
            with connection.makefile('rwb') as stream, serial.open('rb') as log:
                if 'QMP' not in json.loads(stream.readline()):
                    raise ValueError('missing QMP greeting')
                qmp(stream, 'qmp_capabilities')
                log.seek(0, 2)
                for pressed, expected in ((True, make), (False, make | 0x80)):
                    # Stay away from bit transitions on coordinate rescaling.
                    value = 0x100 | (int(pressed) << (9 + index))
                    qmp(stream, 'input-send-event', events=[
                        {'type': 'abs', 'data': {'axis': 'x', 'value': value}}])
                    deadline = time.monotonic() + 4
                    data = b''
                    while True:
                        data += log.read()
                        edges = re.findall(rb'K64-TEST-MEDIA-KEY-([0-9A-F]{3})', data)
                        if edges or time.monotonic() >= deadline:
                            break
                        time.sleep(.02)
                    if [int(v, 16) for v in edges] != [expected]:
                        raise ValueError(f'{name} expected {expected:03X}, got {edges!r}')
    finally:
        mouse(art)

#!/usr/bin/env python3
"""Check FT232 Control Center with and without QEMU's UART-only FTDI."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}',
                       devices=('qemu-xhci,id=xhci', 'qemu-xhci,id=secondary'), chardevs=('null,id=ftdipeer','null,id=firstpeer')):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'ft232cc')

        def message(text):
            return lambda frame: MATCH(frame, 204, 152, text,
                                       bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

        ui.wait('device initially missing', message('No FTDI connected'))
        reply = DESKTOP['runtime']['monitor'](
            art, 'device_add usb-serial,id=ftdi,chardev=ftdipeer,always-plugged=on,bus=secondary.0')
        assert 'Error' not in reply, reply
        ui.wait('FTDI enumerated', lambda _: 'vid=0403 pid=6001' in serial.read_text())
        ui.key('ret')
        ui.wait('device claimed', message('Set pin directions, then select Apply.'))
        def selected(port, timer):
            def check(frame):
                return all(MATCH(frame, x, 172, text, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
                           for x,text in ((204,port),(398,str(timer))))
            ui.wait(f'{port} latency {timer}',check)

        selected('COM7',16)
        ui.click(558,302)
        selected('COM7',17)
        reply = DESKTOP['runtime']['monitor'](
            art, 'device_add usb-serial,id=first,chardev=firstpeer,always-plugged=on,bus=xhci.0')
        assert 'Error' not in reply, reply
        ui.wait('both bridges enumerated', lambda _: serial.read_text().count('vid=0403 pid=6001')>=2)
        ui.key('tab')
        selected('COM5',16)
        ui.key('minus')
        selected('COM5',15)
        ui.click(372,302)
        selected('COM7',17)
        ui.click(292, 235)
        ui.key('ret')
        ui.wait('emulator reports unavailable GPIO', message('FTDI operation failed'))
        ui.key('esc')
        ui.wait('closed after unsupported operation', lambda frame: not message('FTDI operation failed')(frame))
        AC97SND['run_command'](ui, 'ft232cc')
        ui.wait('port reusable after optional request stalls', message('Set pin directions, then select Apply.'))
        selected('COM5',15)
        ui.key('tab')
        selected('COM7',17)
        DESKTOP['runtime']['monitor'](art, 'device_del ftdi')
        ui.wait('active bridge unplugged', message('No FTDI connected'))
        ui.key('tab')
        selected('COM5',15)
        ui.key('esc')
    print('PASS: FT232 Control Center hot-plug, dual-port latency, GPIO errors and port reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ft232cc.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())

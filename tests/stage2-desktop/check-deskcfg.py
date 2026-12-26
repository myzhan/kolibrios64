#!/usr/bin/env python3
"""Exercise DeskCfg's immediate controls and stopped-dock persistence."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
dock = runpy.run_path(str(HERE / 'check-dock.py'))
HW = dock['HW']
ROOT = dock['ROOT']


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = dock['fixture_manifest'](builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    volume_model = dock['FAT']['Fat32']

    def boot(guest):
        return HW['machine'](guest, bin_dir, serial=f'file:{guest / "serial.log"}',
                             drives=(drive,), devices=('virtio-blk-pci,drive=desktop',))

    def launch(guest, command='deskcfg'):
        serial = guest / 'serial.log'
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file()
                         and b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui = dock['DESKTOP'](guest)
        ui.key('meta_l-r')
        HW['wait_frame'](guest, 'Run', lambda frame: any(
            dock['text'](frame, x, y, 'Open a program', 'ade8f4', '182532')
            for x,y in ((214,252),(342,372))))
        for char in command:
            ui.key('slash' if char == '/' else char)
        ui.key('ret')
        return ui

    def status(guest, value):
        HW['wait_frame'](guest, value.lower().replace(' ', '-'), lambda frame: dock['text'](
            frame, 144, 396, value, 'acbccd', '182532'))

    def dock_at(guest, side, visible=True):
        x = 0 if side == 'left' else 1023
        HW['wait_frame'](guest, f'{side}-dock-{visible}', lambda frame:
                         (dock['border'](frame, x, 80) and dock['border'](frame, x, 650)) == visible)

    def saved():
        return volume_model(disk.read_bytes()).read('/SETTINGS/DOCKY64.CFG')

    startup = art / 'configure'
    with boot(startup):
        ui = launch(startup, '/deskcfg')
        status(startup, 'Docky stopped')
        HW['wait_frame'](startup, 'default-left', lambda frame:
                         HW['crop'](frame, 156, 242, 1, 1) == bytes.fromhex('365672'))
        ui.click(176, 242)            # Left, while stopped
        ui.click(174, 320)            # Full size mode
        ui.move(0, 360)
        dock_at(startup, 'left', visible=False)
        configured = saved()
        assert struct.unpack_from('<4sIII', configured) == (b'KDK1', 0, 0x201, 9)

        ui.click(300, 366)            # Start/Restart
        status(startup, 'Docky running')
        ui.move(0, 360)
        dock_at(startup, 'left')
        ui.click(165, 366)            # Stop Docky
        status(startup, 'Docky stopped')
        ui.move(0, 360)
        dock_at(startup, 'left', visible=False)
        assert saved() == configured

    restarted = art / 'reboot'
    with boot(restarted):
        ui = launch(restarted)
        status(restarted, 'Docky stopped')
        ui.key('ret')
        status(restarted, 'Docky running')
        ui.move(0, 360)
        dock_at(restarted, 'left')
        ui.click(330, 242)            # Right, while running
        ui.move(1023, 360)
        dock_at(restarted, 'right')
        ui.key('esc')
    applied = saved()
    assert struct.unpack_from('<4sIII', applied) == (b'KDK1', 4, 1, 9)
    assert applied[16:] == configured[16:]
    print('PASS DeskCfg original launch, stop/start, full size, live position changes and reboot persistence')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-deskcfg.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())

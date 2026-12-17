#!/usr/bin/env python3
"""Check Launch search paths, arguments and Kobra notifications."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
root = hw['REPO']
CALENDAR_HINT = 'TAB Focus  ARROWS Move  CTRL+F1..F12 Month  HOME Today  ESC Close'


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', root.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art/'ltest.bin'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", here/'launch-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest['/LTEST.BIN'] = probe
    local = art/'local.cfg'
    local.write_bytes(b'\xef\xbb\xbf[Main]\r\n Path = /LOCAL \r\n[debug]\r\ndebug=no\r\n')
    quiet = art/'quiet.cfg'
    quiet.write_text('[kobra]\nuse=no\n[debug]\ndebug=no\n')
    invalid = art/'broken.bin'
    invalid.write_bytes(b'not an executable')
    manifest.update({'/PROGRAMS/LAUNCH.CFG': local, '/LOCAL/QUICK CHILD.BIN': probe,
                     '/PROGRAMS/QUICK CHILD.BIN': invalid,
                     '/QUIET/LAUNCH.BIN': manifest['/PROGRAMS/LAUNCH.BIN'],
                     '/QUIET/LAUNCH.CFG': quiet})
    disk = art/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    desktop = runpy.run_path(str(here/'demo-session.py'))['Desktop']
    helpers = runpy.run_path(str(here/'check-ac97snd.py'))
    run = helpers['run_command']
    matches = helpers['mp3info']['matches']
    terminal = runpy.run_path(str(here/'check-whois.py'))['terminal_text']
    serial = art/'serial.log'
    with hw['machine'](art, bin_dir, disk, cpus=2, memory=256, serial=f'file:{serial}'):
        ui = desktop(art)
        ui.wait('boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        # Use the installed system config before starting the broker.
        run(ui, '/sys/launch calendar')
        ui.wait('Calendar without Kobra',lambda frame: any(
            matches(frame,x+24,y+300,CALENDAR_HINT,
                    bytes.fromhex('acbccd'),bytes.fromhex('182532'))
            for x,y in ((192,224),(320,344))))
        ui.key('esc')
        run(ui, 'term --exec /ltest.bin')
        statuses = [(i,terminal(f'[Program exited] Status {i}')) for i in (11,12,0,1,2,3,4,5)]
        def result(frame):
            for code,visible in statuses:
                if visible(frame):
                    if code:
                        raise AssertionError(f'Launch probe failed at stage {code}')
                    return True
            return False
        ui.wait('Launch notifications',result)
    print('PASS Launch config, search fallback, arguments, initial TID and Kobra subscription')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-launch.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

"""Check Backy on a writable volume and compare socket rows to a native probe."""
import argparse
from datetime import datetime
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art/'stest.bin'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'socket-tools-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    source = art/'data'
    source.write_bytes(bytes(range(256))*41)
    files.update({'/STEST.BIN': probe, '/SAMPLE.TXT': source, '/DOCS/Long Note.txt': source,
                  '/My Copies/KEEP.TXT': source})
    disk = art/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    desktop = runpy.run_path(str(HERE/'demo-session.py'))['Desktop']
    helpers = runpy.run_path(str(HERE/'check-ac97snd.py'))
    matches = helpers['mp3info']['matches']
    terminal = runpy.run_path(str(HERE/'check-whois.py'))['terminal_text']
    serial = art/'serial.log'
    with HW['machine'](art, bin_dir, cpus=2, memory=256, serial=f'file:{serial}',
                       drives=[f'if=none,id=desk,format=raw,file={disk}'],
                       devices=['virtio-blk-pci,drive=desk','e1000']):
        ui = desktop(art)
        ui.wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        helpers['run_command'](ui, 'term --exec /stest.bin')
        errors = [terminal(f'[Program exited] Status {i}') for i in range(1,12)]
        bg = bytes.fromhex('182532')
        ink = bytes.fromhex('e9edf2')

        def opened(frame):
            for code, error in enumerate(errors, 1):
                if error(frame):
                    raise AssertionError(f'probe failed at step {code}')
            return matches(frame,262,132,'Socket=',ink,bg)

        ui.wait('socket list', opened)
        fs = FAT(disk.read_bytes(),long_names=True)
        for directory, name in [('/', 'sample.txt'), ('/My Copies', 'long note.txt')]:
            backups = [e.name for e in fs.readdir(directory) if re.fullmatch(
                re.escape(name)+r'_\d{4}\.\d\d\.\d\d_\d\d\.\d\d\.\d\d\.bak', e.name, re.I)]
            assert len(backups) == 1, (directory,backups)
            # Reject malformed calendar fields even if the layout matches.
            datetime.strptime(backups[0][len(name)+1:-4], '%Y.%m.%d_%H.%M.%S')
            assert fs.read(directory.rstrip('/')+'/'+backups[0]) == source.read_bytes()
        rows = list(struct.iter_unpack('<IBBHQ',fs.read('/observed.bin')))
        assert len(rows) == 2 and rows[0][-1] == rows[1][-1] > 0
        for i,(number,proto,state,port,pid) in enumerate(rows):
            protocol = {6:'TCP',17:'UDP'}[proto]
            line = f'Socket={number} PID={pid} state={state} {protocol} {port}'
            ui.wait(line, lambda f: matches(f,262,132+i*16,line,ink,bg))
        ui.key('esc')
        def first(port):
            line = f'Socket={16+port} PID={pid} state=0 UDP {port}'
            ui.wait(line, lambda f: matches(f,262,132,line,ink,bg))

        first(30001)
        for key, port in [('pgdn',30024), ('end',30254), ('pgup',30231), ('home',30001)]:
            ui.key(key)
            first(port)
        ui.key('esc')
        ui.wait('probe exit', terminal('[Program exited] Status 0'))
        ui.key('esc')
        helpers['run_command'](ui, 'socketdbg')
        ui.wait('closed sockets',lambda f: matches(f,262,132,'No open sockets',bytes.fromhex('acbccd'),bg))
    print('PASS: Backy names and bytes, socket snapshot bounds, 259 rows with paging, 379 UDP/TCP records and exit cleanup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stest.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

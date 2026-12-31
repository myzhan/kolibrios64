#!/usr/bin/env python3
"""Compile the original Beat in the guest and record its two PlayNote samples."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
compiler = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
volume = runpy.run_path(str(HERE/'check-volume.py'))
beat = runpy.run_path(str(HERE/'check-beat.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
FONT = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()


def pixel(frame, x, y):
    i = 3*((34+y)*1024+10+x)
    return frame[i:i+3]


def label(frame, x, y, text):
    # The button background can be a gradient. Compare the complete 8x16
    # masks using the paper color sampled separately on each scan line.
    for row in range(16):
        paper = pixel(frame, x-1, y+row)
        for i, c in enumerate(text):
            bits = FONT[16*ord(c)+row]
            for col in range(8):
                if (pixel(frame, x+8*i+col, y+row) != paper) != bool(bits & (1<<col)):
                    return False
    return True


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: v for p, v in files.items() if '/TCC/INCLUDE/' in p or p in
                ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                 '/PROGRAMS/PLAYNOTE.BIN', '/SYS/MEDIA/PLAYNOTE', SDK+'BUILD/BEAT.RSP')}
    for name in ('Beat.c', 'Beat_lang.h', 'Beat_lib.h', 'Beep1.raw', 'Beep2.raw', 'kolibrisys.h'):
        path = SDK+'BEAT/'+name.upper()
        manifest[path] = files[path]
        if name != 'kolibrisys.h':
            original = ROOT.parent/'kolibrios/programs/media/Beat'/name
            if original.is_file():
                assert Path(files[path]).read_bytes() == original.read_bytes(), path
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    recording = work/'beat.wav'
    art = work/'vm'
    with volume['machine'](art, bin_dir, disk, recording):
        ui, run, line, _ = compiler['compiler_session'](art, disk)
        target = '/beat.bin'
        run('tcc @'+SDK.lower()+'build/beat.rsp -MD -o '+target)
        line('TCC: '+target)
        line('[Program exited] Status 0')
        ui.key('esc')
        fs = compiler['Fat32'](disk.read_bytes(), long_names=True)
        deps = fs.read('/BEAT.D').upper()
        for file in ('BEAT.C', 'BEAT_LIB.H', 'BEAT_LANG.H', 'KOLIBRISYS.H'):
            assert (SDK+'BEAT/'+file).encode() in deps, deps
        binary = fs.read(target.upper())
        assert binary.startswith(b'K64APP01') and b'Beat 2020.05.17' in binary
        print('PASS guest KTCC Beat.c, Beat_lib.h and Beat_lang.h, native K64 executable')
        desktop = ui.wait('desktop', lambda f: f[:3072*50])
        run(target)

        def tempo(value):
            ui.wait('BPM '+value, lambda f: label(f, 193-4*len(value), 98, value))

        def button(name):
            ui.wait(name, lambda f: label(f, 165-4*len(name), 126, name))

        tempo('100')
        button('Start')
        ui.key('right')
        tempo('101')
        ui.key('ctrl-right')
        tempo('115')
        ui.click(230, 140)
        tempo('116')
        ui.key('comma')
        ui.key('comma')
        ui.wait('2/4 meter', lambda f: label(f, 266, 98, '2/4'))
        ui.key('1')
        ui.wait('accent on first beat', lambda f: pixel(f, 20, 75) != pixel(f, 190, 75))
        ui.key('spc')
        button('Stop')
        time.sleep(2.8)
        ui.key('spc')
        button('Start')
        before = ui.wait('counter paper', lambda f: pixel(f, 25, 16))
        ui.key('slash')
        ui.wait('inverted counter', lambda f: pixel(f, 25, 16) != before)
        ui.key('esc')
        ui.wait('close Beat', lambda f: f[:len(desktop)] == desktop)
        print('PASS Beat tempo, preset, mouse, meter, accent, start/stop and counter inversion')
    beat['audio'](recording)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-beat.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

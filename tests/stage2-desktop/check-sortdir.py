#!/usr/bin/env python3
"""Exercise the native SortDir client on CP866 BDFE records and a private FAT32 disk."""
import argparse
import struct
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/SORTDIR.BIN', '/LIB/SORT.K64', '/PROGRAMS/TERM.BIN', '/PROGRAMS/KIV.BIN')}
    cases = {'Z/INNER': 4, 'X.TXT': 4, 'FLAT': 8, 'A.BIN': 8, 'C.1.TXT': 1, 'Я.TXT': 2, 'имя.bin': 5}
    for i, (name, size) in enumerate(cases.items()):
        path = work / f'source-{i}'
        path.write_bytes(bytes(size))
        manifest['/DIR/' + name] = path
    # KIV enumerates UTF-8 names without materializing a BDFE list.
    # Bytewise order would put uppercase Я ahead of lowercase а.
    pictures = [('START.PPM','d83529'), ('альбом.ppm','21c872'),
                ('Яблоко.ppm','2255cf'), ('图片.ppm','cf7f33')]
    for index,(name,rgb) in enumerate(pictures):
        path = work / f'image-{index}'
        path.write_bytes(b'P6\n8 8\n255\n' + bytes.fromhex(rgb)*64)
        manifest['/PICS/'+name] = path
    raw = bytearray(builder['build_image'](manifest=manifest)[0])
    tree = Fat32(raw, long_names=True)
    offset = raw.index(b'X       TXT', tree.cluster_off(tree.resolve('/DIR').cluster))
    date = ((2070-1980)<<9) | (12<<5) | 17
    struct.pack_into('<H', raw, offset+16, date)
    struct.pack_into('<H', raw, offset+18, date)
    struct.pack_into('<H', raw, offset+24, date)
    disk.write_bytes(raw)
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'sortdir ' + args:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
            ui.key('ret')

        def line(text):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    for i in range(17):
                        at = ((y+16*i)*1024+x)*3
                        if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                               for r in range(16)):
                            return True
                return False
            ui.wait(text, visible)

        def convert(args, output):
            run(args)
            line('Saved /' + output)
            line('[Program exited] Status 0')
            ui.key('esc')

        convert('/dir /n', 'n')
        convert('-e /dir /e', 'e')
        convert('-s /dir /s', 's')
        convert('-r -s /dir /r', 'r')
        for mode in ('m', 'a', 'c'):
            convert(f'-{mode} /dir /{mode}', mode)
        launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        launch(ui,'kiv /pics/start.ppm')
        ui.move(940,650)
        # Run may place KIV at either of the two desktop cascade offsets.
        sample = (440*1024+576)*3
        for key,index in ((None,0),("right",1),("right",2),("right",3),("right",0),("left",3)):
            if key:
                ui.key(key)
            name,rgb = pictures[index]
            ui.wait('KIV '+name,lambda frame:frame[sample:sample+3] == bytes.fromhex(rgb))
    fs = Fat32(disk.read_bytes(), long_names=True)

    def listing(key):
        return fs.read('/' + key).decode('cp866').lower().splitlines()

    names = ['z/', 'a.bin', 'c.1.txt', 'flat', 'x.txt', 'имя.bin', 'я.txt']
    assert listing('N') == names, listing('N')
    assert listing('E') == ['z/', 'flat', 'a.bin', 'имя.bin', 'c.1.txt', 'x.txt', 'я.txt'], listing('E')
    size = ['z/', 'a.bin', 'flat', 'имя.bin', 'x.txt', 'я.txt', 'c.1.txt']
    assert listing('S') == size, listing('S')
    assert listing('R') == ['z/'] + size[:0:-1], listing('R')
    for mode in ('M', 'A', 'C'):
        assert listing(mode)[:2] == ['z/', 'x.txt'], listing(mode)
    print('PASS SORT.K64 KIV UTF-8 navigation, CP866, folders first, extension, size, reverse and three time fields')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sortdir-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())

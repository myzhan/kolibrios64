#!/usr/bin/env python3
"""Exercise /SYS/GMON and /SYS/HDD_INFO with only their original paths installed."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
matches = setup['MATCH']
Fat32 = setup['FAT']


def fixtures():
    # Original HDD_INFO stores both dump types with every ATA word swapped.
    def swap(data):
        return bytes(data[i ^ 1] for i in range(len(data)))

    ident, smart, thresholds = bytearray(512), bytearray(512), bytearray(512)
    struct.pack_into('<H', ident, 0, 0x40)
    struct.pack_into('<H', ident, 166, 0x4400)
    struct.pack_into('<Q', ident, 200, 0x123456789)
    ident[54:94] = swap(b'64-bit ATA disk'.ljust(40))
    ident[510] = 0xa5
    smart[0] = thresholds[0] = 16
    struct.pack_into('<BHBB', smart, 2, 5, 3, 100, 95)
    smart[7:13] = bytes.fromhex('ab8967452301')
    thresholds[26:28] = bytes((5, 36))
    for block in ident, smart, thresholds:
        block[511] = -sum(block) & 255
    return swap(ident), swap(smart + thresholds)


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/GMON', '/SYS/HDD_INFO', '/SYS/File Managers/OPENDIAL',
                                       '/PROGRAMS/RUN.BIN', '/LIB/UNICODE.K64')}
    ident, smart = fixtures()
    prefix = 'Диск ' + 'long name ' * 9
    model, health = prefix+'identify.nfo', prefix+'health.smt'
    broken = bytearray(smart)
    broken[-25] ^= 1
    for name, data in ((model, ident), (health, smart), ('BAD.SMT', broken)):
        source = work/name
        source.write_bytes(data)
        manifest['/'+name] = source

    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return Fat32(disk.read_bytes(), long_names=True)

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        def type_text(value):
            for c in value:
                ui.key({'/': 'slash', '_': 'shift-minus', '.': 'dot'}.get(c, c))
            ui.key('ret')

        def launch(path):
            ui.open_run()
            type_text(path.lower())
            ui.move(944, 690)

        def click(x, y):
            ui.click(x, y)
            ui.move(944, 690)

        launch('/SYS/GMON')
        white, blue = bytes.fromhex('ffffff'), bytes.fromhex('5080d0')
        digits = {runtime['glyph_line'](d, white, blue): d for d in '0123456789'}

        def number(f, x, y):
            value = ''
            for i in range(20):
                start = ((174+y)*1024 + 300+x+i*8)*3
                cell = b''.join(f[j:j+24] for j in range(start, start+16*3072, 3072))
                if cell not in digits:
                    break
                value += digits[cell]
            return int(value or '0')

        def gmon(value, x, y, bg='5080d0'):
            ui.wait(value, lambda f: matches(f, 300+x, 174+y, value, white, bytes.fromhex(bg)))

        gmon('2', 150, 286)
        gmon('N/A', 150, 418)
        total = ui.wait('total memory KiB', lambda f: number(f, 150, 374))
        assert 0 < total <= 256*1024
        mhz = ui.wait('TSC MHz', lambda f: number(f, 150, 396))
        ui.key('f2')
        click(338, 505)
        gmon('Continuous (C)', 18, 324, '28549e')
        click(340, 428)
        gmon('Running', 126, 284)
        def beyond_limit(frame):
            checked = number(frame, 126, 360)
            return checked if checked > 8192 else 0

        first = ui.wait('beyond one-shot limit', beyond_limit)
        click(412, 428)
        ui.key('f1')
        gmon('Online CPUs', 12, 286)
        ui.key('f2')
        gmon('Integer', 18, 246, '28549e')
        ui.wait('same worker continues across tabs', lambda f: number(f, 126, 360) > first)
        click(340, 428)
        gmon('Ready', 126, 284)
        stopped = ui.wait('completed batches', lambda f: number(f, 126, 360))
        assert stopped > first
        gmon(str(stopped), 126, 360)
        ui.key('c')
        gmon('Continuous (C)', 18, 324, '4070c0')
        ui.key('ret')
        gmon('Passed', 126, 284)
        gmon('8192', 126, 360)
        ui.key('c')
        click(556, 428)
        gmon('Memory', 234, 246, '28549e')
        gmon('Running', 126, 284)
        ui.key('esc')
        ui.wait('GMON closes during stress', lambda f: not matches(f, 312, 534, 'Batches', white, blue))
        print(f'PASS /SYS/GMON, {total} KiB, {mhz} MHz TSC, {first} -> {stopped} checked batches, one-shot')

        launch('/SYS/HDD_INFO')
        ink = bytes.fromhex('142537')
        x, y = ui.wait('HDD_INFO', lambda f: next(((a,b) for a,b in ((192,224), (320,344), (320,340))
                       if matches(f, a+16, b+8, 'HDD Info', ink, white)), None))

        def hdd(value, dx, dy, fg=ink, bg=white):
            ui.wait(value, lambda f: matches(f, x+dx, y+dy, value, fg, bg))

        def picker(title):
            ui.wait(title, lambda f: any(runtime['caption_at'](f, title, a, b)
                                         for a,b in ((200,204), (328,324), (328,320))))

        def control():
            ui.key('6')
            hdd('Load', 150, 133, ink, bytes.fromhex('e6ebef'))

        def select(name):
            names = [entry.name for entry in volume().root()]
            ui.key('home')
            for _ in range(names.index(name)):
                ui.key('down')
            ui.key('ret')

        control()
        click(x+166, y+140)
        picker('Open file')
        select(model)
        hdd('64-bit ATA disk', 232, 74)
        hdd(str(0x123456789), 232, 146)
        control()
        click(x+166, y+176)
        picker('Open file')
        select(health)
        hdd('36', 168, 86)
        hdd('0123456789AB', 208, 86)
        ui.key('f4')
        ui.key('f8')
        picker('Open file')
        select('BAD.SMT')
        hdd('Could not load the dump.', 16, 279)
        hdd('0123456789AB', 208, 86)
        ui.key('f2')
        type_text('/missing/f.smt')
        hdd('Could not save the dump.', 16, 279)
        control()
        for row, suffix in ((133,'identify.nfo'), (169,'health.smt')):
            hdd(suffix, 202 + (52-len(suffix))*8, row)
        click(x+100, y+140)
        picker('Save file')
        ui.key('esc')
        hdd('identify.nfo', 202+40*8, 133)

        # Copy the entire scrolled field, then edit its tail to save a
        # distinct UTF-8 name. A clipped path would change the directory entry.
        ui.key('2')
        ui.key('f2')
        for key in ('ctrl-c', 'ctrl-x', 'ctrl-v', 'end', 'backspace'):
            ui.key(key)
        type_text('x')
        hdd('Dump saved.', 16, 279)
        assert volume().read('/'+model[:-1]+'x') == ident
        control()
        click(x+100, y+176)
        picker('Save file')
        ui.key('tab')
        type_text('copy.smt')
        hdd('Dump saved.', 16, 279)
        fs = volume()
        assert fs.read('/COPY.SMT') == fs.read('/'+health) == smart
        assert fs.read('/'+model) == ident and fs.read('/BAD.SMT') == broken
        print('PASS /SYS/HDD_INFO, original OPENDIAL, UTF-8 paths, checksum rejection, cancel, both dumps read back')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-monitor.', dir='/tmp') as temp:
        check(Path(temp), parser.parse_args().bin_dir.resolve())

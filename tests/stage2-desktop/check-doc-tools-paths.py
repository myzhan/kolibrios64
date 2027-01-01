#!/usr/bin/env python3
"""Run original DocPack and CropFlat paths without their .BIN aliases."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
Fat32 = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
crop = runpy.run_path(str(HERE/'check-cropflat.py'))
FASM = '/KOLIBRIOS/DEVELOP/FASM/FASM.TXT'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/SYS/DOCPACK', '/SYS/CROPFLAT', '/SYS/DEVELOP/CEDIT',
             '/KOLIBRIOS/UTILS/QUARK', '/LIB/LIBINI.K64', '/LIB/BOXLIB.K64', '/LIB/PROC_LIB.K64', FASM)
    manifest = {name: files[name] for name in paths}

    def text_block(size):
        marker = b'first block\n'
        # Put Quark's Ctrl+End caret on its own line.
        final = b'\nlast block\n'
        padding = size-len(marker)-len(final)
        return marker + (b'0123456789abcdef\n'*(padding//17+1))[:padding] + final

    # The system manual is deliberately absent from this disk. It must
    # come from the same English sources as the stock /SYS/DOCS copies.
    manual = Path(files['/SYS/DOCS/SYSFUNCS.TXT']).read_bytes()
    fasm = Path(files[FASM]).read_bytes()
    for path, size in (('/SYS/DOCS/STACK.TXT', 320*1024),
                       ('/SYS/DOCS/MTDBG.TXT', 512*1024),
                       ('/SYS/DOCS/INI.TXT', 512*1024+1)):
        source = work/Path(path).name
        source.write_bytes(text_block(size))
        manifest[path] = source

    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True, memory=256) as ui:
        def typed(value):
            for c in value:
                key = {' ': 'spc', '/': 'slash', '.': 'dot', ',': 'comma', '-': 'minus'}.get(c, c)
                ui.key('shift-'+key.lower() if c.isupper() else key)
            ui.key('ret')

        def text(label, x, y, bg='eaeaea', ink='000000'):
            ui.wait(label, lambda f: matches(f, x, y, label, bytes.fromhex(ink), bytes.fromhex(bg)))

        def document(letter, caption, dest, content, *, preserve_spaces=False):
            ui.open_run()
            typed('/sys/docpack '+letter)
            ui.move(935, 706)
            text(caption, 158, 150, 'ffffff')
            ui.key('ctrl-end')
            text(str(content.count(b'\n')+1)+' ', 199, 648)
            if preserve_spaces:
                # The stock FASM manual contains significant line-end
                # whitespace. Export every byte through CEdit's option.
                ui.click(616, 98)
                text('[x] Trim at save', 597, 153)
                ui.click(620, 158)
                ui.click(616, 98)
                text('[ ] Trim at save', 597, 153)
                ui.key('esc')
                ui.move(935, 706)
            ui.key('ctrl-s')
            text('Save as', 159, 582)
            typed(dest)
            text('Saved', 374, 648)
            actual = Fat32(disk.read_bytes(), long_names=True).read(dest)
            assert actual == content, (dest, len(actual), len(content))
            ui.key('ctrl-w')

        document('S', 'SYSFUNCS.TXT', '/sys64.txt', manual)
        document('n', 'STACK.TXT', '/max.txt', text_block(320*1024))
        # Without a browser, FASM opens the local SDK manual via IPC.
        document('f', 'FASM.TXT', '/fasm.txt', fasm, preserve_spaces=True)
        print('PASS /SYS/DOCPACK embedded sysfuncs, exact CEdit capacity and offline FASM manual',
              len(manual), 320*1024, len(fasm), 'bytes saved unchanged')

        ui.open_run()
        typed('/sys/docpack i')
        ui.move(935, 706)
        text('Could not open.', 332, 428)
        ui.key('d')
        text('first block', 155, 113, 'fcf0da', '171501')
        ui.key('ctrl-end')
        ui.wait('last block of 512 KiB in Quark', lambda f: any(
            matches(f, 155, 113+row*18, 'last block', bytes.fromhex('171501'), bytes.fromhex('fcf0da'))
            for row in (26, 27)))
        ui.key('esc')
        # Skip the underlined mnemonic in the System functions button.
        text('ystem functions', 552, 320, 'fafafa')
        ui.key('esc')
        fs = Fat32(disk.read_bytes(), long_names=True)
        assert fs.read('/SYS/DOCS/MTDBG.TXT') == text_block(512*1024)
        assert fs.read('/SYS/DOCS/INI.TXT') == text_block(512*1024+1)
        print('PASS /KOLIBRIOS/UTILS/QUARK full 512 KiB IPC, oversized replacement rejected')

        # Run's keyboard shortcut survives changes to both the logical
        # desktop and the visible area. Compare the raw GOP output here.
        def bounds(args, expected):
            ui.key('meta_l-r')
            time.sleep(.4)
            typed('/sys/cropflat '+args)
            time.sleep(.45)
            crop['HW']['wait_frame'](art, 'limits', lambda ppm:
                crop['has_bounds'](ppm, (2048, 1536), expected))

        bounds('YS480,XS800 XS980', (0, 0, 800, 480))
        bounds('xs960ys0', (0, 0, 960, 480))
        bounds('ys600', (0, 0, 960, 600))
        bounds('xs799 ys640', (0, 0, 960, 600))
        bounds('xs1000 ys2000', (0, 0, 960, 600))
        # Logical-only mode must leave the 960x600 output bounds intact.
        bounds('logical xs1024 ys768', (80, 0, 800, 600))
        bounds('xs1000', (0, 0, 1000, 768))
        bounds('auto', (0, 0, 2048, 1536))
        print('PASS /SYS/CROPFLAT 18.24, first matching axes, zero, invalid pair, logical and auto')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-doc-tools-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())

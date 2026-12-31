#!/usr/bin/env python3
"""Compile QR Tool 0.2b and its original quirc library on a clean guest."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from PIL import Image

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
compiler = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
qr = runpy.run_path(str(HERE/'check-qrtool.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
SOURCE = SDK+'QRTOOL/'
ORIGINAL = ('qr_tool.c', 'lib/decode.c', 'lib/identify.c', 'lib/quirc.c', 'lib/version_db.c',
            'lib/quirc.h', 'lib/quirc_internal.h')
LIBS = (SDK+'LIB/LIBIMG.A', SDK+'LIB/LIBM.A', SDK+'LIB/LIBBOX_LIB.A')
TITLE = 'QR Tool 0.2b'
CAPTION = setup['RUNTIME']['caption_line'](TITLE)


def origin(frame):
    # The C client requests the pointer position on its first redraw.
    # Locate the caption independently of when the Run helper parks the mouse.
    width = len(TITLE)*24
    pattern = CAPTION[8*width:9*width]
    pos = frame.find(pattern)
    if pos < 0 or pos % 3:
        return None
    y, x = divmod(pos//3, 1024)
    if setup['RUNTIME']['caption_at'](frame, TITLE, x, y-8):
        return x-8, y+12


def preview(frame, left, top, blank=False):
    side = qr['SIDE']
    quiet = (0,)*qr['QUIET']
    for y, mask in enumerate(quiet+qr['MODULES']+quiet):
        for x in range(side):
            ink = not blank and ((mask << qr['QUIET']) & (1 << (side-1-x)))
            px, py = left+10+(2*x+1)*128//side, top+34+(2*y+1)*128//side
            i = 3*(py*1024+px)
            # LibImg's bilinear fixed-point passes lose up to two levels.
            if any(abs(c-(0 if ink else 255)) > 2 for c in frame[i:i+3]):
                return False
    return True


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/SYS/File Managers/OPENDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64',
             '/LIB/BOXLIB.K64', '/LIB/CNV_PNG.K64', '/LIB/CNV_JPEG.K64', '/LIB/CNV_BMP.K64',
             SDK+'BUILD/QRTOOL.RSP') + LIBS
    manifest = {p: v for p, v in files.items() if p in paths or p.startswith((SDK+'INCLUDE/', SOURCE))}
    for name in ORIGINAL:
        source = Path(manifest[SOURCE+name.upper()])
        assert source.read_bytes() == (ROOT/'user/qrtool/upstream'/name).read_bytes()
        reference = ROOT.parent/'kolibrios/programs/media/qr_tool'/name
        if reference.is_file():
            assert reference.read_bytes() == source.read_bytes(), name
    for name in ('QR.PNG', 'BLANK.PNG'):
        (work/name).write_bytes(qr['image'](name=='BLANK.PNG'))
    with Image.open(work/'QR.PNG') as image:
        pair = Image.new('RGB', (image.width*2, image.height))
        pair.paste(image)
        pair.paste(image, (image.width, 0))
        pair.save(work/'PAIR.BMP')
        image.save(work/'CODE.JPG', quality=90)
    (work/'BAD.PNG').write_bytes((work/'QR.PNG').read_bytes()[:50])
    for name in ('QR.PNG', 'PAIR.BMP', 'CODE.JPG', 'BAD.PNG'):
        manifest['/'+name] = work/name
    manifest['/TEST/A.PNG'] = work/'BLANK.PNG'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, memory=256):
        ui, run, line, _ = compiler['compiler_session'](art, disk)
        run('tcc @'+SDK.lower()+'build/qrtool.rsp -MD -o /test/q.bin')
        line('TCC: /test/q.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        fs = compiler['Fat32'](disk.read_bytes(), long_names=True)
        assert fs.read('/TEST/Q.BIN').startswith(b'K64APP01')
        dependencies = fs.read('/TEST/Q.D').upper().split()
        for path in tuple(SOURCE+n.upper() for n in ORIGINAL)+LIBS:
            assert path.encode() in dependencies, (path, dependencies)
        print('PASS guest KTCC qr_tool.c and all four quirc units, LibImg, BoxLib and libm')

        def result(frame, value, row=0, paper='ffffff'):
            return setup['MATCH'](frame, left+310, top+144+16*row, value,
                                  bytes(3), bytes.fromhex(paper))

        def picker(frame):
            return any(setup['RUNTIME']['caption_at'](frame, 'Open file', x, y)
                       for x, y in ((200, 204), (328, 324), (328, 320)))

        def close():
            ui.key('esc')
            ui.wait('close QR Tool', lambda f: not origin(f))

        def chord(keys):
            setup['RUNTIME']['monitor'](art, f'sendkey {keys} 240')
            time.sleep(.34)

        run('/test/q.bin /qr.png')
        left, top = ui.wait(TITLE, origin)
        ui.wait('PNG payload and preview', lambda f: result(f, qr['RESULT']) and preview(f, left, top))
        chord('ctrl-a')
        ui.wait('selected text', lambda f: result(f, qr['RESULT'], paper='90bbff'))
        chord('ctrl-c')
        ui.key('x')
        ui.key('y')
        ui.wait('edit replaces QR payload', lambda f: result(f, 'xy'))
        chord('ctrl-a')
        chord('ctrl-v')
        ui.wait('paste restores QR payload', lambda f: result(f, qr['RESULT']))
        ui.click(left+325, top+50)
        ui.wait('Open image', picker)
        ui.key('esc')
        ui.wait('cancel preserves QR', lambda f: origin(f) and result(f, qr['RESULT']))
        chord('ctrl-o')
        ui.wait('Ctrl+O', picker)
        # The picker follows the FAT directory order, including the
        # executable and dependency file just written by the compiler.
        index = next(i for i, entry in enumerate(fs.readdir('/TEST')) if entry.name=='A.PNG')
        ui.key('home')
        for _ in range(index):
            ui.key('down')
        ui.key('ret')
        ui.wait('empty image', lambda f: result(f, qr['NO_CODE']) and preview(f, left, top, True))
        close()
        print('PASS original QR PNG, 256x256 preview, selection, copy, paste, file picker and blank image')

        for source, message in (('pair.bmp', qr['RESULT']), ('code.jpg', qr['RESULT']),
                                ('bad.png', 'IMAGE DECODE FAILED')):
            run('/test/q.bin /'+source)
            left, top = ui.wait(TITLE, origin)
            ui.wait(source, lambda f: result(f, message) and (source!='pair.bmp' or result(f, message, 1)))
            close()
        print('PASS two separate codes in one BMP, JPEG, and rejected truncated PNG')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-qrtool.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

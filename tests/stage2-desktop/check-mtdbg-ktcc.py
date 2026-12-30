#!/usr/bin/env python3
"""Inspect a guest KTCC -g executable in both installed x86-64 debuggers."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-ktcc-debug.py'))
ROOT, builder = tools['ROOT'], tools['builder']
dbg = tools['dbg']
matches, back = dbg['matches'], dbg['BACK']
value, ink, name = map(bytes.fromhex, ('ec9300', 'ffffff', '22b14c'))
MTDBG = '/SYS/DEVELOP/MTDBG'
KOLDBG = '/KOLIBRIOS/DEVELOP/KOLDBG'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in (MTDBG, KOLDBG, '/PROGRAMS/RUN.BIN',
                                       '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')}
    # A second program has a damaged .dbg and an unsorted GNU map.
    # Its call at offset 24 resolves to the target at offset 32.
    sample = struct.pack('<8sIIQ', b'K64APP01', 24, 24, 1) + bytes.fromhex('e803000000909090c3')
    invalid = struct.pack('<8sIIQIIII', b'K64APP01', 40, 40, 9, 0, 0, 0, 4095) + b'\xc3'
    for i, (path, content) in enumerate({
        '/UNIT.C': b'char text[]="SYMBOLS64";\nint blank;\nint main(void) {\n return text[0]+blank;\n}\n',
        '/JOB': b'-g\n-stack=1048576\n-o\n/test.bin\n/unit.c\n',
        '/BAD': invalid,
        '/DIR.V1/DEMO': sample,
        '/DIR.V1/DEMO.DBG': b'0x100400018 ignored\0damaged',
        '/DIR.V1/DEMO.MAP': b'.text\n0x100400020 destination\n0x100400018 origin\n'
    }.items()):
        src = work/f'source{i}'
        src.write_bytes(content)
        manifest[path] = src

    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with tools['setup']['machine'](work/'vm', bin_dir, disk, pcie=True):
        ui, run, terminal, _ = tools['ktcc']['compiler_session'](work/'vm', disk)

        def command(text):
            keys = {' ': 'spc', '/': 'slash', '.': 'dot', ':': 'shift-semicolon',
                    '?': 'shift-slash', '+': 'shift-equal', '-': 'minus'}
            for c in text:
                ui.key(keys.get(c, c))
            ui.key('ret')

        def log(frame, text):
            return any(matches(frame, 64, 332+16*i, text, ink, back) for i in range(11))

        def view(frame, address, symbol):
            return (matches(frame, 64, 118, f'{address:016X}', value, back)
                    and matches(frame, 640, 88, symbol, name, back))

        run('tcc @/job')
        terminal('TCC: /test.dbg')
        terminal('[Program exited] Status 0')
        ui.key('esc')
        volume = tools['ktcc']['Fat32'](disk.read_bytes(), long_names=True)
        labels = tools['parse'](volume.read('/TEST.DBG'))
        image = volume.read('/TEST.BIN')
        header, start, flags = struct.unpack_from('<IIQ', image, 8)
        assert (header, start, flags) == (40, 88, 9)
        assert struct.unpack_from('<I', image, 36)[0] == 1048576
        for symbol in ('main', 'unit.c:4', 'text', 'blank'):
            assert symbol in labels
        run(MTDBG.lower()+' /test.bin')
        ui.wait('MTDBG auto-loads KTCC debug file', lambda f: log(f, f'Symbols loaded: {len(labels)}'))
        command('u main')
        ui.wait('function aliases prefer main', lambda f: view(f, labels['main'], 'main'))
        command('u unit.c:4')
        ui.wait('source position', lambda f: view(f, labels['unit.c:4'], 'unit.c:4'))
        command('d text+1')
        ui.wait('initialized data and symbol offset', lambda f:
                view(f, labels['text']+1, 'text+0x1') and matches(f, 604, 118, 'YMBOLS64', ink, back))
        command('d blank')
        ui.wait('zero-filled data', lambda f: view(f, labels['blank'], 'blank')
                and matches(f, 206, 118, '00 00 00 00', value, back))
        command('d 1007ef000')
        ui.wait('out of bounds leaves prior view', lambda f: view(f, labels['blank'], 'blank')
                and log(f, 'Address outside image.'))
        command('load /bad')
        ui.wait('bad stack size', lambda f: log(f, 'Invalid K64APP01 header') and view(f, labels['blank'], 'blank'))
        command('load-symbols /dir.v1/demo.dbg')
        ui.wait('invalid sidecar', lambda f: log(f, 'Invalid map file.'))
        command('d text')
        ui.wait('old symbols remain valid', lambda f: view(f, labels['text'], 'text')
                and matches(f, 604, 118, 'SYMBOLS64', ink, back))
        command('reload')
        ui.wait('reload starts at entry', lambda f: matches(f, 64, 118, f'{0x100400000+start:016X}', value, back))
        command('u main')
        ui.wait('reload restores symbols', lambda f: view(f, labels['main'], 'main'))
        command('load /dir.v1/demo')
        ui.wait('fallback map and call operand', lambda f: view(f, 0x100400018, 'origin')
                and matches(f, 468, 118, 'call 0000000100400020 <destination>', ink, back))
        command('? main')
        ui.wait('old symbols dropped', lambda f: log(f, 'Expression syntax error or unknown symbol.'))
        ui.key('esc')
        ui.wait('MTDBG closed', lambda f: not view(f, 0x100400018, 'origin'))
        print('PASS MTDBG KTCC code, source lines, globals, reload, .map fallback and invalid inputs')
        run(KOLDBG.lower()+' /test.bin')
        ui.wait('KolDbg custom stack image', lambda f: dbg['status'](f, 'Suspended'))
        command('u main')
        ui.wait('KolDbg function', lambda f: matches(f, 592, 217, 'main', bytes.fromhex('00ff00'), back))
        command('terminate')
        ui.wait('offline image', lambda f: dbg['status'](f, 'No program loaded'))
        command('d text')
        ui.wait('KolDbg compact data after exit', lambda f:
                matches(f, 592, 217, 'text', bytes.fromhex('00ff00'), back)
                and matches(f, 600, 239, 'SYMBOLS64', ink, back))
    print('PASS KolDbg original installation path, KTCC stack header and offline globals')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-mtdbg-ktcc-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())

#!/usr/bin/env python3
"""Build TinyTextEditor 0.0.5 in K64, edit in Terminal and compare /SYS/TTE."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
matches = runpy.run_path(str(HERE/'check-console-examples.py'))['matches']
native_text = runpy.run_path(str(HERE/'check-tte.py'))['text']
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
SOURCE = SDK+'TTE/'
RECIPE = SDK+'BUILD/TTE.RSP'
SAMPLE = b'int value = 42;\r\nfirst\r\nsecond\r\n'
EDITED = b'int value = 42;\r\nsecond\r\nsecondx\r\nfirst\r\n'
LONG_ROW = b'This row spans three BUFSIZ blocks '+b'y'*2060+b' Tail'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    required = ('/PROGRAMS/RUN.BIN', '/SYS/TERMINAL', '/SYS/TTE', '/SYS/@NOTIFY',
                SDK+'TCC', SDK+'LIB/LIBCONSOLE.A', RECIPE, SOURCE+'K64.C')
    manifest = {key: files[key] for key in required}
    manifest.update({p: v for p, v in files.items() if p.startswith(SDK+'INCLUDE/')})
    for name in ('tte.c', 'notify.c', 'getline.c'):
        key = SOURCE+name.upper()
        manifest[key] = files[key]
        assert Path(files[key]).read_bytes() == (ROOT/'user/tte/upstream'/name).read_bytes()
    (work/'main.c').write_bytes(SAMPLE)
    for name in ('/MAIN.C', '/LOCAL.C'):
        manifest[name] = work/'main.c'
    manifest['/LONG.TXT'] = work/'long.txt'
    manifest['/LONG.TXT'].write_bytes(LONG_ROW)
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/MAIN.C', '/LOCAL.C', '/LONG.TXT'))[0])

    def volume():
        return setup['FAT'](disk.read_bytes(), long_names=True)

    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True, memory=256):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('/sys/terminal --exec '+SDK.lower()+'tcc @'+RECIPE.lower()+' -MD -o /te')
        line('TCC: /te')
        line('[Program exited] Status 0')
        ui.key('esc')
        fs = volume()
        image = fs.read('/TE')
        assert image.startswith(b'K64APP01') and image != fs.read('/SYS/TTE')
        deps = fs.read('/TE.D').upper()
        for key in (RECIPE, SOURCE+'K64.C', SOURCE+'TTE.C', SOURCE+'NOTIFY.C', SOURCE+'GETLINE.C',
                    SDK+'LIB/LIBCONSOLE.A'):
            assert key.encode() in deps, key
        print('PASS guest KTCC @tte.rsp, original three C sources and -lconsole,', len(image), 'bytes')

        def keys(*labels):
            for label in labels:
                ui.key(label)

        def terminal(col, row, text, fg='e9edf2'):
            return lambda frame: any(matches(frame, x+8*col, y+16*row, text,
                                             bytes.fromhex(fg), bytes.fromhex('10171f'))
                                     for x, y in ((204,234), (332,354), (332,350)))

        # Run both builds without /PROGRAMS/TTE.BIN. Apply the same keys to
        # separate files and compare the resulting bytes after shutdown.
        for native in (False, True):
            def expect(col, row, message, color=None):
                if native:
                    test = lambda frame: native_text(frame, col, row, message, color or 'cccccc')
                else:
                    test = terminal(col, row, message, color or 'e9edf2')
                ui.wait(message, test)

            last = 24 if native else 16
            run('/sys/tte /local.c' if native else '/te /main.c')
            expect(12, 0, '42', 'ff55ff' if native else 'aa00aa')
            keys('end')
            expect(0, 0, 'int', '55ff55' if native else '00aa00')
            keys('ctrl-f', 's', 'e', 'c')
            expect(0, last, 'Search: sec')
            expect(1, 0, 'ec', '5599ff' if native else '0000aa')
            keys('ret', 'ctrl-e', 'end')
            expect(0, 0, 'second')
            expect(0, 1, 'first')
            keys('ctrl-c', 'end', 'ret', 'ctrl-v')
            expect(0, 1, 'second')
            keys('end', 'x', 'ctrl-s')
            expect(0, last, f'{len(EDITED)} bytes written to disk')
            keys('ctrl-x', 'ctrl-q')
            expect(0, last, 'Warning! File has unsaved changes.')
            keys('ctrl-q', 'ctrl-q')
            print('PASS', '/SYS/TTE' if native else 'guest TTE', 'C syntax, search, flip, copy/paste, save and quit guard')

        # Direct desktop launch opens Terminal automatically, including
        # for an empty buffer. Long rows exercise getline's realloc path.
        run('/te /long.txt')
        ui.wait('long input', terminal(5, 0, 'row spans'))
        keys('end', 'x', 'ctrl-s')
        ui.wait('long save', terminal(0, 16, f'{len(LONG_ROW)+2} bytes written to disk'))
        keys('ctrl-q')

        run('/te')
        ui.wait('welcome', terminal(27, 5, 'TinyTextEditor 0.0.5'))
        keys('a', 'tab', 'b', 'ctrl-s')
        ui.wait('save as', terminal(0, 16, 'Save as:'))
        keys('esc')
        ui.wait('cancel', terminal(0, 16, 'Save aborted'))
        keys('ctrl-s', 'slash', 'n', 'dot', 't', 'x', 't', 'ret')
        ui.wait('new file', terminal(0, 16, '4 bytes written to disk'))
        keys('ctrl-z')
        run('/sys/terminal --exec /te /missing.c')
        line('Failed to open the file')
        line('[Program exited] Status 1')
        ui.key('esc')

        # notify.c uses the original /sys/@notify path with quoted multiline text.
        run('/sys/terminal --exec /te --version')
        font = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()

        def notice(frame, y, value, color):
            return all(frame[i:i+3] == bytes([color if font[ord(c)*9+row] & (1 << col) else 34])*3
                       for index, c in enumerate(value) for row in range(9) for col in range(5)
                       for i in [((y+row)*1024+850+6*index+col)*3])

        ui.wait('version from @notify', lambda f: notice(f, 27, 'Version:', 255) and notice(f, 39, '0.0.5', 208))
        line('[Program exited] Status 0')

    fs = volume()
    assert fs.read('/MAIN.C') == fs.read('/LOCAL.C') == EDITED
    assert fs.read('/LONG.TXT') == LONG_ROW+b'x\n'
    assert fs.read('/N.TXT') == b'a\tb\n'
    assert 'MISSING.C' not in {entry.name.upper() for entry in fs.root()}
    print('PASS identical CRLF edits, long row, new tabbed LF file, cancelled save, missing input and @notify version')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-tte-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

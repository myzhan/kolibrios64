#!/usr/bin/env python3
"""Build, correct, run and debug C from the original /SYS/TINYPAD path."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE / 'check-ktcc-debug.py'))
ROOT, builder, dbg = tools['ROOT'], tools['builder'], tools['dbg']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # No Tinypad alias or FASM fallback in this fixture.
    manifest = {p: files[p] for p in ('/SYS/TINYPAD', '/PROGRAMS/RUN.BIN',
                                       '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                                       '/PROGRAMS/KOLDBG.BIN')}
    body = (b'int puts(const char *);\nint main(void) { puts("TINYPAD BUILD"); return 0; }\n'
            + b'// filler\n' * 16)
    header_user = b'// first\n#include "/bad.h"\nint main(void) { return 0; }\n'
    for path, data in {
        '/DEMO.C': (body + b'//#error broken\n').replace(b'\n', b'\r\n'),
        '/OTHER.C': header_user,
        # A warning can itself contain the word error. Overrun the console
        # buffer repeatedly before the actual error and its include chain.
        '/BAD.H': b'#warning note: error: ignored\n' * 120 + b'#line 2\n#error headerfailure\n'
    }.items():
        src = work / path[1:]
        src.write_bytes(data)
        manifest[path] = src
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](
        manifest=manifest, include_roms=False, writable_paths=('/DEMO.C', '/OTHER.C'))[0])

    def read(path):
        return tools['ktcc']['Fat32'](disk.read_bytes(), long_names=True).read(path)

    with tools['setup']['machine'](work / 'vm', bin_dir, disk, pcie=True, memory=256):
        ui, run, terminal, _ = tools['ktcc']['compiler_session'](work / 'vm', disk)
        fg, bg = map(bytes.fromhex, ('ade8f4', '182532'))

        def keys(*names):
            for key in names:
                ui.key(key)

        def see(text, offset=0):
            ui.wait(text, lambda f: any(
                dbg['matches'](f, x, y + offset, text, fg, bg)
                for x, y in ((204, 234), (332, 354), (332, 350))))

        def hint(text):
            see(text, 265)

        run('/sys/tinypad /demo.c')
        see('/demo.c')
        keys('ctrl-f9')
        hint('KTCC build successful.')
        old = read('/DEMO.BIN')
        assert old.startswith(b'K64APP01')
        keys('ctrl-end', 'up', 'home', 'delete', 'delete', 'ctrl-home', 'f9')
        hint('/demo.c:19: error:')
        assert read('/DEMO.C') == body + b'#error broken\n'
        assert read('/DEMO.BIN') == old
        # Ctrl+Y must now delete the off-screen error line, not line one.
        keys('ctrl-y', 'f9')
        terminal('TINYPAD BUILD')
        terminal('[Program exited] Status 0')
        assert read('/DEMO.C') == body
        keys('esc')
        hint('KTCC build successful. Terminal started.')
        print('PASS /SYS/TINYPAD Ctrl+F9, F9 failed rebuild, caret jump, correction and console run')

        keys('ctrl-o', 'slash', *'other', 'dot', 'c', 'ret', 'ctrl-home', 'ctrl-f9')
        hint('/bad.h:2: error:')
        keys('ctrl-y', 'ctrl-s')
        hint('Saved')
        assert read('/OTHER.C') == header_user.split(b'\n', 1)[1]
        print('PASS KTCC header diagnostic after warning leaves source caret unchanged')

        keys('ctrl-o', 'slash', *'demo', 'dot', 'c', 'ret',
             'ctrl-a', 'ctrl-c', 'ctrl-n', 'ctrl-v', 'shift-f9', 'ctrl-n', *'scratch', 'ctrl-f9')
        hint('New file path   ENTER Confirm   ESC Cancel')
        keys('slash', *'with', 'spc', *'space', 'dot', 'shift-c', 'ret')
        hint('KTCC build successful.')
        assert read('/WITH SPACE.C') == body
        assert read('/WITH SPACE.BIN').startswith(b'K64APP01')
        keys('f10')
        ui.wait('KolDbg', lambda f: dbg['status'](f, 'Suspended'))
        image = read('/WITH SPACE.BIN')
        symbols = read('/WITH SPACE.DBG')
        labels = tools['parse'](symbols)
        keys('shift-slash', 'spc', *'main', 'ret')
        ui.wait('KTCC main', lambda f: dbg['log'](f, f"= {labels['main']:016X}h"))
        keys(*'terminate', 'ret')
        ui.wait('debuggee closed', lambda f: dbg['status'](f, 'No program loaded'))
        keys(*'quit', 'ret')
        hint('KTCC build successful. KolDbg started.')

        # Return to the scratch tab before F10. A failed build must not
        # start the stale image or move the scratch tab's caret. The source
        # receives its own pending jump when it is made active again.
        keys('ctrl-shift-tab', 'ctrl-end', 'shift-3', *'error', 'ret', 'ctrl-home',
             'ctrl-tab', 'f10')
        hint('/with space.C:19: error:')
        assert read('/WITH SPACE.BIN') == image
        assert read('/WITH SPACE.DBG') == symbols
        keys('ctrl-shift-tab', 'ctrl-y', 'ctrl-tab', 'f9')
        terminal('TINYPAD BUILD')
        terminal('[Program exited] Status 0')
        assert read('/WITH SPACE.C') == body
        print('PASS TinyPad default tab, spaced .C Save As, F10 KTCC symbols in KolDbg and F9')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-tinypad-ktcc-', dir='/tmp') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())

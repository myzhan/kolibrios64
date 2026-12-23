#!/usr/bin/env python3
"""Exercise both SDK greetings on desktop and through the TERM channel."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
term = runpy.run_path(str(HERE/'check-whois.py'))['terminal_text']
setup = tools['setup']
ROOT = setup['ROOT']
TITLE = 'C++ Console.obj example'
PROMPT = 'Press any key...'
GREETING = 'Hello, KolibriOS!'
WORLD = 'Hello, world!'


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    disk = work/'test.img'
    programs = {f'/PROGRAMS/{p}.BIN' for p in ('RUN', 'TERM', 'SHELL', 'SDKHELLO', 'CPPHELLO')}
    manifest = {p: files[p] for p in programs}
    disk.write_bytes(builder['build_image'](40, manifest, include_roms=False)[0])

    def caption(frame, value):
        return setup['RUNTIME']['caption_at'](frame, value, 208, 54)

    def line(frame, value, row=0):
        return setup['MATCH'](frame, 200, 74+16*row, value, b'\xc0'*3, bytes(3))

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        tools['launch'](ui, 'sdkhello')
        ui.wait('C printf', lambda f: line(f, WORLD))
        ui.key('esc')
        ui.wait('C console closed', lambda f: not line(f, WORLD))
        tools['launch'](ui, 'cpphello')
        ui.wait('C++ initial title and prompt', lambda f:
                caption(f, TITLE) and line(f, PROMPT) and not line(f, GREETING, 1))
        ui.key('x')
        ui.wait('C++ key, greeting and final title', lambda f:
                caption(f, 'Hello') and line(f, PROMPT) and line(f, GREETING, 1))
        ui.key('ret')
        ui.wait('C++ console closed', lambda f: not line(f, PROMPT))

        tools['launch'](ui, 'term')
        ui.wait('shell ready', term('0:/> '))
        for command, output in (('sdkhello', WORLD), ('cpphello', PROMPT)):
            # The shell's -c switch transfers the foreground console to
            # the child, instead of creating its own desktop window.
            for ch in 'run -c /programs/'+command+'.bin':
                ui.key({' ': 'spc', '-': 'minus', '/': 'slash', '.': 'dot'}.get(ch, ch))
            ui.key('ret')
            ui.wait(command+' attached output', term(output))
        ui.key('k')
        ui.wait('attached C++ key', term(GREETING))
    print('PASS SDK C printf, C++ console titles, key, cout and attached TERM')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sdkhello-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

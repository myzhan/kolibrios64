#!/usr/bin/env python3
"""Build unmodified C-- examples inside the guest and run their output."""
from pathlib import Path
import runpy
import sys

here = Path(__file__).resolve().parent
compiler = runpy.run_path(str(here/'check-ktcc.py'))


def check(art):
    ui, run, line, binary = compiler['compiler_session'](art)
    runtime = compiler['session']['runtime']

    def build(name, option='-o '):
        run(f'cmm {option}/test.bin /kolibrios/develop/c--/{name}.c')
        line('C--: /test.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        data = binary()
        assert data.startswith(b'K64APP01')
        run('/test.bin')
        return data

    def console(frame):
        text = 'Console test'
        pixels = runtime['glyph_line'](text, bytes.fromhex('ffffff'), bytes.fromhex('000080'))
        w = len(text)*24
        start = (74*1024+200)*3
        return all(frame[start+3072*i:start+3072*i+w] == pixels[w*i:w*(i+1)] for i in range(16))

    first = build('examples/console', '/OPATH=')
    ui.wait('C-- console and color attributes', console)
    ui.key('esc')
    ui.wait('close C-- console', lambda f: not console(f))
    second = build('template/t')
    assert first != second
    def template(frame):
        return runtime['caption_at'](frame,'Template app',108,104)
    ui.wait('C-- template', template)
    ui.click(250, 200)
    ui.key('esc')
    ui.wait('keyboard event closes template', lambda f: not template(f))
    build('examples/timers')
    def timer(frame):
        start = (124*1024+120)*3
        for value in ('1','2','3','4','5','6','7','8','9','10'):
            pixels = runtime['glyph_line'](value, bytes(3), bytes.fromhex('ded7ce'))
            width = 24*len(value)
            if all(frame[start+3072*i:start+3072*i+width] == pixels[width*i:width*(i+1)]
                   for i in range(16)):
                return True
        return False
    ui.wait('C-- interval callback', timer)
    print('PASS guest C-- compiler, /OPATH, console, template events and interval callback')


if __name__ == '__main__':
    check(Path(sys.argv[1]))

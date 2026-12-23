#!/usr/bin/env python3
"""Build unmodified C-- examples inside the guest and run their output."""
from pathlib import Path
import runpy
import sys

from cmm_array_pixels import check_array_pixels

here = Path(__file__).resolve().parent
compiler = runpy.run_path(str(here/'check-ktcc.py'))


def check(art, containers=False):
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

    if containers:
        return check_containers(art, ui, runtime, build)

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


def check_containers(art, ui, runtime, build):
    def message(y, text):
        pixels = runtime['glyph_line'](text, bytes.fromhex('c0c0c0'), bytes(3))
        width = 24*len(text)
        start = (y*1024+200)*3
        return lambda f: all(f[start+3072*i:start+3072*i+width] == pixels[width*i:width*(i+1)]
                             for i in range(16))

    build('examples/math')
    title = message(74, 'Math interpreter v1.0')
    ui.wait('math interpreter', title)
    for k in ('9','minus','4','backspace','2','ret'):
        ui.key(k)
    ui.wait('edited input and calculation', message(122, 'Result: 7'))
    for k in ('8','slash','0','ret'):
        ui.key(k)
    ui.wait('divide by zero', message(170, 'Invalid expression'))
    ui.key('ret')
    ui.wait('quit interpreter', lambda f: not title(f))

    build('examples/collections')
    model = runpy.run_path(str(here.parent/'stage2-fs/fat32_model.py'))
    def board(_):
        try:
            log = model['Fat32']((art/'disk.img').read_bytes()).read('/BOARDLOG.TXT')
        except model['Fat32Error']:
            return None
        return log if b'Kolibri\n' in log else None

    log = ui.wait('collection output', board, interval=.35)
    expected = []
    for values in ('0 1 2 3','0 1 4','0 9 4','0 9 4 0 0 0 6','4 9 0 0 0 0 6'):
        expected.extend(['-> '+values,*values.split()])
    expected.extend(['Hello','World','Hello','0','Hello','Kolibri'])
    assert ('\n'.join(expected)+'\n').encode() in log, log[-320:]
    ui.key('esc')

    build('examples/array')
    check_array_pixels(ui)
    print('PASS guest C-- math interpreter, integer and string collections, 10000 array and dictionary keys')


if __name__ == '__main__':
    check(Path(sys.argv[1]), '--containers' in sys.argv[2:])

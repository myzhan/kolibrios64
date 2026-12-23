#!/usr/bin/env python3
"""Build unmodified C-- examples inside the guest and run their output."""
from pathlib import Path
import runpy
import sys

from cmm_pixels import FONT, pixel, check_menu, check_array_pixels, check_window, check_rgb_info

here = Path(__file__).resolve().parent
compiler = runpy.run_path(str(here/'check-ktcc.py'))


def check(art, containers=False, graphics=False, helpers=False, pipet=False):
    ui, run, line, binary = compiler['compiler_session'](art)
    runtime = compiler['session']['runtime']

    def build(name, option='-o '):
        source = name if name.startswith('/') else f'/kolibrios/develop/c--/{name}.c'
        run(f'cmm {option}/test.bin {source}')
        line('C--: /test.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        data = binary()
        assert data.startswith(b'K64APP01')
        run('/test.bin')
        return data

    if helpers or pipet:
        def text(x,y,value,ink='000000',bg='ded7ce'):
            expected=runtime['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
            w=len(value)*24
            start=3*(1024*y+x)
            return lambda frame: all(frame[start+i*3072:start+i*3072+w]==expected[i*w:i*w+w]
                                     for i in range(16))

        model=runpy.run_path(str(here.parent/"stage2-fs/fat32_model.py"))
        def saved(path):
            try:
                return model['Fat32']((art/'disk.img').read_bytes()).read(path)==b'OK'
            except model['Fat32Error']:
                return False
        if pipet:
            run('kruler')
            yellow=bytes.fromhex('fef977')
            white=bytes.fromhex('ffffff')
            ui.wait('ruler',lambda f:pixel(f,16,80)==yellow and pixel(f,15,80)==bytes(3))
            build('misc/pipet')
            ui.move(16,80)
            hex_label=text(134,172,'FEF977',bg='ffffff')
            rgb_label=text(114,204,'254,249,119',bg='ffffff')
            ui.wait('Pipet sample',lambda f:pixel(f,150,145)==yellow and
                    pixel(f,246,179)==bytes(3) and hex_label(f) and rgb_label(f))
            ui.click(16,80)
            ui.move(402,180)
            ui.wait('frozen sample',lambda f:pixel(f,109,137)==white and pixel(f,150,145)==yellow)
            ui.click(132,212)
            ui.click(246,179)
            ui.move(402,180)
            black=text(134,172,'000000',bg='ffffff')
            ui.wait('black cell',lambda f:pixel(f,150,145)==bytes(3) and black(f))
            ui.key('c')
            ui.key('esc')
            ui.wait('Pipet closed',lambda f:not black(f))
            build('/clip.c')
            ui.wait('clipboard slots',lambda f:saved('/CLIP.OK'), interval=.35)
            run('clipview')
            viewer=runpy.run_path(str(here/'check-clipview.py'))
            # The ruler can occupy the first window slot. Locate ClipView
            # by its heading and check the third slot relative to it.
            def block(frame):
                for x,y in ((216,238),(344,358),(344,354)):
                    if viewer['text'](frame,x,y,'Clipboard Viewer',viewer['TITLE']):
                        return (viewer['text'](frame,x+128,y+80,'Block') and
                                viewer['text'](frame,x+208,y+80,'00..00') and
                                viewer['text'](frame,x+488,y+80,'TEXT',viewer['TITLE']) and
                                viewer['text'](frame,x+544,y+80,'HEX',viewer['TITLE']))
                return False
            ui.wait('ClipView rectangular text',block)
            print('PASS guest-built Pipet, RGB conversion, clipboard slots and ClipView text block')
            return
        build('examples/menu')
        check_menu(ui,text)
        run('/init.bin')
        ui.wait('temporary volume ready',lambda f:saved('/READY.OK'), interval=.35)
        build('examples/pigex')
        ui.wait('launcher extracted and ran native marker',lambda f:saved('/PIGEX.OK'), interval=.35)
        print('PASS C-- menu selection, child reaping, archive extraction and native program launch')
        return
    if graphics:
        return check_graphics(ui, build, run)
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


def check_graphics(ui, build, run):
    build('examples/window')
    check_window(ui)
    check_rgb_info(ui, lambda name: build('examples/'+name))
    # Notify captures the existing wallpaper and darkens the BGR triples
    # six times. Its caption is masked out and should not obscure the desk.
    sample = (804, 29)
    original = ui.wait('wallpaper under notice', lambda f: pixel(f, *sample))
    dark = original
    for _ in range(6):
        dark = bytes(c*9//10 for c in dark)
    assert dark != original
    build('misc/notify')
    message = b'This program shows notices. Open it with params.'
    left = 1024-(len(message)*6+15)
    def notice(f):
        if pixel(f, *sample)!=dark or pixel(f, 1023, 51)!=bytes.fromhex('333333'):
            return False
        return all((pixel(f, left+8+6*i+x, 34+y)==b'\xff'*3) ==
                   bool(FONT[c*9+y] & (1<<x))
                   for i,c in enumerate(message) for y in range(9) for x in range(6))
    ui.wait('captured background, six shadow steps and 6x9 notification text', notice)
    ui.click(804, 37)
    ui.move(930,710)
    ui.wait('desktop restored on dismissal',lambda f:pixel(f,*sample)==original)
    run('/programs/notify.bin')
    ui.wait('prebuilt Notify matches the guest build', notice)
    ui.key('esc')
    ui.wait('desktop restored after keypress',lambda f:pixel(f,*sample)==original)
    print('PASS guest C-- window drawing, BGR ramps, wallpaper, ABI version and Notify screen capture')


def prepare(disk):
    from fixture_manifest import fixture_manifest
    import zipfile
    root=here.parents[1]
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    compile_app=runpy.run_path(str(here/'check-cmm64.py'))['compile_app']
    for name,code in [('init','if (cmm_call(13,73,2,0,33)) return; CreateFile(2,"OK","/READY.OK");'),
                      ('marker','CreateFile(2,"OK","/PIGEX.OK");')]:
        source=disk.with_name(name+'.c')
        source.write_text('#include "../lib/fs.h"\nvoid main() {'+code+'}\n')
        compile_app(source,source.with_suffix('.bin'))
    with zipfile.ZipFile(disk.with_name('pig.zip'),'w',zipfile.ZIP_DEFLATED) as z:
        z.write(disk.with_name('marker.bin'),'pig')
    files['/INIT.BIN']=disk.with_name('init.bin')
    files['/KOLIBRIOS/GAMES/PIG/PIG.ZIP']=disk.with_name('pig.zip')
    disk.write_bytes(builder['build_image'](manifest=files)[0])


if __name__ == '__main__':
    if '--prepare' in sys.argv[2:]:
        prepare(Path(sys.argv[1]))
    else:
        check(Path(sys.argv[1]), '--containers' in sys.argv[2:],
              '--graphics' in sys.argv[2:], '--helpers' in sys.argv[2:], '--pipet' in sys.argv[2:])

#!/usr/bin/env python3
"""Compile original C-- sources and exercise native callbacks and byte addresses."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def compile_app(source, target, *args):
    subprocess.run([sys.executable, '-B', ROOT/'tools/cmm64.py', source, '-o', target, *args],
                   check=True)
    assert target.read_bytes().startswith(b'K64APP01')


def check_translation(work):
    sys.path.insert(0, str(ROOT/'tools'))
    from cmm64 import translate
    assert translate('IF (a) && (b) RETURN 10b;') == 'if ((a) && (b)) return 0b10;'
    literal = 'char s[]="IF (a) #x @copy() 10b";'
    assert translate(literal) == literal
    for bad in ('#include "../lib/missing.h"', '$int 0x40'):
        try:
            translate(bad)
        except ValueError:
            continue
        raise AssertionError('unsupported source was accepted: '+bad)
    # Exercise translation of a real browser module independently of the
    # checked-in assembly. The host CSS adapter takes bounded input spans.
    browser = ROOT/'user/webview'
    colors = translate((browser/'colors.cmm').read_text(), pointers=('_s',))
    (work/'colors-translated.h').write_text(colors)
    probe = work/'probe.c'
    probe.write_text("""
#include <assert.h>
#include "css-background.c"
#define COLOR(s) wv_css_color((const Byte *)(s),sizeof(s)-1,0)
int main(void) {
    assert(COLOR("DarkOrange")==0xff8c00);
    assert(COLOR("#aBc")==0xaabbcc);
    assert(COLOR("E0F0AA")==0xe0f0aa);
    assert(COLOR("#fff0")==CLEAR);
    assert(COLOR("#123456FF")==0x123456);
    assert(COLOR("#red")==INVALID);
    assert(COLOR("badcolor")==INVALID);
    assert(COLOR("red\\0ignored")==INVALID);
    return 0;
}
""")
    subprocess.run([os.environ.get('CLANG','clang'), '-I',browser,'-I',work,
                    probe,'-o',work/'probe'],check=True)
    subprocess.run([work/'probe'],check=True)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    check_translation(work)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {'/PROGRAMS/RUN.BIN': files['/PROGRAMS/RUN.BIN']}
    disk, serial = work/'desktop.img', work/'serial.log'
    sample = work/'encode.c'
    sample.write_bytes((HERE/'cmm/base64.h').read_bytes()+b'''
void main()
{
    char dataIn[]="Kevin van Zonneveld";
    char result[32];
    loop() switch(WaitEvent()) {
        case evReDraw:
            base64_encode(#dataIn,#result,19);
            DefineAndDrawWindow(20,30,360,160,WINDOW_NORMAL,0xDED7CE,"Base64",0);
            WriteText(10,10,0x90,0,result);
            break;
        case evButton: ExitProcess();
        case evKey: GetKeys(); break;
    }
}
''')
    for name, src, flags in [('timers', ROOT/'user/cmm_timers/timers.c', ()),
                             ('blank', HERE/'cmm/template.c', ()),
                             ('encode', sample, ('--address','data','--address','buffer','--address','end'))]:
        output = work/(name+'.bin')
        compile_app(src, output, *flags)
        manifest['/PROGRAMS/'+name.upper()+'.BIN'] = output
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}', memory=256):
        ui = Desktop(work)
        ui.wait('desktop', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def launch(name):
            ui.click(32,754)
            ui.click(100,699)
            for ch in name:
                ui.key(ch)
            ui.key('ret')

        def text(x,y,value):
            expected = HW['runtime']['glyph_line'](value,bytes(3),bytes.fromhex('ded7ce'))
            w = len(value)*24
            start = 3*(1024*y+x)
            return lambda frame: all(frame[start+i*3072:start+i*3072+w] == expected[i*w:(i+1)*w]
                                     for i in range(16))

        launch('blank')
        def solid(frame):
            off = 3*(1024*150+110)
            return frame[off:off+840] == frame[off:off+3]*280
        ui.wait('template window', solid)
        ui.click(250,200)
        ui.key('esc')
        ui.wait('template Esc', lambda frame: not solid(frame))
        launch('encode')
        ui.wait('Base64 result',text(30,64,'S2V2aW4gdmFuIFpvbm5ldmVsZA=='))
        launch('timers')
        ui.wait('initial redraw',text(120,124,'Start!'))
        ui.wait('timer callback',text(120,124,'1'))
        finished=text(120,124,'10')
        ui.wait('tenth callback',finished,timeout=60)
        time.sleep(2)
        ui.wait('cancelled interval',finished,timeout=3)
    print('PASS C-- template, Base64 and interval callback on K64')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cmm-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())

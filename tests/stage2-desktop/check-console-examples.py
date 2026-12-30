#!/usr/bin/env python3
"""Verify native console_coff examples using the real Terminal and FAT32."""
import argparse
from functools import lru_cache
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
UI = runpy.run_path(str(HERE / 'demo-session.py'))
launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
ROOT = HW['REPO']
glyphs = lru_cache(None)(UI['runtime']['glyph_line'])
FG, BG = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')
VGA = [bytes.fromhex(v) for v in ('000000 000080 008000 008080 800000 800080 808000 c0c0c0 '
                                  '808080 0000ff 00ff00 00ffff ff0000 ff00ff ffff00 ffffff').split()]


def matches(frame, x, y, value, fg=FG, bg=BG):
    expected = glyphs(value, fg, bg)
    w = len(value)*24
    offset = (y*1024+x)*3
    return all(frame[offset+i*3072:offset+i*3072+w] == expected[i*w:(i+1)*w] for i in range(16))


def locate(frame, value, row=0):
    for x, y in ((204,234),(332,354)):
        if matches(frame,x,y+16*row,value):
            return x, y


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    mapping = {}
    for app in ('CONGET','TESTCON2'):
        program = '/PROGRAMS/'+app+'.BIN'
        original = '/KOLIBRIOS/DEVELOP/EXAMPLES/'+app
        assert Path(files[program]).read_bytes() == Path(files[original]).read_bytes()
        mapping[original] = files[original]
        mapping[program] = files[program]
    assert Path(files['/SYS/TERMINAL']).read_bytes() == Path(files['/PROGRAMS/TERM.BIN']).read_bytes()
    for key in ('/PROGRAMS/TERM.BIN','/PROGRAMS/RUN.BIN','/SYS/TERMINAL','/PROGRAMS/SHELL.BIN'):
        mapping[key] = files[key]
    colors = work/'indexed.txt'
    colors.write_bytes(b'\x1b[38;5;67;48;5;246mCube\x1b[0m Reset\n'
                       b'\x1b[38;2;256;0;0mInvalid\x1b[0m\n')
    mapping['/INDEXED.TXT'] = colors
    disk, serial = work/'disk.img', work/'serial.log'
    disk.write_bytes(builder['build_image'](manifest=mapping)[0])
    with HW['machine'](work,bin_dir,disk,serial='file:'+str(serial),cpus=2):
        ui = UI['Desktop'](work)
        ui.wait('boot',lambda _:serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        launch(ui,'/kolibrios/develop/examples/conget')
        prompt = 'Enter string (empty for exit): '
        x,y = ui.wait('CONGET prompt',lambda f:locate(f,prompt))
        for key in ('x','esc','a','c','left','b','home','delete','right','end','d','backspace','ret'):
            ui.key(key)
        ui.wait('edited line',lambda f:matches(f,x,y,prompt+'bc') and
                matches(f,x,y+16,'You entered: bc') and matches(f,x,y+32,prompt))
        for key in ('alt-2','z','alt-1','backspace','q','ret'):
            ui.key(key)
        ui.wait('erase UTF-8 scalar',lambda f:matches(f,x,y+48,'You entered: q'))
        ui.key('ret')
        ui.wait('empty line closes CONGET',lambda f:not matches(f,x,y,prompt))
        launch(ui,'/kolibrios/develop/examples/testcon2')
        x,y = ui.wait('TESTCON2 finished',lambda f:locate(f,'[Program exited] Status 0',16))
        ui.wait('SGR inverse',lambda f:matches(f,x,y+14*16,'And this is an example of ',BG,FG))
        # 256 samples, one escape example, a blank line and the exit status.
        first = 242
        while True:
            def page(frame):
                for row in range(min(17,256-first)):
                    attr = first+row
                    label = f'Color 0x{attr:02X}: '
                    if not matches(frame,x,y+16*row,label):
                        return False
                    if not matches(frame,x+8*len(label),y+16*row,'This is sample text.',
                                   VGA[attr&15],VGA[attr>>4]):
                        return False
                return True
            ui.wait(f'VGA attributes from {first:02X}',page)
            if not first:
                break
            ui.key('pgup')
            first = max(0,first-16)
        ui.key('esc')
        ui.wait('close TESTCON2',lambda f:not matches(f,x,y,'Color 0x00: '))
        launch(ui,'/sys/terminal')
        def serial_setup(frame):
            return any(matches(frame,sx,sy,'Serial Terminal',bytes.fromhex('ade8f4'),
                               bytes.fromhex('182532')) for sx,sy in ((216,246),(344,338)))
        ui.wait('original TERMINAL path starts serial setup',serial_setup)
        ui.key('esc')
        ui.wait('serial setup closed',lambda f:not serial_setup(f))
        ui.click(854,160)
        ui.click(854,160)
        x,y = ui.wait('desktop Terminal opens Shell',lambda f:locate(f,'0:/> ',2))
        for ch in 'cat /indexed.txt':
            ui.key({' ':'spc','/':'slash','.':'dot'}.get(ch,ch))
        ui.key('ret')
        ui.wait('indexed, grayscale, reset and invalid RGB',lambda f:
                matches(f,x,y+48,'Cube',bytes.fromhex('5f87af'),bytes.fromhex('949494'))
                and matches(f,x+32,y+48,' Reset') and matches(f,x,y+64,'Invalid'))
    print('PASS CONGET line editing and empty exit, TESTCON2 all 256 VGA attributes and scrollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with TemporaryDirectory(prefix='k64-console-examples-') as folder:
        check(Path(folder),parser.parse_args().bin_dir.resolve())

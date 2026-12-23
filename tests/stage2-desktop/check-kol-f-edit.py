#!/usr/bin/env python3
"""Exercise Kol F Edit with legacy CED data on a disposable FAT32 volume."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = tools['ROOT']
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
RECORD = 214
# Original projects from programs/develop/kol_f_edit. Their title fields
# reference variable names, not the text rendered by the window.
PROJECTS = (
    ('min_prog',81,'hed','Prog 10.03.11'),
    ('buf2d',117,'caption','Use lib buf2d 29.12.10'),
    ('box_l',156,'caption','Use BoxLib 13.12.10'),
)


def example():
    # As in min_prog.ced, the Window follows nonvisual records. Retain
    # unused bytes, nesting, the type reference and modifier flags verbatim.
    code = b'Code' + b'; preserved'.ljust(200, b'\0') + bytes.fromhex('01010200000008000000')
    window = bytearray(RECORD)
    window[:4] = b'\0\0\0w'
    for offset, value in ((0,b'legacy'),(98,b'3'),(100,b'20'),(110,b'20'),
                          (120,b'285'),(130,b'215'),(150,b'[sc.work]')):
        window[4+offset:4+offset+len(value)] = value
    window[210] = 3
    return code + window + bytes(4)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    for name, data in [('OLD.CED', example()), ('BAD.CED', example()[:-1])]:
        (work/name).write_bytes(data)
        manifest['/'+name] = str(work/name)
    for name, count, _, _ in PROJECTS:
        src = ROOT/'user/kol_f_edit'/(name+'.ced')
        assert src.stat().st_size == RECORD*count+4
        manifest['/'+name.upper()+'.CED'] = str(src)
    manifest['/DEMO.SYN'] = manifest['/KOLIBRIOS/UTILS/TEDIT/INFO/INI.SYN']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/OLD.CED',))[0])

    def contents(path):
        return fat['Fat32'](disk.read_bytes(), long_names=True).read(path)

    with setup['machine'](work/'vm', bin_dir, disk) as ui:
        def write(value):
            for ch in value:
                ui.key({'/':'slash','.':'dot','_':'shift-minus'}.get(ch,ch))

        def label(value, x=110, y=588, ink='245e91', bg='e9edf1'):
            ui.move(930,660)
            tools['label'](ui,value,x,y,ink,bg)

        def open_project(name):
            ui.key('f3')
            write(name)
            ui.key('ret')

        ui.click(32,754)
        ui.click(100,699)
        write('kol_f_edit')
        ui.key('ret')
        label('New project')
        # Place a button, drag it, then resize with the bottom-right grip.
        ui.click(130,202)
        ui.click(268,246)
        label('Button',798,172,'202020')
        ui.drag((280,258),(300,274))
        label('60',776,231,'202020','ffffff')
        ui.drag((372,288),(388,296))
        label('100',776,289,'202020','ffffff')
        ui.click(810,324)
        write('36')
        ui.key('ret')
        ui.key('ctrl-z')
        label('34',776,318,'202020','ffffff')
        ui.key('ctrl-y')
        label('36',776,318,'202020','ffffff')
        ui.click(130,304)
        ui.click(268,342)
        ui.key('ret')
        write('hello')
        ui.key('ret')
        label('hello',268,342,'202020','f4f5f6')
        ui.key('ctrl-c')
        ui.key('ctrl-v')
        ui.key('delete')
        ui.key('f2')
        label('Project saved')
        data = contents('/FORM.CED')
        assert len(data) == RECORD*3+4 and data[-4:] == bytes(4)
        button = data[RECORD:2*RECORD]
        assert button[:4] == b'\0\0\0b'
        assert [button[o:o+20].split(b'\0')[0] for o in (24,44,64,84)] == [
            b'60',b'60',b'100',b'36']
        assert data[2*RECORD:].startswith(b'Texthello\0')
        ui.key('ctrl-n')
        label('New project')
        ui.key('f3')
        ui.key('ret')
        label('Project opened')
        label('hello',268,342,'202020','f4f5f6')
        ui.key('f5')
        label('C-- source ready')
        label('// Kol F Edit - native C-- form',164,151,'202020','ffffff')
        ui.key('f6')
        label('Source exported')
        source = contents('/FORM.C')
        assert b'DefineButton(60,60,100,36,3,' in source
        assert b'void button_3_on_click()' in source
        assert b'WriteText(40,140,0x90,2105376,"hello");' in source
        assert contents('/FORM.CED') == data
        ui.key('f6')
        label('Press F6 again to replace the existing source file.')
        ui.key('esc')
        label('Form designer')
        open_project('/bad.ced')
        label('Cannot open CED project')
        label('hello',268,342,'202020','f4f5f6')
        open_project('/old.ced')
        label('Project opened')
        label('legacy',234,182,'ffffff','50769a')
        ui.click(130,330)
        ui.click(268,246)
        ui.key('f2')
        label('Project saved')
        saved = contents('/OLD.CED')
        assert saved[:2*RECORD] == example()[:-4]
        assert saved[2*RECORD:2*RECORD+4] == b'Rect' and saved[-4:] == bytes(4)
        # Save each original to a new writable file, then compare every
        # byte, including unused tails of properties and nonvisual nodes.
        for name, _, symbol, title in PROJECTS:
            open_project('/'+name+'.ced')
            label('Project opened')
            label(title,234,182,'ffffff','50769a')
            label(symbol,776,202,'202020','ffffff')
            ui.click(367,130)
            write('/'+name[0:2]+'.ced')
            ui.key('ret')
            label('Project saved')
            output = '/'+name[0:2].upper()+'.CED'
            original = (ROOT/'user/kol_f_edit'/(name+'.ced')).read_bytes()
            assert contents(output) == original, name
        # box_l has 156 records, including invisible buttons, code, imports
        # and types. Moving button 3 by one pixel must change one byte only.
        x_offset = 145*RECORD+24
        assert original[x_offset:x_offset+2] == b'5\0'
        ui.wait('Design outline for a hidden button', lambda rgb:
                setup['DESKTOP']['pixels'](rgb,[(233,227)]) == ((128,208,0),))
        for key in ('tab','tab','tab','right','f2'):
            ui.key(key)
        label('Project saved')
        assert contents('/BO.CED') == original[:x_offset]+b'6'+original[x_offset+1:]
        ui.key('f6')
        label('Source exported')
        exported = contents('/BO.C')
        assert b'"Use BoxLib 13.12.10"' in exported
        assert b'DefineButton(6,25,20,20,3|BT_HIDE,' in exported
        assert b'button_3_but_new_file()' in exported
        assert b'pushad' not in exported and b'mcall' not in exported
        ui.key('esc')
        ui.key('esc')
        # Compile the exported file using the guest frontend, then verify
        # the generated program reproduces the label in form coordinates.
        compiler = runpy.run_path(str(HERE/'check-ktcc.py'))
        console, run, line, binary = compiler['compiler_session'](work/'vm', disk)
        console.cursor = ui.cursor
        # Both editors should receive paths from the stock file associations.
        run('open /form.ced')
        label('Project opened')
        label('hello',268,342,'202020','f4f5f6')
        ui.key('esc')
        console.cursor = ui.cursor
        run('open /demo.syn')
        label('Source ready',20,465,'121212','d4d4d4')
        ui.key('esc')
        console.cursor = ui.cursor
        run('cmm -o /test.bin /form.c')
        line('C--: /test.bin')
        line('[Program exited] Status 0')
        assert binary().startswith(b'K64APP01')
        ui.key('esc')
        run('/test.bin')
        label('hello',60,184,'202020','f4f5f6')
        print('PASS Kol F Edit design, undo/redo, three original CED projects, invalid load, C-- export, build and launch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(Path(tmp), args.bin_dir.resolve())

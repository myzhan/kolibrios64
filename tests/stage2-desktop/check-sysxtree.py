#!/usr/bin/env python3
"""Drive the native System X-Tree browser and verify the on-disk copy."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/SYSXTREE.BIN', '/LIB/FS.K64')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'xtpick.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'xtree-dialog-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/XTPICK.BIN'] = probe
    payload = work / 'payload'
    payload.write_bytes(b'System X-Tree\n')
    # The name and extension comparators must disagree on the first file.
    manifest['/BROWSE/A.ZZZ'] = work / 'other'
    manifest['/BROWSE/A.ZZZ'].write_bytes(b'wrong order')
    manifest['/BROWSE/LONG NAME.TXT'] = payload
    manifest['/BROWSE/DST/TEST'] = payload
    disk, serial = work / 'desktop.img', work / 'serial.log'
    for i in range(38):
        ext = {0:'TXT', 1:'ASM', 3:'GIF', 19:'BIN', 37:'LOG'}.get(i,'DAT')
        manifest[f'/BROWSE2/N{i:02d}.{ext}'] = payload
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    second = work / 'second.img'
    second.write_bytes(builder['build_image'](manifest={'/MARKER': payload}, include_roms=False)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    blue = bytes.fromhex('244f88')
    with HW['machine'](work, bin_dir, memory=256, serial=f'file:{serial}',
                       devices=('virtio-blk-pci,drive=desktop', 'virtio-blk-pci,drive=target'),
                       drives=(drive, f'if=none,id=target,format=raw,file={second}')):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'sysxtree /browse')
        ui.wait('list', lambda f: f.count(blue) > 9000)
        atlas = (ROOT / 'user/sysxtree/xtree.bgr').read_bytes()

        def icon(frame, index, row):
            start = index*12*9*3
            bgr = atlas[start:start+12*9*3]
            rgb = b''.join(bgr[i:i+3][::-1] for i in range(0, len(bgr), 3))
            pos = ((196+row*18)*1024+170)*3
            return all(frame[pos+y*3072:pos+y*3072+36] == rgb[y*36:y*36+36] for y in range(9))

        ui.wait('original folder and text tiles', lambda f: icon(f, 2, 0) and icon(f, 6, 2))

        def color_at(f, x, y):
            i = ((140+y)*1024+160+x)*3
            return f[i:i+3]

        def menu(index, row):
            x = 6+56*index
            ui.click(160+x+24, 140+14)
            ui.wait('menu header and first item', lambda f:
                    color_at(f,x+2,8)==blue and color_at(f,x+2,32)==blue)
            ui.click(160+x+28, 140+38+20*row)
            ui.move(850,600)

        # Navigation must not leak arrow keys through to the file list.
        for key in ('f10','right','down','ret'):
            ui.key(key)
        ui.wait('keyboard View / Ext. sort', lambda f: icon(f,6,1) and color_at(f,300,56)==blue)
        menu(1,0)
        ui.wait('mouse View / Name sort', lambda f: icon(f,6,2))
        menu(2,1)
        ui.wait('About overlay', lambda f: color_at(f,90,130)==blue and
                color_at(f,92,133)==bytes.fromhex('ffffff'))
        ui.key('esc')
        ui.wait('About dismissed', lambda f: color_at(f,90,130)!=blue)
        menu(0,3)
        ui.wait('unavailable Delete keeps menu open', lambda f: color_at(f,8,32)==blue)
        ui.click(160+280,140+60)
        ui.wait('outside click dismissed without opening DST',lambda f: icon(f,2,0) and icon(f,6,2))
        ui.click(160+118, 140+38)
        ui.wait('extension header', lambda f: icon(f, 6, 1))
        ui.click(160+37, 140+38)
        ui.wait('name header', lambda f: icon(f, 6, 2))
        # Edit /browse into /browse2 by removing the middle x.
        for key in ('f11', 'x', '2', 'left', 'backspace', 'ret'):
            ui.key(key)

        def thumb(f, first):
            # With 38 entries and 19 visible rows, half of the 324px track
            # is the thumb. Validate every row after each scroll.
            start = first*162//19
            pos = ((140+52+9)*1024+160+626)*3
            track = bytes.fromhex('778877')
            bar = bytes.fromhex('335533')
            return all(f[pos+3072*y:pos+3072*y+3] ==
                       (bar if start<=y<start+162 else track) for y in range(324))

        ui.wait('F11 path insertion and proportional thumb',lambda f: icon(f,6,0) and thumb(f,0))
        ui.click(789,529)
        ui.move(850,600)
        ui.wait('down button scrolls one row',lambda f: icon(f,7,0) and thumb(f,1))
        ui.click(789,196)
        ui.move(850,600)
        ui.wait('up button scrolls one row',lambda f: icon(f,6,0) and thumb(f,0))
        ui.move(500,300)
        HW['runtime']['monitor'](ui.art, 'mouse_move 0 0 -1')
        ui.wait('wheel down',lambda f: icon(f,5,0) and thumb(f,3))
        ui.drag((789,260),(789,480))
        ui.move(850,600)
        ui.wait('thumb tracks drag to last page',lambda f: icon(f,8,0) and icon(f,6,18) and thumb(f,19))
        ui.click(789,206)
        ui.move(850,600)
        ui.wait('track click returns to start',lambda f: icon(f,6,0) and thumb(f,0))
        for key in ('f11','home','right','end','left','delete','ret'):
            ui.key(key)
        ui.wait('path delete returns to original folder',lambda f: icon(f,2,0) and icon(f,6,2))
        for key in ('f2', 'down', 'f5', 'esc'):
            ui.key(key)
            if key == 'f5':
                # Counted labels must stop after the filename. A stale R8
                # paints replacement glyphs through the adjacent columns.
                def clean_label(frame):
                    return all(frame[((y*1024+350)*3):((y*1024+500)*3)] == blue*150
                               for y in range(210, 226))
                ui.wait('bounded filename', clean_label)
        ui.wait('clipboard owner closed', lambda f: f.count(blue) < 9000)
        run(ui, 'sysxtree /browse')
        ui.wait('new browser', lambda f: f.count(blue) > 9000)
        for key in ('ret', 'f6', 'f12', 'backspace', 'f7', 'backspace', 'f6'):
            ui.key(key)
        ui.wait('pasted at second volume root', lambda f: icon(f, 6, 0))
        ui.click(160+236, 140+406)
        ui.wait('boot volume button', lambda f: icon(f, 2, 0))
        ui.key('esc')
        ui.wait('closed', lambda f: f.count(blue) < 9000)
        def pick(mode, keys):
            run(ui, 'xtpick ' + mode)
            ui.wait('chooser ' + mode, lambda f: f.count(blue) > 9000)
            for key in keys:
                ui.key(key)
            ui.wait('selection ' + mode, lambda f: f.count(blue) < 9000)

        pick('o', ['ret', 'down', 'ret'])
        pick('s', ['f4', 'n', 'e', 'w', 'dot', 't', 'x', 't', 'ret'])
        pick('d', ['ret', 'f4'])
        run(ui, 'sysxtree /browse')
        ui.wait('menu copy source', lambda f: icon(f,2,0) and icon(f,3,1))
        ui.key('down')
        menu(0,1)  # Copy A.ZZZ
        ui.key('home')
        menu(0,0)  # Open DST
        ui.wait('menu Open', lambda f: icon(f,6,0))
        menu(0,2)  # Paste
        ui.wait('menu Paste', lambda f: icon(f,3,0) and icon(f,6,1))
        menu(0,5)
        ui.wait('menu Exit', lambda f: f.count(blue)<9000)
    model = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
    fs = model['Fat32'](disk.read_bytes(), long_names=True)
    assert fs.read('/BROWSE/DST/A.ZZZ') == b'wrong order'
    assert fs.read('/BROWSE/DST/LONG NAME.TXT') == payload.read_bytes()
    assert fs.read('/OPEN.RES') == b'/BROWSE/LONG NAME.TXT\0'
    assert fs.read('/SAVE.RES') == b'/new.txt\0'
    assert fs.read('/DIR.RES') == b'/BROWSE\0'
    assert all(e.name.upper() != 'NEW.TXT' for e in fs.readdir('/'))
    target = model['Fat32'](second.read_bytes(), long_names=True)
    assert target.read('/LONG NAME.TXT') == payload.read_bytes()
    print('PASS System X-Tree browser menus, path editing, scrollbar, keyboard navigation, extension sorting and cross-process KLF1 paste, original icons, two volumes and three dialog modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xtree-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

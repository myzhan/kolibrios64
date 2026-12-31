#!/usr/bin/env python3
"""Exercise FillScr, Palitra and the Pixie folder player without their .BIN aliases."""

import argparse
import array
import math
from pathlib import Path
import runpy
import tempfile
import time
import wave

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
player = runpy.run_path(str(HERE/'check-pixie.py'))
ROOT = setup['ROOT']
SYSTEM = '/SYS/SETTINGS/SYSTEM.INI'
APP = '/SYS/SETTINGS/APP.INI'
LEGACY = '/SETTINGS/PIXIE.INI'
MEDIA = '/SYS/MEDIA/'
PALETTE = MEDIA+'PALITRA'
PLAYER = MEDIA+'PIXIE'
FILL = MEDIA+'FILLSCR'


def launch(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run dialog', lambda f: any(
        setup['MATCH'](f,x,y,'Open a program',bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
        for x,y in ((214,252),(342,372),(342,368))))
    for c in command.lower():
        ui.key({'/':'slash', ' ':'spc', ',':'comma'}.get(c,c))
    ui.key('ret')
    ui.move(932,632)


def text(ui, x, y, value, fg='000000', bg='ffffff'):
    ui.wait(value, lambda frame: setup['MATCH'](frame,x,y,value,bytes.fromhex(fg),bytes.fromhex(bg)))


def pixel(frame, x, y):
    p = 3*(y*1024+x)
    return frame[p:p+3]


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p:files[p] for p in (FILL,PALETTE,PLAYER,MEDIA+'AC97SND','/SYS/ESKIN',
                                     '/SYS/LAUNCHER','/PROGRAMS/RUN.BIN')}
    if tools:
        for path in (FILL,PALETTE,PLAYER):
            manifest[path] = tools/(path.split('/')[-1].lower()+'.bin')

    def put(path, payload):
        local = work/f'item{len(manifest)}'
        local.write_bytes(payload)
        manifest[path] = local

    # A full original 6x6 grid takes 431 bytes even without any spaces.
    colors = [bytes((100+i,130+i,160+i)) for i in range(36)]
    grid = ','.join(str(c) for rgb in colors for c in rgb)
    put('/SYS/SETTINGS/AUTORUN.DAT', f'{FILL} "{grid}" -1\r\n'.encode())
    system = (b'\xef\xbb\xbf[style]\r\nbg_program=/sys/media/kiv\r\nbg_param=old\r\n'
              b'buttons_gradient=1\r\n[other]\r\nkeep=unchanged\r\n')
    put(SYSTEM,system)
    app = (b'; shared settings\r\n[Other]\r\n'+b'; comment\r\n'*600+
           b'[Pixie]\r\nlast_folder=/Test Music\r\nwindow_mode=1\r\n'
           b'win_x_normal=156\r\nwin_y_normal=86\r\nwin_x_small=680\r\nwin_y_small=550\r\n'
           b'custom=preserve\r\n[OtherTwo]\r\ncompact=3\r\n')
    put(APP,app)
    legacy = b'[Pixie]\ncompact=0\nlast_folder=/Wrong\n'
    put(LEGACY,legacy)
    for name,hz in (('Alpha',440),('Beta',660)):
        path = work/(name+'.wav')
        tone = array.array('h',(round(12000*math.sin(i*hz*math.tau/48000)) for i in range(144000)))
        with wave.open(str(path),'wb') as out:
            out.setparams((1,2,48000,0,'NONE',''))
            out.writeframes(tone.tobytes())
        manifest['/Test Music/'+path.name] = path
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,writable_paths=[APP,SYSTEM,LEGACY])[0])

    def read(path):
        return setup['FAT'](disk.read_bytes(),long_names=True).read(path)

    recording = work/'audio.wav'
    with player['volume']['machine'](work/'session',bin_dir,disk,recording) as ui:
        # Sample away from desktop shortcuts and the taskbar.
        points = [(x,y) for y in (0,206,310,443,580,690) for x in (0,299,442,600,780,873)]
        ui.wait('all 36 FillScr cells',lambda f:[pixel(f,x,y) for x,y in points]==colors)
        print('PASS FillScr long RGB command, all 36 stretched colors')

        launch(ui,PALETTE+' N AA123456 00FFFFFF')
        text(ui,292,236,'AA123456')
        # Right-click the eyedropper to choose the secondary color, then
        # confirm the magnified live sample over a known FillScr cell.
        ui.move(600,271)
        monitor = setup['RUNTIME']['monitor']
        monitor(ui.art,'mouse_button 2')
        time.sleep(.16)
        monitor(ui.art,'mouse_button 0')
        ui.move(850,500)
        sampled = colors[22]
        hex2 = '00'+sampled.hex().upper()
        text(ui,292,236,hex2)
        ui.wait('sample center',lambda f:pixel(f,476,324)==sampled)
        ui.click(850,500)
        text(ui,292,236,'AA123456')
        ui.wait('secondary swatch',lambda f:pixel(f,282,250)==sampled)
        first = bytes.fromhex('123456')

        def saved(mode):
            arg = f'{mode} AA123456 {hex2}'.encode()
            expected = system.replace(b'/sys/media/kiv',b'/sys/media/palitra').replace(b'=old',b'='+arg)
            ui.wait(mode+' style program and both colors',lambda _:read(SYSTEM)==expected)

        def checkers(f):
            return [pixel(f,x,y) for x,y in ((0,0),(8,0),(0,8),(8,8))]==[first,sampled,sampled,first]

        ui.click(500,489)
        saved('S')
        ui.click(410,489)
        ui.wait('chosen checkers',checkers)
        saved('C')
        ui.key('esc')
        launch(ui,FILL+' 255,255,255')
        ui.wait('temporary solid fill',lambda f:pixel(f,0,0)==bytes.fromhex('ffffff'))
        launch(ui,'/SYS/ESKIN')
        ui.wait('ESkin replays checkers',checkers)
        launch(ui,PALETTE+' S 00FF0000 000000FF')
        ui.wait('silk replay',lambda f:pixel(f,64,0)==bytes.fromhex('7f007f'))
        saved('C')
        print('PASS Palitra secondary screen picker, SYSTEM.INI preservation, ESkin C and hidden S')

        launch(ui,PLAYER)
        # The initial compact client is at (680,574). Only its F2 switch
        # should expose the configured full player and the saved folder.
        ui.wait('stored small player',lambda f:pixel(f,806,574)==bytes.fromhex('121212'))
        ui.key('f2')
        text(ui,164,114,'Test Music','eeeeee','242424')
        ui.key('f1')
        text(ui,215,238,'Pixie Player v2.95 Final','f5efb3','242424')
        ui.key('esc')
        ui.key('down')
        ui.key('ret')
        text(ui,164,133,'Beta','17a2cc','242424')
        time.sleep(.6)
        ui.key('ctrl-left')
        text(ui,164,133,'Alpha','17a2cc','242424')
        time.sleep(.6)
        ui.key('esc')
        ui.wait('shared APP.INI updated',lambda _:read(APP)==app.replace(b'window_mode=1',b'window_mode=0'))
    assert read(LEGACY)==legacy
    player['playback_order'](recording)
    print('PASS Pixie APP.INI compact restore, F2, F1, playback through AC97snd, PCM order and settings')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--tools',type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-color-media.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.tools)

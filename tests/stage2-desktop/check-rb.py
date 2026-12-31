#!/usr/bin/env python3
"""Verify the classic six-entry desktop popup against real desktop applications."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = tools['ROOT']
icons = runpy.run_path(str(HERE/'check-desktop-icons.py'))
labels = ('Background','Desktop','Icon manager','Device setup','Debug board','Processes')


def matches(x,y,value):
    # The popup uses system palette values. Infer the two colors and
    # verify their mask across all 15 pixels of the original row height.
    mask = setup['RUNTIME']['glyph_line'](value,b'1',b'0')
    w = len(value)*8
    origin = (1024*y+x)*3
    def probe(rgb):
        pixels = b''.join(rgb[origin+i*3072:origin+i*3072+w*3] for i in range(15))
        ink = mask.index(b'1')*3
        paper = mask.index(b'0')*3
        fg,bg = pixels[ink:ink+3],pixels[paper:paper+3]
        return fg!=bg and pixels==b''.join(fg if m==49 else bg for m in mask[:15*w])
    return probe


def check(work,bin_dir):
    builder=runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    config='/SETTINGS/ICON.INI'
    original=Path(manifest[config]).read_bytes()
    ini=work/'icon.ini'
    ini.write_bytes(b'[desktop]\nright_click=rb\n'+original)
    manifest[config]=ini
    # All three boot importers can still be pending while the wallpaper
    # and pointer already look idle. RB dismisses on focus loss. Observe
    # a real foreground handoff after the last launcher entry instead of
    # assuming the first unobstructed frame marks the end of startup.
    startup='/SYS/SETTINGS/AUTORUN.DAT' if '/SYS/SETTINGS/AUTORUN.DAT' in manifest else '/SETTINGS/AUTORUN.DAT'
    autorun=work/'autorun.dat'
    autorun.write_bytes(Path(manifest[startup]).read_bytes()+b'\n/PROGRAMS/RUN.BIN "" -1\n')
    manifest[startup]=autorun
    disk=work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def wait_run():
            ui.wait('Run',lambda f:any(setup['MATCH'](f,x,y,'Open a program',
                bytes.fromhex('ade8f4'),bytes.fromhex('182532')) for x,y in ((214,252),(342,372))))
        def launch(args='@400,280'):
            ui.key('meta_l-r')
            wait_run()
            for c in 'rb '+args:
                ui.key({' ':'spc','@':'shift-2',',':'comma'}.get(c,c))
            ui.key('ret')
            ui.move(950,658)

        first=matches(405,300,labels[0])
        asset=(ROOT/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        # Autorun can briefly own the first task button and the area where
        # RB is about to open. The initial desktop samples miss both.
        points=((100,744),(450,340),(640,400))
        idle=tuple(tuple(asset[i:i+3][::-1]) for x,y in points for i in [4*(1024*y+x)])
        def ready(rgb):
            pixels=setup['DESKTOP']['pixels']
            return (pixels(rgb,points)==idle and
                    pixels(rgb,[(400,280),(401,282)])==((0,0,0),(255,255,255)))

        def desktop_popup(label):
            # app_desktop_menu_open acts on the press. Keep it down until
            # RB paints its first row, including during the boot repaint.
            ui.move(400,280)
            ui.wait('right-click target clear and pointer in place',ready)
            monitor=setup['RUNTIME']['monitor']
            try:
                monitor(ui.art,'mouse_button 2')
                ui.wait(label,first)
            finally:
                monitor(ui.art,'mouse_button 0')
            time.sleep(.15)  # separate release from the next pointer input

        def popup():
            launch()
            ui.wait('RB popup',first)

        # Exercise the actual desktop hook. The built-in menu has different
        # geometry and text, so a missing executable cannot silently pass.
        wait_run()
        ui.key('esc')
        setup['RUNTIME']['wait_classic_desktop'](ui.art,'rb-ready.ppm',asset)
        desktop_popup('desktop RB opened')
        ui.move(950,658)
        for i,value in enumerate(labels):
            ui.wait(value,matches(405,300+15*i,value))
        ui.click(742,530)
        ui.wait('outside dismissal',lambda rgb:not first(rgb))
        launch('@1010,730')
        edge=matches(910,639,labels[0])
        ui.wait('flip left and above pointer',edge)
        ui.key('esc')
        ui.wait('escape',lambda rgb:not edge(rgb))
        launch('@400,280 et')
        estonian=matches(405,300,'Taust')
        ui.wait('Estonian entries',estonian)
        ui.key('esc')
        ui.wait('escape',lambda rgb:not estonian(rgb))

        for i in (0,1,2,3,4,5):
            if i==0:
                desktop_popup('desktop RB reopened')
            else:
                popup()
            if i==5:
                ui.key('up')
                ui.key('ret')
            else:
                ui.click(435,307+15*i)
                ui.move(950,658)
            if i==0:
                ui.wait('Pic4',lambda rgb:setup['DESKTOP']['pixels'](rgb,[(339,319)])==((0,0,0),))
            elif i==1:
                tools['label'](ui,'Docky stopped',144,396,'acbccd','182532')
            elif i==2:
                ui.wait('Icon Manager',icons['status']('CLICK BUTTON'))
            elif i==3:
                tools['label'](ui,'System language',204,210,'e9edf2','182532')
            elif i==4:
                tools['label'](ui,'User',925,60,'ade8f4','365672')
            else:
                tools['label'](ui,'Process manager',332,356,'ade8f4','182532')
            ui.key('esc')
        print('PASS configured RB popup, six original actions, arrow keys, edge placement, translation and outside dismissal')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rb-',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

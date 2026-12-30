#!/usr/bin/env python3
"""Exercise stock APP_PLUS, SYSPANEL and BARSCFG paths, live reloads and exact INI updates."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = setup['ROOT']
assemble = runpy.run_path(str(HERE/'check-startup-paths.py'))['assemble']
TASK = '/SYS/SETTINGS/TASKBAR.INI'
DOCK = '/SYS/SETTINGS/DOCKY.INI'
APPS = '/SYS/SETTINGS/APP_PLUS.INI'
KTB = '/SETTINGS/TASKBAR64.CFG'
KDK = '/SETTINGS/DOCKY64.CFG'
ARG = 'tool with space, version=2'
TITLE = 'Additional Tools'


def launch(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run dialog', lambda f: any(
        setup['MATCH'](f,x,y,'Open a program',bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
        for x,y in ((214,252),(342,372),(342,368))))
    for ch in command:
        ui.key({'/': 'slash', '@': 'shift-2', '_': 'shift-minus'}.get(ch, ch))
    ui.key('ret')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    required = ('/SYS/APP_PLUS', '/SYS/SYSPANEL', '/SYS/BARSCFG', '/SYS/SEARCHAP',
                '/SYS/LAUNCHER', '/SYS/@DOCKY', '/PROGRAMS/RUN.BIN', '/SYSTEM/GAMEICO.RAW')
    manifest = {key: files[key] for key in required}
    if tools:
        for name in ('APP_PLUS', 'SYSPANEL', 'BARSCFG'):
            manifest['/SYS/'+name] = tools/(name.lower().replace('_', '')+'.bin')

    def put(path, data):
        source = work/f'item{len(manifest)}'
        source.write_bytes(data)
        manifest[path] = source

    # Start search first. Another APP_PLUS invocation binds the external
    # directory during the search delay. The interactive one must wait.
    put('/SYS/SETTINGS/AUTORUN.DAT',
        b'/SYS/SEARCHAP "-d 170" 10\r\n/SYS/APP_PLUS "" 30\r\n/SYS/APP_PLUS "/extras" -1\r\n')
    log = runpy.run_path(str(HERE/'check-desktop-launchers-paths.py'))['LOG']
    manifest['/EXTRAS/UTILS/NOTES'] = assemble(work, 'probe', log)
    # No aliases for all three tools. Verify /k takes priority over the
    # translated NOTES.BIN name, and exercise the original relative syntax.
    catalog = (b'\xef\xbb\xbf[Config]\r\ntitle='+TITLE.encode()+b'\r\nwin_width=600\r\n'
               b'cell_w=73\r\ncell_h=71\r\n'+b'; comment\r\n'*920+
               b'[Programs]\r\nExternal=/k/utils/notes|'+ARG.encode()+b',46\r\n'
               b'Panels=barscfg,6\r\n')
    put(APPS, catalog)
    task = (b'; keep aliases and custom colors\r\n[Variables]\r\nPanelHeight=28\r\n'
            b'PanelWidth=0\r\nSoftenHeight=4\r\nButtonTopOffset=3\r\nButtonBottOffset=3\r\n'
            b'[Flags]\r\nAttachment=1\r\nSoftenUp=1\r\nSoftenDown=1\r\nMinLeftButton=1\r\n'
            b'MinRightButton=0\r\nClock=1\r\nCpuUsage=1\r\nChangeLang=1\r\nMenuButton=1\r\n'
            b'RunApplButtons=1\r\nClnDesktButton=1\r\n[Colors]\r\nAltTab=245,124,10\r\n')
    dock = (b'[@]\r\nlocation=0\r\nfsize=0\r\nashow=0\r\n; do not erase shortcuts\r\n'
            b'[Panels]\r\npath=barscfg\r\nparam=\r\nicon=6\r\n')
    put(TASK, task)
    put(DOCK, dock)
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def volume():
        return setup['FAT'](disk.read_bytes(),long_names=True)

    def message(label, x, y, bg='f0f0f0', ink='121212'):
        ui.wait(label, lambda f: setup['MATCH'](f,x,y,label,bytes.fromhex(ink),bytes.fromhex(bg)))

    def title():
        message(TITLE, 137+(600-len(TITLE)*8)//2, 221, 'dce0e7')

    def click(x, y):
        ui.click(150+x,135+y)
        ui.move(900,510)

    with setup['machine'](work/'apply',bin_dir,disk) as ui:
        title()
        ui.key('home')
        ui.key('ret')

        def launched(_):
            fs = volume()
            return any(e.name == 'LAUNCH.LOG' for e in fs.readdir('/')) and (
                fs.read('/LAUNCH.LOG') == ARG.encode()+b'\0')

        ui.wait('APP+ passed command through /k alias', launched)
        ui.key('right')
        ui.key('ret')
        message('Dock position',167,153)
        ui.key('f6')
        message('Show taskbar',203,160,'daeefa')
        click(328,338)
        message('Attach at top',203,196,'daeefa')
        click(30,140)
        click(292,223)
        click(292,303)
        message('29',394,351)
        ui.key('f5')
        message('INI reloaded. F2 saves the panel settings.',167,543,ink='326684')
        message('29',394,351)
        message('4',394,431)
        message('Attach at top',203,196,'daeefa')
        click(525,211)
        click(525,265)
        click(525,305)
        message('[x] Always show',668,431,'e2e4e8')
        ui.key('esc')
        title()
        ui.key('esc')
        launch(ui, '/sys/@docky')
        ui.wait('single original pin after reimport', lambda _:
                struct.unpack_from('<4sIII',volume().read(KDK)) == (b'KDK1',2,3,1))
        ui.click(20,398)
        message('Dock position',167,153)
    fs = volume()
    expected = (task.replace(b'Attachment=1',b'Attachment=0').replace(b'Clock=1',b'Clock=0')
                .replace(b'Height=28',b'Height=29').replace(b'Offset=3',b'Offset=4'))
    assert fs.read(TASK) == expected, fs.read(TASK)
    assert fs.read(DOCK) == dock.replace(b'location=0',b'location=2').replace(b'size=0',b'size=1').replace(
        b'ashow=0',b'ashow=1')
    assert fs.read(APPS) == catalog
    magic, flags, height, _, offset, _ = struct.unpack('<4sIIIII',fs.read(KTB))
    assert magic == b'KTB1' and flags & 10 == 2 and (height,offset) == (29,4)
    print('PASS SEARCHAP wait, APP_PLUS binding, SYSPANEL launches, BARSCFG persistence and live reload')

    # Keep both INIs on the second volume. A read-only primary must never
    # silently redirect an edit to the fallback.
    del manifest['/SYS/SETTINGS/AUTORUN.DAT']
    shadow = b'[Variables]\r\nPanelHeight=35\r\n'
    put('/SETTINGS/TASKBAR.INI',shadow)
    put('/SETTINGS/APP_PLUS.INI',b'[Config]\r\ntitle=Wrong file\r\n')
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/SETTINGS/TASKBAR.INI', DOCK))[0])
    with setup['machine'](work/'readonly',bin_dir,disk) as ui:
        launch(ui,'/sys/app_plus')
        ui.wait('floppy mode',lambda f: setup['DESKTOP']['pixels'](f,[(257,344),(257,381)])==
                ((181,215,241),(216,216,216)))
        ui.key('tab')
        ui.key('ret')
        title()
        ui.key('esc')
        launch(ui,'/sys/barscfg')
        message('Dock position',167,153)
        ui.key('f6')
        click(292,223)
        message('Applied to native settings. Could not update the INI file.',167,543,ink='b63a47')
    fs = volume()
    assert fs.read(TASK) == task and fs.read('/SETTINGS/TASKBAR.INI') == shadow
    assert struct.unpack_from('<I',fs.read(KTB),8)[0] == 29
    print('PASS stock APP+ warning, original path priority and read-only protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-panel-extras.',dir='/tmp') as folder:
        check(Path(folder),args.bin_dir.resolve(),args.tools and args.tools.resolve())

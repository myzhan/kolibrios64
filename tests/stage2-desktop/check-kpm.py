#!/usr/bin/env python3
"""Read-only KPM collection and native package verification on FAT32."""
import argparse
from pathlib import Path
import runpy
import tempfile
import xml.etree.ElementTree as ET
import zlib

from fixture_manifest import fixture_manifest

HERE=Path(__file__).resolve().parent
console=runpy.run_path(str(HERE/'check-console-examples.py'))
volume=runpy.run_path(str(HERE/'check-volume.py'))
root=console['ROOT']
launch=console['launch']
locate=console['locate']
match=console['matches']
catalog='/KOLIBRIOS/KPM/PACKAGES.XML'


def fixture(work):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    names=('/PROGRAMS/RUN.BIN','/PROGRAMS/KPM.BIN','/PROGRAMS/TERM.BIN',catalog)
    manifest={path:files[path] for path in names}
    packages=ET.parse(manifest[catalog]).findall('package')
    paths=[p.find('release').get('path') for p in packages]
    assert paths==sorted(set(paths)) and '/PROGRAMS/RUN.BIN' in paths
    source=builder['load_manifest'](root/'user/desktop-manifest.json')
    native={v for v in source.values() if v.startswith('build/user-') and v.endswith('.bin')}
    assert {source[p] for p in paths}==native and len(native)==len(paths)
    images={Path(files[p]) for p in paths}
    assert len(images)==len(paths)
    for package,path in zip(packages,paths):
        payload=Path(files[path]).read_bytes()
        release=package.find('release')
        assert payload[:8]==b'K64APP01',path
        assert release.get('size')==str(len(payload)),path
        assert release.get('crc32')==f'{zlib.crc32(payload):08x}',path
    # Alter only the test disk. Keep the executable header and size intact.
    damaged=work/'altered.bin'
    data=bytearray(Path(files['/PROGRAMS/TTFVIEW.BIN']).read_bytes())
    data[-1]^=1
    damaged.write_bytes(data)
    manifest['/PROGRAMS/TTFVIEW.BIN']=damaged
    program=Path(manifest['/PROGRAMS/RUN.BIN']).read_bytes()
    crc=zlib.crc32(program)
    old=work/'legacy'
    old.write_bytes(b'MENUET01'+bytes(40))
    manifest['/LEGACY']=old
    xml=work/'test.xml'
    xml.write_text(f"""<?xml version="1.0"?>
<collection>
  <!-- Original KPM attribute layout, plus optional local verification fields -->
  <package name="run" version='2' group="tools">
    <description title="Run &amp; launch" />
    <release file="run.7z" size="{len(program)}" crc32="{crc:08x}" />
  </package>
  <package name="absent" version="3" group="misc">
    <description title="Unavailable"/><release file="missing.7z"/>
  </package>
  <package name="old" version="1" group="misc">
    <description title="Legacy"/><release file="old.7z" path="/LEGACY"/>
  </package>
  <package name="damaged" version="1" group="misc">
    <description title="Mismatch"/><release file="bad.7z" path="/PROGRAMS/RUN.BIN" crc32="{crc^1:08X}"/>
  </package>
  <package name="short" version="1" group="misc">
    <description title="Size"/><release file="small.7z" path="/PROGRAMS/RUN.BIN" size="1"/>
  </package>
</collection>""")
    manifest['/T.XML']=xml
    broken=work/'broken.xml'
    broken.write_text(xml.read_text().replace('</collection>','</bad>'))
    manifest['/B.XML']=broken
    disk=work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    return disk


def check(ui):
    def command(args,lines):
        launch(ui,'kpm '+args)
        x,y=ui.wait(args,lambda f:locate(f,lines[0]))
        for i,line in enumerate(lines):
            if line:
                ui.wait(line,lambda f:match(f,x,y+i*16,line))
        ui.wait('program exit',lambda f:any(match(f,x,y+i*16,'[Program exited]') for i in range(len(lines),17)))
        ui.key('esc')
        ui.wait('terminal closed',lambda f:not match(f,x,y,lines[0]))
    command('--list-packages --filter /programs/run.bin',
            ['available packages:',None,'run-K64APP01-system  /PROGRAMS/RUN.BIN','Packages 1'])
    command('--verify --filter ttfview',
            ['package verification:',None,'CRC32 ttfview-K64APP01-develop  /SYS/DEVELOP/TTFVIEW',
             'Packages 1, failed 1'])
    command('--list-installed /t.xml',['installed packages:',None,'run-2-tools','Packages 1'])
    command('--verify /t.xml',['package verification:',None,'OK run-2-tools','MISSING absent-3-misc',
                              'NOT-K64 old-1-misc','CRC32 damaged-1-misc','SIZE short-1-misc',
                              'Packages 5, failed 4'])
    command('--list-packages /t.xml --filter launch',
            ['available packages:',None,'run-2-tools  Run & launch','Packages 1'])
    command('--list-packages /b.xml',['Invalid collection'])
    command('--install-all',['Read-only mode. No packages installed.'])
    print('PASS KPM local XML, filtering, native headers, missing files, CRC32, size and read-only mode')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kpm.',dir='/tmp') as tmp:
        work=Path(tmp)
        with volume['machine'](work/'guest',args.bin_dir.resolve(),fixture(work)) as ui:
            check(ui)

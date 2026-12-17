#!/usr/bin/env python3
"""Offline SAS.Planet caches, zoom fallback and original box_lib marker trees."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import struct
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
font = (root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder,root/'user/desktop-manifest.json')
    original = Path(manifest['/SYS/PL_METKI.LST']).read_bytes()
    assert len(original)==26+40*23+1 and original[:6]==b'tree \x00'
    red, green, blue, white = (232,15,25), (20,210,30), (10,30,230), (232,235,240)
    cream = (255,255,208)

    def tile(path,color):
        target=work/('tile'+str(len(manifest))+Path(path).suffix)
        image=Image.new('RGB',(256,256),color)
        if path.endswith('y0.png') and path.startswith('z1/'):
            image.paste(green,(128,0,256,128))
            image.paste(blue,(0,128,128,256))
            image.paste(white,(128,128,256,256))
        image.save(target)
        manifest['/CACHE/'+path]=target

    tile('z1/0/x0/0/y0.jpg',red)
    tile('z1/0/x0/0/y0.gif',green)
    tile('z1/0/x0/0/y0.png',red)
    tile('z3/0/x0/0/y0.png',blue)
    tile('z3/0/x2/0/y2.png',red)
    tile('z3/0/x3/0/y2.png',green)
    tile('z18/77/x79227/40/y40980.png',white)
    tile('z1/0/x0/0/y0.bmp',blue)
    ini=work/'custom.ini'
    ini.write_text('[Map]\nCache=/CACHE\next0=.jpg\next1=.png\next2=.gif\next3=.bmp\n')
    manifest['/SETTINGS/PLANET_V.INI']=ini
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def labels(label, x, y, ink=0, bg=0xcbd7dd):
            points = [(20+x+6*i+dx,44+y+dy) for i in range(len(label)) for dy in range(9) for dx in range(6)]
            colors = tuple(tuple((ink if font[9*ch+dy]&(1<<dx) else bg).to_bytes(3,'big'))
                           for ch in label.encode('cp866') for dy in range(9) for dx in range(6))
            ui.wait(label,lambda f: setup['DESKTOP']['pixels'](f,points)==colors,timeout=9)

        def pixels(label, samples, error=0):
            def matches(frame):
                found=setup['DESKTOP']['pixels'](frame,list(samples))
                return all(abs(a-b)<=error for p,q in zip(found,samples.values())
                           for a,b in zip(p,q))
            ui.wait(label,matches,timeout=9)

        def click(x,y):
            ui.click(20+x,44+y)
            ui.move(865,600)

        def grip(w,h):
            pixels('resize grip %dx%d'%(w,h),{(20+w-3,44+h-3):(120,134,144)})

        def launch():
            setup['AC97SND']['run_command'](ui,'planet_v')
            ui.move(860,610)
            labels('Cache:',175,13)
            grip(485,301)
            pixels('JPEG',{(80,122):red},5)
            ui.drag((500,340),(761,591))
            ui.move(865,600)
            grip(746,552)
            pixels('preserve JPEG at new stride',{(80,122):red},5)

        launch()
        labels('Москва',532,115,0,0xb1ccdf)
        click(630,40)
        pixels('GIF',{(80,122):green})
        click(681,40)
        pixels('BMP',{(80,122):blue})
        click(590,40)
        pixels('PNG',{(80,122):red,(202,122):green,(80,250):blue,(202,250):white})
        ui.key('equal')
        labels('2',125,13)
        pixels('both fallback levels initially enabled',{(80,122):blue,(202,122):red,(390,380):red})
        click(9,10)
        click(9,24)
        pixels('missing zoom 2',{(80,200):cream})
        click(9,10)
        pixels('parent quadrants',{(80,122):red,(390,122):green,(80,380):blue,(390,380):white})
        click(9,24)
        pixels('child overlay',{(80,122):blue,(202,122):red,(390,380):red})
        ui.key('right')
        pixels('pan right',{(80,122):green,(390,380):cream})
        ui.key('down')
        pixels('pan down',{(80,122):red,(202,122):green})
        ui.key('left')
        ui.key('up')
        pixels('pan back',{(80,122):blue,(202,122):red,(390,380):red})
        ui.key('shift-equal')
        labels('3',125,13)
        ui.click(730,32)
        ui.move(940,650)
        pixels('maximized third row and clipped fourth column',
               {(80,122):blue,(570,590):red,(789,590):green,(802,599):(203,215,221)})
        ui.click(988,12)
        ui.move(865,600)
        grip(746,552)
        labels('3',125,13)
        ui.drag((761,591),(420,260))
        ui.move(865,600)
        grip(485,301)
        pixels('minimum size clipping',{(279,329):blue,(281,329):(203,215,221)})
        ui.drag((500,340),(761,591))
        ui.move(865,600)
        grip(746,552)
        ui.key('minus')
        ui.key('minus')
        labels('1',125,13)
        click(9,10)
        click(9,24)
        click(590,135)
        ui.key('ret')
        labels('18',125,13)
        labels('x 79227   y 40980',526,71)
        pixels('1024-tile directory groups',{(80,122):white})
        click(605,386)
        for ch in ('t','e','s','t','ret','f2'):
            ui.key(ch)
        labels('Markers saved',526,532,0x800000)
        saved=setup['FAT'](disk.read_bytes(),long_names=True).read('/SETTINGS/PL_METKI.LST')
        assert len(saved)==26+24*40+1 and saved[26:-41]==original[26:-1]
        assert struct.unpack_from('<IIB',saved,len(saved)-33)==(79227,40980,18)
        assert saved[-21:-16]==b'test\0'
        ui.key('esc')
        ui.key('esc')
        launch()
        labels('test',532,115+15*16,0,0xb1ccdf)
        click(585,358)
        click(654,96)
        labels('Marker moved',526,532,0x800000)
        click(689,96)
        labels('test',532,115+15*16,0xffffff,0x5073a1)
        ui.key('delete')
        labels('Marker deleted',526,532,0x800000)
        click(676,415)
        labels('Markers saved',526,532,0x800000)
        saved=setup['FAT'](disk.read_bytes(),long_names=True).read('/SETTINGS/PL_METKI.LST')
        assert saved[26:]==original[26:]
    print('PASS Planet viewer resize/maximize/restore, codecs, SAS cache lookup, fallback, pan, zoom and marker persistence')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--host-only',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-planet-',dir='/tmp') as directory:
        work=Path(directory)
        subprocess.run([os.environ.get('CC','cc'),'-O1','-fsanitize=address,undefined',
                        '-I../common','check.c','-o',work/'grid'],cwd=root/'user/planet_v',check=True)
        subprocess.run([work/'grid'],check=True)
        if not args.host_only:
            check(work,args.bin_dir.resolve())

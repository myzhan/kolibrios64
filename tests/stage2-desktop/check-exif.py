#!/usr/bin/env python3
"""Verify EXIF/GPS/MakerNotes, embedded JPEG thumbnails and verbatim Save As."""
import argparse
import io
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
helpers = runpy.run_path(str(here/'check-skincfg.py'))
setup = helpers['SETUP']
root = helpers['ROOT']
app = root/'user/exif'
font = (root/'kernel/desktop/assets/classic-font.raw').read_bytes()


def jpeg(color):
    buf = io.BytesIO()
    Image.new('RGB', (24, 18), color).save(buf, 'JPEG', quality=95)
    return buf.getvalue()


def photo(order):
    def pack(fmt, *args):
        return struct.pack(order+fmt, *args)

    def item(tag, kind, n, value):
        v = pack('I', value) if isinstance(value, int) else value.ljust(4, b'\0')
        return pack('HHI', tag, kind, n) + v

    def directory(*items, nxt=0):
        return pack('H',len(items)) + b''.join(items) + pack('I',nxt)

    preview = jpeg((220, 40, 20))
    nikon = b'Nikon\x00\x02\x10\x00\x00II*\x00\x08\x00\x00\x00' + struct.pack('<HHHIII', 1,2,3,1,400,0)
    data = bytearray(512)
    data[:8] = (b'II' if order=='<' else b'MM') + pack('HI',42,16)
    primary = directory(item(0x10f,2,6,88), item(0x110,2,4,b'D50'),
                        item(0x8769,4,1,96),item(0x8825,4,1,144),nxt=192)
    data[16:16+len(primary)] = primary
    data[88:94] = b'NIKON\x00'
    exif = directory(item(0x829a,5,1,224),item(0x8827,3,1,pack('H',200)),item(0x927c,7,len(nikon),280))
    data[96:96+len(exif)] = exif
    gps = directory(item(1,2,2,b'N'),item(2,5,3,240))
    data[144:144+len(gps)] = gps
    thumb = directory(item(0x201,4,1,len(data)),item(0x202,4,1,len(preview)))
    data[192:192+len(thumb)] = thumb
    data[224:232] = pack('II',1,125)
    data[240:264] = pack('6I',35,1,5,1,21,2)
    data[280:280+len(nikon)] = nikon
    body = b'Exif\0\0' + data + preview
    image = jpeg((12,23,42))
    return image[:2] + b'\xff\xe1\x00\x05XMP\xff\xe1' + struct.pack('>H',len(body)+2) + body + image[2:]


def host(work):
    subprocess.run([os.environ.get('CC','cc'), '-Wall','-Wextra','-Werror','-fsanitize=address,undefined',
                    'library.c', 'check.c', '-o', work/'parser'], cwd=app, check=True)
    fixtures = []
    for i, order in enumerate(('<','>')):
        path = work/f'image{i}.jpg'
        path.write_bytes(photo(order))
        fixtures.append(path)
    subprocess.run([work/'parser', *fixtures], check=True)


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    library = Path(manifest['/LIB/EXIF.K64']).read_bytes()
    magic,size,count = struct.unpack_from('<8sII',library)
    assert magic==b'K64LIB02' and size==len(library)
    exports = [struct.unpack_from('<II',library,32+i*8) for i in range(count)]
    assert all(32+8*count<=entry<size for entry,_ in exports)
    names = [library[name:].split(b'\0',1)[0].decode() for _,name in exports]
    assert names[:6]==['exif_get_app1','exif_get_app2','exif_get_tag','exif_get_tag_id',
                       'exif_get_child','exif_get_thumbnail']
    original = photo('>')
    for name, value in [('A.JPG', original), ('B.JPEG', photo('<')), ('BAD.JPG', b'junk')]:
        path = work/name
        path.write_bytes(value)
        manifest['/'+name] = path
    manifest['/DCIM/Trip 12.JpEg'] = manifest['/A.JPG']
    settings = Path(manifest['/SETTINGS/ASSOC.INI']).read_bytes()
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    entries = helpers['FAT'](disk.read_bytes(),long_names=True).root()
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def label(value, row, color):
            points = [(28+6*i+x,78+10*row+y) for i in range(len(value)) for y in range(9) for x in range(6)]
            colors = tuple(tuple((color if font[9*ord(ch)+y]&(1<<x) else 0xffffd0).to_bytes(3,'big'))
                           for ch in value for y in range(9) for x in range(6))
            ui.wait(value,lambda f: setup['DESKTOP']['pixels'](f,points)==colors,timeout=8)

        def picker(title):
            ui.move(900, 640)
            ui.wait(title,lambda f: any(helpers['HW']['runtime']['caption_at'](f,title,x,y)
                                        for x,y in ((200,204),(328,324))),timeout=8)

        setup['AC97SND']['run_command'](ui,'exif /a.jpg')
        label('Manufacturer of digicam: NIKON',0,0xb0)
        label('Exposure time: 1/125',4,0xb00000)
        ui.click(140,59)
        label('GPS latitude: 35/1, 5/1, 21/2',5,0xb00000)
        ui.key('3')
        label('ISO: 400',4,0xb00000)
        ui.click(190,59)
        label('Embedded JPEG thumbnail',4,0xb000)
        ui.wait('embedded red thumbnail',lambda f: helpers['pixel'](f,32,136)[0]>200
                and helpers['pixel'](f,32,136)[1]<60,timeout=8)
        ui.click(85,59)
        picker('Save file')
        ui.key('f4')
        for char in 'saved.jpg':
            ui.key('dot' if char=='.' else char)
        ui.key('ret')
        label('Embedded JPEG thumbnail',4,0xb000)
        ui.click(35,59)
        label('Open a JPEG image.',0,0xb000)
        ui.click(60,59)
        picker('Open file')
        keep = [e for e in entries if e.is_dir or e.name.lower().endswith(('.jpg','.jpeg'))]
        index = next(i for i,e in enumerate(keep) if e.name=='B.JPEG')
        for key in ['right']*(index//11) + ['down']*(index%11):
            ui.key(key)
        ui.key('ret')
        label('ISO: 200',5,0xb00000)
        ui.key('esc')

        # A mixed-case extension and a space in the filename must survive
        # all three routes. Neither EXIF choice should replace default KIV.
        setup['AC97SND']['run_command'](ui,'eolite /dcim')
        def selected(rgb):
            start = 3 * (131 * 1024 + 340)
            return rgb[start:start+800].count(bytes.fromhex('92b1d9')) > 190
        ui.key('down')
        ui.wait('Eolite JPEG selected',selected,timeout=8)
        ui.key('alt-i')
        label('Exposure time: 1/125',4,0xb00000)
        ui.key('esc')
        ui.wait('Eolite after EXIF shortcut',selected,timeout=8)
        ui.move(402,138)
        setup['RUNTIME']['monitor'](ui.art,'mouse_button 2')
        ui.wait('right-click menu', lambda f: helpers['pixel'](f,575,140)==bytes.fromhex('01699c'),timeout=5)
        setup['RUNTIME']['monitor'](ui.art,'mouse_button 0')
        ui.key('up')
        ui.key('ret')
        label('Manufacturer of digicam: NIKON',0,0xb0)
        ui.key('esc')
        ui.wait('Eolite after context menu',selected,timeout=8)
        ui.key('ctrl-ret')
        def offered(rgb):
            return any(setup['MATCH'](rgb,x,y,'/PROGRAMS/EXIF.BIN',
                       bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
                       for x,y in ((216,310),(344,430)))
        ui.wait('EXIF after KIV and Animage',offered,timeout=8)
        ui.key('down')
        ui.key('down')
        ui.key('ret')
        label('Exposure time: 1/125',4,0xb00000)
        ui.key('esc')
        ui.key('esc')
        ui.wait('Eolite after Open with',selected,timeout=8)
        ui.key('ret')
        with Image.open(io.BytesIO(original)) as jpg:
            expected = jpg.getpixel((12,9))
        ui.wait('Enter still views original JPEG in KIV',lambda f: any(
            all(abs(a-b)<=3 for a,b in zip(helpers['pixel'](f,x,y),expected))
            for x,y in ((512,384),(640,504))),timeout=8)
        ui.key('esc')
    volume = helpers['FAT'](disk.read_bytes(),long_names=True)
    assert volume.read('/SAVED.JPG')==original and volume.read('/A.JPG')==original
    assert volume.read('/SETTINGS/ASSOC.INI') == settings
    print('PASS EXIF.K64 exports, viewer, GPS, Nikon, thumbnail, filtered open, Save As, Eolite, Files chooser and KIV default')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--host-only',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-exif-',dir='/tmp') as directory:
        host(Path(directory))
        if not args.host_only:
            check(Path(directory),args.bin_dir.resolve())

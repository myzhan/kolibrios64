#!/usr/bin/env python3
"""Drive ANIMAGE from the original desktop and independently decode its saved files."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
import time
from PIL import Image
from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
model=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
fat=model['Fat32']
Fat32Error=model['Fat32Error']


def source():
    im=Image.new('RGB',(67,53))
    im.putdata([((3*x+9*y)%256,(5*x+y)%256,(13*y+x)%256) for y in range(53) for x in range(67)])
    return im


def swatches(count):
    im=Image.new('RGB',(67,19))
    colors=[(i%256,255-i%256,(13*i+count)%256) for i in range(count)]
    im.putdata([colors[i%count] for i in range(im.width*im.height)])
    return im


def check_bmp(data,im):
    # Reconstruct the on-disk layout independently of Pillow's decoder.
    def field(at,n=4): return int.from_bytes(data[at:at+n],'little')
    w,h=im.size
    colors={}
    for y in range(h):
        for x in range(w):
            colors.setdefault(im.getpixel((x,y)),len(colors))
            if len(colors)>256: break
        if len(colors)>256: break
    bits=next(b for b in (1,4,8,24) if len(colors)<=1<<b)
    pitch=(w*bits+31)//32*4
    offset=54+(4<<bits if bits<24 else 0)
    assert field(28,2)==bits and field(10)==offset
    assert field(2)==len(data)==offset+pitch*h and field(34)==pitch*h
    if bits==24: return
    palette=b''.join(bytes((b,g,r,0)) for r,g,b in colors)
    assert data[54:offset]==palette.ljust(offset-54,b'\0')
    for y in range(h):
        row=bytearray(pitch)
        for x in range(w):
            byte,bit=divmod(x*bits,8)
            row[byte]|=colors[im.getpixel((x,y))]<<(8-bit-bits)
        start=offset+pitch*(h-1-y)
        assert data[start:start+pitch]==row


LONG_PNG='Pattern '+('я'*120)+'.png'


def prepare(disk):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        p=Path(tmp); src=source()
        for ext in ('png','bmp'):
            path=p/('pattern.'+ext); src.save(path); manifest['/PATTERN.'+ext.upper()]=str(path)
        manifest['/'+LONG_PNG]=manifest['/PATTERN.PNG']
        for count in (2,16,256):
            path=p/f's{count}.bmp'
            swatches(count).save(path)
            manifest[f'/S{count}.BMP']=str(path)
        # Exercise the same native codecs as the viewers, including a second
        # GIF frame which the still-image editor must not draw over the first.
        src.save(p/'lzw.tif',compression='tiff_lzw')
        src.convert('1').save(p/'mono.xbm')
        swatches(16).save(p/'anim.gif',save_all=True,append_images=[swatches(2)],duration=50,loop=0)
        gif=(p/'anim.gif').read_bytes()
        (p/'broken.gif').write_bytes(gif[:gif.index(b'\x2c\x00\x00\x00\x00')+15])
        fixture=runpy.run_path(str(Path(__file__).with_name('check-xcf.py')))['Fixture'](*src.size)
        table=fixture.reserve(3)
        fixture.patch(table,fixture.layer(*src.size,0,3,lambda x,y:src.getpixel((x,y))[::-1]))
        (p/'gimp.xcf').write_bytes(fixture.data)
        for name in ('lzw.tif','mono.xbm','gimp.xcf','anim.gif','broken.gif'):
            manifest['/'+name.upper()]=str(p/name)
        photo=p/'pattern.jpg'
        Image.new('RGB',src.size,(73,139,196)).save(photo,progressive=True)
        manifest['/PATTERN.JPG']=str(photo)
        damaged=p/'bad.png'
        blob=bytearray((p/'pattern.png').read_bytes())
        blob[-5]^=1
        damaged.write_bytes(blob)
        manifest['/BAD.PNG']=str(damaged)
        cfg=p/'games.ini'
        cfg.write_text('[Config]\ntitle=Edit\ndefault_icon=15\n[Edit]\nPNG=/PROGRAMS/ANIMAGE.BIN|/PATTERN.PNG,15\nBMP=/PROGRAMS/ANIMAGE.BIN|/PATTERN.BMP,15\nJPEG=/PROGRAMS/ANIMAGE.BIN|/PATTERN.JPG,15\n')
        manifest['/SETTINGS/GAMES.INI']=str(cfg)
        # Leave space for both 640x400 BMP exports and the PNG round trips.
        disk.write_bytes(builder['build_image'](size_mib=40,manifest=manifest)[0])


def check(art,disk):
    d=h['Desktop'](art)
    def click(x,y): d.click(50+x,74+y)
    def menu(group,row):
        pos=[10,52,92,177][group]; click(pos,9); click(pos,27+18*row)
    def paint_xy(x,y): return 53+x,148+y
    def color_wait(x,y,color):
        d.move(730,504)
        d.wait(f'pixel {x},{y} = {color}',lambda f:h['pixels'](f,[paint_xy(x,y)])[0]==color)
    def dialog_pixel(x,y,color,label):
        d.move(750,540)
        d.wait(label,lambda frame:h['pixels'](frame,[(200+x,194+y)])[0]==color)
    def dialog_click(x,y):
        d.click(200+x,194+y)
    def color_dialog():
        click(117,58)
        dialog_pixel(15,10,(255,0,0),'native ColorDialog hue strip')
    def save(name):
        menu(0,3); d.key('delete')
        for ch in '/'+name.lower(): d.key({'/':'slash','.':'dot'}.get(ch,ch))
        d.key('ret')
        return saved_file(name)
    def saved_file(name):
        stop=time.monotonic()+15
        while time.monotonic()<stop:
            try:
                data=fat(disk.read_bytes()).read('/'+name)
                with Image.open(BytesIO(data)) as im: result=im.convert('RGB')
                if name.endswith('.BMP'): check_bmp(data,result)
                return result
            except (OSError,ValueError,Fat32Error): time.sleep(.1)
        raise AssertionError('Missing or invalid '+name)
    d.click(170,92); d.click(170,92); d.move(710,540)
    with Image.open(Path(__file__).with_name('fixtures')/'animage-panel-buttons.png') as im:
        reference=im.convert('RGB').crop((0,0,410,20)).tobytes()
    def toolbar(f):
        return all(f[3*((97+y)*1024+52):3*((97+y)*1024+462)]==reference[1230*y:1230*(y+1)]
                   for y in range(20))
    d.wait('stock ANIMAGE toolbar',toolbar)
    white=(255,255,255); black=(0,0,0); red=(255,0,0)
    def crop(frame,x,y,w,h):
        return b''.join(frame[i:i+3*w] for i in (3*((y+j)*1024+x) for j in range(h)))
    def cursor(path,x,y,bg):
        # Match all pixels against the original 4-bit CUR and its AND mask.
        cur=path.read_bytes()
        left=x-int.from_bytes(cur[10:12],'little')
        top=y-int.from_bytes(cur[12:14],'little')
        expected=bytearray()
        for row in reversed(range(32)):
            for col in range(32):
                pair=cur[126+16*row+col//2]
                index=pair&15 if col%2 else pair>>4
                transparent=cur[638+4*row+col//8]&(128>>(col%8))
                expected.extend(bg if transparent else cur[62+index*4:65+index*4][::-1])
        d.move(x,y)
        d.wait(path.name+' shape and hotspot',lambda f:crop(f,left,top,32,32)==expected)
    font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    def coords(x,y):
        def glyphs(n):
            return b''.join(bytes(black if i<5 and font[ord(c)*9+j]&(1<<i) else white)
                            for j in range(9) for c in str(n) for i in range(6))
        gx,gy=glyphs(x),glyphs(y)
        d.wait(f'hover {x},{y}',lambda f:crop(f,569,105,6*len(str(x)),9)==gx and
                                         crop(f,569,127,6*len(str(y)),9)==gy)
    for tool,name in enumerate(('pencil','brush','spray','lastik','flood_fill','pipette','other')):
        if tool: click(10+22*tool,32)
        cursor(root/'user/animage/cursors'/(name+'.cur'),*paint_xy(240,130),white)
    coords(240,130)
    cursor(root/'kernel/desktop/assets/arrow.cur',494,100,(213,205,203))
    click(10,32)
    d.key('2'); d.move(*paint_xy(240,130)); coords(120,65)
    d.key('1'); coords(240,130)
    d.click(*paint_xy(12,10)); color_wait(12,10,black)
    menu(1,0); color_wait(12,10,white)
    menu(1,1); color_wait(12,10,black)
    color_dialog()
    dialog_pixel(313,15,black,'starts with the editor ink')
    dialog_click(15,10)
    dialog_pixel(313,15,red,'hue selection')
    dialog_click(40,10)
    dialog_pixel(313,15,black,'dark edge of the tone palette')
    dialog_click(320,40)
    dialog_pixel(313,15,red,'red channel slider')
    dialog_click(330,289)
    click(3+7*22+7,32)
    d.move(*paint_xy(23,21))
    h['runtime']['monitor'](art,'mouse_button 1'); time.sleep(.25)
    d.move(*paint_xy(40,33)); time.sleep(.2)
    h['runtime']['monitor'](art,'mouse_button 0'); time.sleep(.25)
    color_wait(31,21,red); color_wait(31,25,white)
    click(3+4*22+7,32); d.click(*paint_xy(31,25)); color_wait(31,25,red)
    mixed=(26,96,189)
    color_dialog()
    dialog_click(368,18)
    d.key('delete')
    for c in '1a60bd': d.key(c)
    dialog_pixel(313,15,mixed,'numeric RGB editing')
    d.key('ret')
    color_dialog()
    dialog_pixel(313,15,mixed,'approved color returned to the editor')
    dialog_click(408,54)
    dialog_pixel(313,15,red,'previous approved color in history')
    d.key('esc')
    click(3+22+7,32)
    d.click(*paint_xy(71,40))
    color_wait(72,40,mixed); color_wait(71,40,white)
    menu(1,6); menu(1,2); menu(1,5); color_wait(31,25,white)
    menu(1,3); color_wait(31,25,red)
    bmp=save('DRAWN.BMP'); png=save('DRAWN.PNG')
    assert bmp.size==png.size==(640,400) and bmp.tobytes()==png.tobytes()
    assert bmp.getpixel((31,25))==red and bmp.getpixel((12,10))==black

    # Verify the full scaled preview against the independently decoded BMP.
    d.click(32, 754)
    d.click(100, 492)
    d.click(300, 544)
    d.click(568, 406)
    d.move(850, 640)
    width, height = 368, 230
    expected = bytes(channel for y in range(height) for x in range(width)
                     for channel in bmp.getpixel((x * 640 // width, y * 400 // height)))

    def preview(frame):
        x, y = 456, 401
        return all(frame[3 * ((y + row) * 1024 + x):3 * ((y + row) * 1024 + x + width)]
                   == expected[3 * row * width:3 * (row + 1) * width] for row in range(height))

    d.wait('Clipboard Viewer image preview', preview)
    d.key('tab')
    prefix = '1C B8 0B 00 01 00 00 00'
    glyphs = h['runtime']['glyph_line'](prefix, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
    stride = len(prefix) * 8 * 3
    start = 3 * (411 * 1024 + 344)
    d.wait('image hex fallback', lambda f: all(f[start + row * 3072:start + row * 3072 + stride]
                                               == glyphs[row * stride:(row + 1) * stride] for row in range(16)))
    d.key('tab')
    d.wait('back to image preview', preview)
    d.key('esc')
    d.key('esc')
    d.wait('return to ANIMAGE', toolbar)
    def pick(name):
        menu(0,1)
        d.wait('Files picker for '+name,lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
        index=next(i for i,e in enumerate(fat(disk.read_bytes(),long_names=True).root()) if e.name==name)
        for _ in range(index//11): d.key('right')
        for _ in range(index%11): d.key('down')
        d.key('ret')
    # A decode error after reading image data must preserve the edited canvas.
    pick('BAD.PNG')
    color_wait(31,25,red)
    after=save('AFTER.BMP'); assert after.tobytes()==bmp.tobytes()
    menu(0,0); d.key('delete'); d.key('3'); d.key('2'); d.key('tab'); d.key('delete')
    d.key('2');d.key('4');d.key('ret')
    fresh=save('SMALL.BMP'); assert fresh.size==(32,24) and fresh.getextrema()==((255,255),)*3
    for count in (2,16,256):
        pick(f'S{count}.BMP')
        expected=swatches(count)
        color_wait(22,8,expected.getpixel((22,8)))
        assert save(f'C{count}.BMP').tobytes()==expected.tobytes()
    # XBM draws set bits in black, opposite Pillow's mode 1 convention.
    mono=source().convert('1').convert('L').point(lambda x:255-x).convert('RGB')
    for name,expected in [('ANIM.GIF',swatches(16)),('MONO.XBM',mono),
                          ('GIMP.XCF',Image.merge('RGB',source().split()[::-1])),('LZW.TIF',source())]:
        original=fat(disk.read_bytes()).read('/'+name)
        pick(name)
        color_wait(22,8,expected.getpixel((22,8)))
        if name=='ANIM.GIF':
            pick('BROKEN.GIF')
            color_wait(22,8,expected.getpixel((22,8)))
        d.key('f2'); d.key('ret')
        result=saved_file(name.split('.')[0]+'.PNG')
        assert result.size==expected.size and result.tobytes()==expected.tobytes(),name
        assert fat(disk.read_bytes()).read('/'+name)==original
    pick(LONG_PNG)
    color_wait(22,18,source().getpixel((22,18)))
    assert save('FROMPATH.BMP').tobytes()==source().tobytes()
    menu(0,4)
    d.click(32,754); d.click(100,596)
    for n,ext in enumerate(('PNG','BMP','JPEG')):
        d.key('home')
        for _ in range(n): d.key('right')
        d.key('ret'); d.move(732,550)
        expected=source()
        if ext=='JPEG':
            encoded=fat(disk.read_bytes()).read('/PATTERN.JPG')
            with Image.open(BytesIO(encoded)) as image: expected=image.convert('RGB')
        color_wait(22,18,expected.getpixel((22,18)))
        result=save('FROM'+ext+'.BMP')
        assert result.size==expected.size and result.tobytes()==expected.tobytes()
        menu(0,4)
    print('PASS: ANIMAGE stock toolbar, CUR tools, zoomed coordinates, pencil, undo/redo, palette, rectangle, fill, full-image clipboard, '
          'Clipboard Viewer pixel preview, 1/4/8/24-bit BMP and PNG export, editable New dimensions and independent BMP, PNG, JPEG, GIF, TIFF, XBM and XCF imports')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path);p.add_argument('disk',type=Path,nargs='?');p.add_argument('--prepare',action='store_true')
    args=p.parse_args()
    if args.prepare: prepare(args.path)
    else: check(args.path,args.disk)

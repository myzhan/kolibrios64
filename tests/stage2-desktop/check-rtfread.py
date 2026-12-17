#!/usr/bin/env python3
"""Compare native RTF glyphs with independent decoding of the original BGI file."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
from PIL import Image

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']


LONG_RTF='Document '+('я'*120)+'.rtf'


def prepare(disk):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    entries = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        valid, bad = Path(tmp)/'test.rtf', Path(tmp)/'bad.rtf'
        valid.write_bytes(br"{\rtf1\ansi\ansicpg1251{\colortbl;\red255\green0\blue0;}"
                          br"{\*\unknown\bin4 {}}x}\fs25\cf1 A\par \'c0\par \u1040?\par "
                          br"{\qr A\par}\cf0 " + br"hello world\par " * 80 + b"}")
        bad.write_bytes(br"{\rtf1{\pict\bin99999 x}")
        blue=Path(tmp)/'blue.rtf'
        blue.write_bytes(valid.read_bytes().replace(br'\red255\green0\blue0',br'\red0\green0\blue255'))
        entries.update({'/TEST.RTF':valid,'/'+LONG_RTF:blue,'/BAD.RTF':bad})
        disk.write_bytes(builder['build_image'](manifest=entries)[0])


def character(code):
    font=(ROOT/'user/rtfread/litt.chr').read_bytes()
    header=int.from_bytes(font[font.index(0x1a)+1:font.index(0x1a)+3],'little')
    n=int.from_bytes(font[header+1:header+3],'little')
    first=font[header+4]
    table=header+16
    data=header+int.from_bytes(font[header+5:header+7],'little')
    index=code-first
    a=data+int.from_bytes(font[table+2*index:table+2*index+2],'little')
    b=data+int.from_bytes(font[table+2*index+2:table+2*index+4],'little') if index+1<n else len(font)
    result=set()
    x=y=0
    for i in range(a,b,2):
        bx,by=font[i:i+2]
        if not (bx|by)&128:
            break
        tx=(bx & 63)-(bx & 64)
        ty=(by & 64)-(by & 63)
        if bx & by & 128:
            dx,dy=abs(x-tx),-abs(y-ty)
            sx,sy=1 if x<tx else -1,1 if y<ty else -1
            err=dx+dy
            while True:
                result.add((x,y))
                if (x,y)==(tx,ty):
                    break
                twice=err*2
                if twice>=dy:
                    err+=dy
                    x+=sx
                if twice<=dx:
                    err+=dx
                    y+=sy
        x,y=tx,ty
    return result


def check(art):
    d=h['Desktop'](art)
    d.click(32,754)
    d.click(96,571)
    d.click(300,701)
    d.move(715,420)
    def colored(f,ink=(255,0,0)):
        im=Image.frombytes('RGB',(1024,768),f).crop((10,150,582,210))
        return {(x+10,y+150) for y in range(60) for x in range(572) if im.getpixel((x,y))==ink}
    def enter(name):
        d.key('o')
        for ch in name:
            d.key({'.':'dot','/':'slash'}.get(ch,ch))
        d.key('ret')
    enter('/test.rtf')
    a=character(ord('A'))
    russian=character(0x80)
    def at(points,x,y):
        return {(x+px,y+py) for px,py in points}
    expected=at(a,25,159)|at(russian,25,170)|at(russian,25,181)
    d.wait('BGI Latin, CP1251 and Unicode strokes',lambda f:
           {(x,y) for x,y in colored(f) if x<100 and y<189}==expected)
    d.key('a')
    d.wait('right alignment can be disabled',lambda f:at(a,25,192).issubset(colored(f)))
    d.key('c')
    d.wait('disable document colors',lambda f:not colored(f))
    d.key('c')
    d.key('equal')
    d.wait('zoom reflows the glyphs',lambda f:bool(colored(f)) and not expected.issubset(colored(f)))
    d.key('end')
    d.wait('scroll to final paragraphs',lambda f:not colored(f))
    d.key('home')
    d.wait('scroll back to heading',lambda f:bool(colored(f)))
    d.key('h')
    def help_page(f):
        im=Image.frombytes('RGB',(1024,768),f).crop((20,150,579,531))
        return sum(n for n,c in im.getcolors(1<<16) if c==(0,128,0))>10
    d.wait('embedded original formatted help',help_page)
    d.key('h')
    d.wait('return from help to document',lambda f:bool(colored(f)))
    # Open through the File menu and choose a blue heading in the separate
    # Files process. Exercise cancellation first, then the long path over the dialog pipe.
    def picker():
        d.click(28,135)
        d.click(34,151)
        d.wait('file chooser',lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
    picker()
    d.key('esc')
    d.wait('cancel preserves document',lambda f:bool(colored(f)))
    picker()
    fat=runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    entries=fat((art/'disk.img').read_bytes(),long_names=True).root()
    index=next(i for i,e in enumerate(entries) if e.name==LONG_RTF)
    for _ in range(index//11):
        d.key('right')
    for _ in range(index%11):
        d.key('down')
    d.key('ret')
    d.move(715,420)
    d.wait('choosing an RTF file closes the picker',lambda f:
           h['pixels'](f,[(322,347)])!=((24,37,50),) and bool(colored(f,(0,0,255))))
    enter('/bad.rtf')
    rt=h['runtime']
    label='Invalid document or RTF reader limit exceeded'
    expected_text=rt['glyph_line'](label,bytes.fromhex('303030'),bytes.fromhex('f0f0f0'))
    width=8*len(label)*3
    begin=3*((100+24+26+8)*1024+25)
    d.wait('truncated binary destination rejected',lambda f:all(
        f[begin+y*3072:begin+y*3072+width]==expected_text[y*width:(y+1)*width] for y in range(16)))
    print('PASS: stock BGI strokes, ANSI/Unicode, groups, color, alignment, zoom, scroll, help, malformed binary')


if __name__ == '__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('path',type=Path)
    ap.add_argument('--prepare',action='store_true')
    args=ap.parse_args()
    (prepare if args.prepare else check)(args.path)

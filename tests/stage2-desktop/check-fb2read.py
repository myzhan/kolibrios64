#!/usr/bin/env python3
"""Compare native FB2 rendering with the stock Tahoma KF and exercise reader navigation."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import struct
import tempfile
from PIL import Image

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT=h['ROOT']


LONG_BOOK='Cyrillic '+('я'*120)+'.fb2'


def prepare(disk,configured):
    builder=runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        def add(name,data):
            f=Path(tmp)/name
            f.write_bytes(data)
            manifest['/'+name]=f
        if configured:
            from kf_fixture import packed_kf
            add('CUSTOM.KF',packed_kf(omit=18))
            # A fallback to the default font must not pass this case.
            invalid=Path(tmp)/'invalid'
            invalid.write_bytes(b'bad font')
            manifest['/SYS/FONTS/TAHOMA.KF']=invalid
            ini=Path(tmp)/'configured.ini'
            ini.write_bytes(b'[Paths]\r\nfont=/CUSTOM.KF\r\nhistory=/SYS/SETTINGS/READER.DAT\r\n[Colors]\r\n'
                            b'back=232, 208, 180\r\ntext=33,12,5\r\nitalic=71,72,73\r\n'
                            b'link=28,128,155\r\nvisited=73,19,126\r\n')
            manifest['/SYS/SETTINGS/FB2READ.INI']=ini
        add('BOOK.FB2',('''<?xml version="1.0" encoding="UTF-8"?>
<FictionBook xmlns="http://www.gribuser.ru/xml/fictionbook/2.0">
<description><title-info><book-title>Metadata only</book-title></title-info></description>
<body><section><p>A</p><p><emphasis>А</emphasis></p><p>&#x410;</p><p><a l:href="#note">Note</a></p>
<title><p>First chapter</p></title>'''+
        '<p>Each paragraph contains a separate line.</p>'*34+
        '''</section><section id="note"><title><p>Second chapter</p></title><p>Find needle here.</p>'''+
        '<p>This is a subsequent paragraph.</p>'*26+
        '''<p>needle again</p></section></body><binary id="ignored">QkFTRTY0</binary></FictionBook>''').encode())
        add('CYR.FB2','<?xml version="1.0" encoding="windows-1251"?><FictionBook><body><p>А</p></body></FictionBook>'.encode('cp1251'))
        manifest['/'+LONG_BOOK]=manifest['/CYR.FB2']
        add('BAD.FB2',b'<FictionBook><body><p>Broken</section></body></FictionBook>')
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def glyph(code,size):
    k=(ROOT/'user/fb2read/tahoma.kf').read_bytes()
    off=156+struct.unpack_from('<I',k,(size-8)*4)[0]
    length=struct.unpack_from('<I',k,off)[0]
    width,height=k[off+length-2:off+length]
    stride=(length-6)//256
    data=int.from_bytes(k[off+4+code*stride:off+4+(code+1)*stride],'little')
    solid={(i%width,i//width) for i in range(width*height) if data>>i&1}
    smooth=set()
    for x in range(width-1):
        for y in range(height-1):
            a,b,c,d=(x,y),(x+1,y),(x,y+1),(x+1,y+1)
            if a in solid and d in solid and b not in solid and c not in solid:
                smooth.update([b,c])
            if b in solid and c in solid and a not in solid and d not in solid:
                smooth.update([a,d])
    return width,height,solid,smooth


def check(art,configured):
    d=h['Desktop'](art)
    fat=runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    names=[e.name for e in fat((art/'disk.img').read_bytes(),long_names=True).root()]
    def choose(name):
        d.wait('native file picker',lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
        idx=names.index(name)
        for _ in range(idx//11):
            d.key('right')
        for _ in range(idx%11):
            d.key('down')
        d.key('ret')
        d.move(925,480)
    def launch():
        d.click(102,160)
        d.click(102,160)
        choose('BOOK.FB2')
    launch()
    history='/SYS/SETTINGS/'+('READER.DAT' if configured else 'FB2_HIST.DAT')
    def records():
        fs=fat((art/'disk.img').read_bytes(),long_names=True)
        raw=fs.read(history)
        assert len(raw)%608==0
        return [struct.unpack_from('<4s6I2H',raw,i) for i in range(0,len(raw),608)]
    day=(232,208,180) if configured else (240,240,199)
    text=(33,12,5) if configured else (0,0,0)
    italic=(71,72,73) if configured else (80,80,80)
    link=(28,128,155) if configured else (0,0,255)
    visited=(73,19,126) if configured else (128,0,128)
    def match(f,x,y,code,size,ink=text,bg=day):
        w,ht,solid,smooth=glyph(code,size)
        mix=tuple((b*7+c*2)//9 for b,c in zip(bg,ink))
        region=Image.frombytes('RGB',(1024,768),f).crop((x,y,x+w,y+ht))
        return all(region.getpixel((i,j))==(ink if (i,j) in solid else mix if (i,j) in smooth else bg)
                   for j in range(ht) for i in range(w))
    x,y=241,109
    line_h=glyph(65,16)[1]+8
    first=lambda f:match(f,x,y,65,16)
    d.wait('stock Tahoma AA glyph and CP1251 mapping',lambda f:first(f) and
           match(f,x,y+line_h,192,16,italic) and match(f,x,y+2*line_h,192,16))
    d.wait('unvisited link colour',lambda f:link in h['pixels'](
        f,[(x+px,y+line_h*3+py) for px,py in glyph(ord('N'),16)[2]]))
    d.click(x+3,y+line_h*3+4)
    d.move(925,480)
    d.wait('internal note follows the forward id',lambda f:not first(f))
    def document(f):
        return Image.frombytes('RGB',(1024,768),f).crop((211,109,799,661)).tobytes()
    chapter=d.wait('capture chapter',lambda f:document(f))
    # Both title-bar close and Escape must persist a valid reading state.
    d.click(820,44)
    d.move(925,480)
    d.wait('reader closed',lambda f:document(f)!=chapter)
    saved,=records()
    book=fat((art/'disk.img').read_bytes()).read('/BOOK.FB2')
    assert saved[:3]==(b'FBH1',len(book),sum(book)) and saved[4]>0 and saved[7:]==(1,0),saved
    launch()
    d.wait('reopen at the note',lambda f:document(f)==chapter)
    d.key('left')
    d.wait('back restores visited link colour',lambda f:first(f) and
           visited in h['pixels'](f,[(x+px,y+line_h*3+py) for px,py in glyph(ord('N'),16)[2]]))
    d.key('esc')
    d.wait('Esc closes reader',lambda f:not first(f))
    saved,=records()
    assert saved[4]==0 and saved[7:]==(0,1),saved
    launch()
    d.wait('reopen at beginning',first)
    d.key('right')
    d.wait('restored forward stack',lambda f:document(f)==chapter)
    d.key('left')
    d.wait('back after reopening',first)
    d.click(192+86,56+18)
    d.key('down')
    d.key('ret')
    d.wait('contents jumps to second chapter',lambda f:not first(f) and h['pixels'](f,[(x,y)])==(day,))
    d.key('left')
    d.wait('back to opening',first)
    d.key('right')
    d.wait('forward to chapter',lambda f:not first(f))
    d.key('home')
    d.key('f')
    for ch in 'needle':
        d.key(ch)
    d.key('ret')
    def highlight(f):
        region=Image.frombytes('RGB',(1024,768),f).crop((193,95,808,711))
        return sum(n for n,c in region.getcolors(1<<16) if c==(229,182,90))
    d.wait('find and highlight search result',highlight)
    d.key('f3')
    d.wait('next search result',highlight)
    d.key('f10')
    d.wait('close search',lambda f:not highlight(f))
    d.key('home')
    d.key('n')
    d.wait('night glyph and anti-alias colours',lambda f:match(f,x,y,65,16,(175,175,175),(0,0,0)))
    larger=20 if configured else 18
    d.key('equal')
    def night_zoom(f):
        return match(f,x,y,65,larger,(175,175,175),(0,0,0))
    d.wait('zoom skips unavailable sizes',night_zoom)
    d.key('esc')
    d.wait('reader exits in night mode',lambda f:not night_zoom(f))
    launch()
    d.wait('restored zoom and night theme',night_zoom)
    d.key('n')
    d.wait('daytime zoom',lambda f:match(f,x,y,65,larger))
    d.key('minus')
    d.wait('restore original KF size',first)
    d.key('i')
    d.wait('metadata rendered separately',lambda f: all(c==text for c in h['pixels'](f,
           [(211+px,109+py) for px,py in glyph(ord('M'),16)[2]])))
    d.key('esc')
    d.key('o')
    choose(LONG_BOOK)
    d.wait('Windows-1251 declaration',lambda f:match(f,x,y,192,16))
    d.key('o')
    choose('BAD.FB2')
    label='Invalid book or reader limit exceeded'
    pixels=h['runtime']['glyph_line'](label,bytes(text),bytes(day))
    width=len(label)*24
    begin=(109*1024+211)*3
    d.wait('reject crossed XML tags',lambda f:all(f[begin+3072*r:begin+3072*r+width]==pixels[r*width:(r+1)*width] for r in range(16)))
    rows=records()
    assert len(rows)==2 and rows[0][:3]==saved[:3] and rows[1][1]!=len(book),rows
    print('PASS: FB2 persistent reading position, visited links, both stacks, KF font, XML, metadata, Unicode/CP1251, chooser, contents, history, search, zoom, themes and malformed tags')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('path',type=Path)
    p.add_argument('--prepare',action='store_true')
    p.add_argument('--configured',action='store_true')
    a=p.parse_args()
    (prepare if a.prepare else check)(a.path,a.configured)

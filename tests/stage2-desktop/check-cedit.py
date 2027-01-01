#!/usr/bin/env python3
"""Open DocPack's full upstream manual, edit across CEdit tabs and inspect FAT32."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
import time

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
Fat32 = runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
FONT = (h['ROOT']/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
KEYS = {'-':'minus','/':'slash','.':'dot',' ':'spc','!':'shift-1'}


LONG_DOC = 'longdocumentname' + 'я' * 120 + '.txt'
WINDOWS = 'Привет, Ёж\r\nбета\r\n'
AMBIGUOUS = 'мама'.encode('cp1251')
BOM_SOURCE = b'\xef\xbb\xbf'+'First line\r\nПример\r\n'.encode()
# After the edit, CR and LF at the second line break straddle 4 KiB.
LONG_SOURCE = b'\xef\xbb\xbfFirst line\r\n' + b'x'*4079 + '\r\U0001f642\n中文'.encode()


def prepare(disk):
    builder=runpy.run_path(str(h['ROOT']/'tools/build-fat32-image.py'))
    manifest=fixture_manifest(builder, h['ROOT']/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        doc=Path(tmp)/'bom.txt'
        doc.write_bytes(BOM_SOURCE)
        oem=Path(tmp)/'oem.txt'
        oem.write_bytes('Текст\r\n'.encode('cp866'))
        long_source=Path(tmp)/'long.txt'
        long_source.write_bytes(LONG_SOURCE)
        win=Path(tmp)/'win.txt'
        win.write_bytes(WINDOWS.encode('cp1251'))
        ambiguous=Path(tmp)/'amb.txt'
        ambiguous.write_bytes(AMBIGUOUS)
        fixtures={'/BOM.TXT':doc,'/OEM.TXT':oem,'/'+LONG_DOC:long_source,
                  '/WIN.TXT':win,'/AMB.TXT':ambiguous}
        image,_=builder['build_image'](manifest={**manifest,**{k:str(v) for k,v in fixtures.items()}},
                                       writable_paths=('/SETTINGS/SYSTEM.INI',*fixtures))
        disk.write_bytes(image)


def check(art,disk):
    d = h['Desktop'](art)
    def typed(text):
        for ch in text:
            d.key(KEYS.get(ch,ch))
    def text(frame, x, y, string, ink='000000', bg='eaeaea'):
        expected=h['runtime']['glyph_line'](string,bytes.fromhex(ink),bytes.fromhex(bg))
        n=len(string)*24
        pos=3*(1024*y+x)
        return all(frame[pos+r*3072:pos+r*3072+n]==expected[r*n:(r+1)*n] for r in range(12 if string == "System functions" else 16))
    def doc_text(frame, x, y, string, ink='cfd0d1', bg='1f2227'):
        return all(h['pixels'](frame,[(x+i*8+c,y+r)])[0] == tuple(bytes.fromhex(ink if FONT[ord(ch)*16+r]&(1<<c) else bg))
                   for i,ch in enumerate(string) for r in range(16) for c in range(8))
    def status(line, col=None):
        d.wait('line '+str(line), lambda f:text(f,199,648,str(line)) and
               (col is None or text(f,325,648,str(col))))
    def prompt(value):
        d.wait(value,lambda f:text(f,159,88+545-51,value))
    def tab_x(*previous,arrows=False):
        return 158+30*arrows+sum((min(len(s),30)+5)*8 for s in previous)
    def tab(name,*previous,arrows=False):
        x=tab_x(*previous,arrows=arrows)
        d.wait('tab '+name,lambda f:text(f,x,150,name,'000000','ffffff'))
    def press(button):
        h['runtime']['monitor'](art,f'mouse_button {button}')
        try:
            time.sleep(.075)
        finally:
            h['runtime']['monitor'](art,'mouse_button 0')
        time.sleep(.075)
    def open_picker(filename):
        d.key('ctrl-o')
        d.wait('Open file picker',lambda f:any(h['runtime']['caption_at'](f,'Open file',x,y)
               for x,y in ((200,204),(328,324),(328,320))))
        volume=Fat32(disk.read_bytes(),long_names=True)
        index=next(i for i,entry in enumerate(volume.root()) if entry.name==filename)
        for _ in range(index//11):
            d.key('right')
        for _ in range(index%11):
            d.key('down')
        d.key('ret')
    def choose_format(row, label, codec, eol):
        d.click(304,98)
        d.wait(label,lambda f:text(f,296,113+20*row,label))
        d.click(317,120+20*row)
        d.wait(codec+' '+eol,lambda f:text(f,612,648,codec) and text(f,705,648,eol))
    def save_exact(path, expected):
        d.key('ctrl-s')
        d.wait('Saved '+path,lambda f:text(f,374,648,'Saved'))
        assert Fat32(disk.read_bytes(),long_names=True).read(path)==expected
    d.click(990,95)
    d.click(990,95)
    width=412
    ox=(1024-width)//2
    oy=(768-300-24)//2+24
    d.wait('DocPack English system functions',lambda f:text(f,ox+226+12,oy+34+36+4,'System functions','000000','fafafa'))
    d.key('s')
    tab('SYSFUNCS.TXT')
    raw = (h['ROOT']/'user/docpack/sysfuncs.txt').read_bytes()
    lines = raw.decode('cp866').split('\n')
    status(1,1)
    d.wait('actual manual body',lambda f:doc_text(f,199,171+18*7,'SYSTEM FUNCTIONS'))
    # A DocPack snapshot has a caption but no writable source path.
    d.key('ctrl-s')
    prompt('Save as')
    d.key('esc')
    # Colour toolbar pixels against the imported, original sprite sheet.
    sheet = (h['ROOT']/'user/cedit/toolbar.bgr').read_bytes()
    samples=[(1,2),(6,8),(12,10),(16,14)]
    d.wait('original Open toolbar art',lambda f:all(h['pixels'](f,[(150+37+4+x,88+30+y)])[0]==
        tuple(sheet[(18*18+18*y+x)*3:(18*18+18*y+x)*3+3][::-1]) for x,y in samples))
    # The stock manual exceeds the old 80 KiB per-tab undo history.
    assert len(raw) > 80*1024
    d.key('ctrl-a')
    d.key('ctrl-x')
    d.key('ctrl-end')
    status(1,1)
    d.key('ctrl-v')
    d.key('ctrl-end')
    status(len(lines))
    d.key('ctrl-z')
    status(1,1)
    d.key('ctrl-z')
    d.key('ctrl-end')
    status(len(lines))
    d.key('ctrl-g')
    prompt('Go to line')
    typed('1500')
    d.key('ret')
    status(1500,1)
    d.key('ctrl-home')
    # A 25-row viewport scrolls by a full page. Ctrl moves to the
    # visible edge, leaving the viewport and preferred column intact.
    for key, line in [('pgdn',26),('ctrl-pgdn',50),('ctrl-pgup',26),('pgup',1)]:
        d.key(key)
        status(line,1)
    d.key('ctrl-f')
    prompt('Find')
    typed('eax')
    d.key('ret')
    first=next(i+1 for i,line in enumerate(lines) if 'eax' in line.lower())
    status(first)
    d.key('f3')
    d.key('ctrl-n')
    tab('Untitled','SYSFUNCS.TXT')
    typed('alpha')
    for _ in range(3):
        d.key('ctrl-z')
    status(1,3)
    for _ in range(3):
        d.key('ctrl-y')
    status(1,6)
    d.key('ret')
    typed('beta')
    d.key('ctrl-a')
    d.key('ctrl-c')
    d.key('ctrl-u')
    d.key('ctrl-z')
    d.key('ctrl-y')
    d.key('ctrl-end')
    d.key('ret')
    d.key('ctrl-v')
    d.key('ctrl-s')
    prompt('Save as')
    typed('/edited.txt')
    d.key('ret')
    tab('edited.txt','SYSFUNCS.TXT')
    expected=b'ALPHA\nBETA\nalpha\nbeta'
    assert Fat32(disk.read_bytes()).read('/EDITED.TXT')==expected
    d.key('ctrl-tab')
    tab('SYSFUNCS.TXT')
    d.key('ctrl-tab')
    # Default search folds case. The first match after EOF is BETA.
    d.key('ctrl-f')
    prompt('Find')
    typed('beta')
    d.wait('live folded-case preview', lambda f:
           doc_text(f,199,171+18,'BETA','302f2e','e0ddd8') and
           doc_text(f,199,171+54,'beta','302f2e','dad7d2'))
    d.key('ret')
    status(2,5)
    d.wait('other search result',lambda f:doc_text(f,199,171+54,'beta','302f2e','e0ddd8'))
    d.key('ctrl-f')
    prompt('Find')
    typed('beta')
    d.key('tab')
    prompt('Replace with')
    typed('gamma')
    d.key('tab')
    prompt('Go to line')
    d.key('shift-tab')
    prompt('Replace with')
    d.key('f6')
    d.wait('backwards',lambda f:text(f,150+237,88+545-51,'F6 [x] Back'))
    d.key('f3')
    status(4,5)
    d.key('shift-f3')
    status(2,5)
    d.click(150+254,88+545-43)
    d.wait('forward',lambda f:text(f,150+237,88+545-51,'F6 [ ] Back'))
    d.key('esc')
    d.key('ctrl-h')
    prompt('Find text to replace')
    d.key('f4')
    d.wait('match case',lambda f:text(f,150+337,88+545-51,'F4 [x] Case'))
    typed('beta')
    d.key('ret')
    prompt('Replace with')
    typed('gamma')
    d.key('ret')
    d.key('ctrl-s')
    assert Fat32(disk.read_bytes()).read('/EDITED.TXT')==expected[:-4]+b'gamma'
    d.key('ctrl-w')
    tab('SYSFUNCS.TXT')
    d.key('ctrl-w')
    d.wait('DocPack remains open',lambda f:text(f,ox+226+12,oy+34+36+4,'System functions','000000','fafafa'))
    d.click(32,754)
    d.click(100,699)
    typed('docpack -q s')
    d.key('ret')
    def quark_line(f,row,part):
        return text(f,155,113+row*18,part,'171501','fcf0da')
    d.wait('Quark receives first manual chunk',lambda f:quark_line(f,7,'SYSTEM FUNCTIONS'))
    d.key('ctrl-end')
    d.wait('Quark receives final manual chunk',lambda f:any(
        quark_line(f,row,'  * 32 = 0x20 = too many processes') for row in (26,27)))
    d.key('esc')
    d.wait('DocPack after Quark',lambda f:text(f,ox+226+12,oy+34+36+4,'System functions','000000','fafafa'))
    d.key('i')
    tab('INI.TXT')
    d.click(32,754)
    d.click(100,699)
    typed('cedit /bom.txt')
    d.key('ret')
    tab('bom.txt')
    d.key('down')
    status(2,1)
    d.wait('UTF-8 BOM hidden in first column',lambda f:doc_text(f,199,171,'First line'))
    d.key('ctrl-home')
    d.key('end')
    typed('!')
    d.key('ctrl-s')
    assert Fat32(disk.read_bytes()).read('/BOM.TXT')==BOM_SOURCE.replace(b'line',b'line!')
    choose_format(5,'Save: CP866','CP866','CRLF')
    save_exact('/BOM.TXT','First line!\r\nПример\r\n'.encode('cp866'))
    d.key('ctrl-z')
    d.wait('undo codec',lambda f:text(f,612,648,'UTF-8 BOM'))
    save_exact('/BOM.TXT',BOM_SOURCE.replace(b'line',b'line!'))
    # Use different processes so only the system clipboard carries the codec.
    d.key('ctrl-a')
    d.key('ctrl-c')
    d.click(32,754)
    d.click(100,699)
    typed('cedit /oem.txt')
    d.key('ret')
    tab('oem.txt')
    d.key('ctrl-a')
    d.key('ctrl-v')
    d.key('ctrl-s')
    oem='First line!\r\nПример\r\n'
    assert Fat32(disk.read_bytes()).read('/OEM.TXT')==oem.encode('cp866')
    choose_format(3,'Save: UTF-8 BOM','UTF-8 BOM','CRLF')
    choose_format(2,'Line endings: CR','UTF-8 BOM','CR')
    save_exact('/OEM.TXT',oem.replace('\r\n','\r').encode('utf-8-sig'))
    d.key('ctrl-z')
    d.key('ctrl-z')
    d.wait('undo EOL and codec',lambda f:text(f,612,648,'CP866') and text(f,705,648,'CRLF'))
    save_exact('/OEM.TXT',oem.encode('cp866'))
    d.key('ctrl-a')
    d.key('ctrl-c')
    d.key('ctrl-n')
    tab('Untitled','oem.txt')
    d.key('ctrl-v')
    d.key('ctrl-s')
    prompt('Save as')
    typed('/utf.txt')
    d.key('ret')
    tab('utf.txt','oem.txt')
    assert Fat32(disk.read_bytes()).read('/UTF.TXT')==oem.replace('\r\n','\n').encode('utf-8')
    open_picker(LONG_DOC)
    tab('longdocumentname','oem.txt','utf.txt')
    d.wait('Unicode title ellipsis after 27 cells',lambda f:
           text(f,tab_x('oem.txt','utf.txt')+27*8,150,'...','000000','ffffff'))
    d.key('ctrl-home')
    d.key('end')
    typed('!')
    expected=(b'\xef\xbb\xbfFirst line!\r\n'+b'x'*4079+'\r\n\U0001f642\r\n中文'.encode())
    assert expected[4095:4097]==b'\r\n'
    save_exact('/'+LONG_DOC,expected)
    choose_format(5,'Save: CP866','CP866','CRLF')
    d.key('ctrl-s')
    d.wait('unrepresentable text',lambda f:text(f,374,648,'Cannot encode all characters.'))
    assert Fat32(disk.read_bytes(),long_names=True).read('/'+LONG_DOC)==expected
    d.key('ctrl-z')
    d.key('ctrl-w')
    open_picker('WIN.TXT')
    d.wait('CP1251 detected',lambda f:text(f,612,648,'CP1251') and doc_text(f,199,171,'Привет, Ёж'))
    d.key('ctrl-e')
    d.key('ctrl-c')
    d.key('ctrl-u')
    d.key('ctrl-f')
    prompt('Find')
    d.key('ctrl-v')
    d.key('ret')
    d.wait('CP1251 case-insensitive search',lambda f:text(f,374,648,'1/1'))
    d.key('ctrl-end')
    d.key('ctrl-v')
    changed=WINDOWS.replace('Привет','ПРИВЕТ')+'Привет'
    save_exact('/WIN.TXT',changed.encode('cp1251'))
    choose_format(4,'Save: UTF-8','UTF-8','CRLF')
    save_exact('/WIN.TXT',changed.encode('utf8'))
    choose_format(5,'Save: CP866','CP866','CRLF')
    save_exact('/WIN.TXT',changed.encode('cp866'))
    choose_format(6,'Save: CP1251','CP1251','CRLF')
    save_exact('/WIN.TXT',changed.encode('cp1251'))
    d.key('ctrl-w')
    open_picker('AMB.TXT')
    d.wait('ambiguous legacy bytes',lambda f:text(f,612,648,'CP866'))
    choose_format(7,'Read as CP1251','CP1251','LF')
    d.wait('reinterpreted CP1251',lambda f:doc_text(f,199,171,'мама'))
    d.key('ctrl-z')
    d.wait('undo interpretation',lambda f:text(f,612,648,'CP866'))
    d.key('ctrl-y')
    d.wait('redo interpretation',lambda f:text(f,612,648,'CP1251'))
    save_exact('/AMB.TXT',AMBIGUOUS)
    d.key('ctrl-a')
    d.key('ctrl-u')
    save_exact('/AMB.TXT','МАМА'.encode('cp1251'))
    print('PASS: Windows-1251 byte preservation, explicit reader, case, search and transcoding')
    d.key('ctrl-end')
    typed('!')
    # Only a pair of nearby presses on the unused strip creates a document.
    initial=('oem.txt','utf.txt','amb.txt')
    d.move(685,156)
    press(1)
    d.move(700,156)
    press(1)
    status(1,6)
    d.key('ctrl-end')
    press(1)
    d.move(702,157)
    press(1)
    tab('Untitled',*initial)
    # Middle-close an inactive dirty tab and cancel the confirmation.
    d.move(tab_x(*initial[:2])+20,156)
    press(4)
    prompt('Discard changes')
    d.key('n')
    status(1,6)
    save_exact('/AMB.TXT','МАМА!'.encode('cp1251'))
    d.key('ctrl-tab')
    tab('Untitled',*initial)
    d.click(tab_x(*initial[:2])-19,156)   # Close the preceding utf.txt.
    shorter=('oem.txt','amb.txt')
    tab('Untitled',*shorter)
    typed('x')
    d.key('ctrl-n')
    tab('Untitled',*shorter,'Untitled')
    d.key('ctrl-w')
    tab('*Untitled',*shorter)
    status(1,2)
    # Seven titles need 712 pixels. The 622-pixel viewport fits the
    # final six. Scroll without changing the dirty tab or the active tab.
    for _ in range(4):
        d.key('ctrl-n')
    tab('Untitled','amb.txt',*(['Untitled']*4),arrows=True)
    def dirty_after(*titles):
        x=tab_x(*titles,arrows=True)
        d.wait('scrolled dirty label',lambda f:text(f,x,150,'*Untitled','000000','c8c8c8'))
    dirty_after('amb.txt')
    d.click(161,156)
    dirty_after(*shorter)
    d.click(175,156)
    dirty_after('amb.txt')
    d.click(203,156)
    status(1,6)
    d.key('ctrl-tab')
    tab('*Untitled','amb.txt',arrows=True)
    status(1,2)
    # Select the rightmost document and append through the upstream limit.
    for _ in range(4):
        d.key('ctrl-tab')
    for _ in range(25):
        d.key('ctrl-n')
    d.key('ctrl-n')
    d.wait('32 tabs',lambda f:text(f,374,648,'Close a tab before opening another document.'))
    open_picker('AMB.TXT')
    status(1,6)
    typed('!')
    d.key('ctrl-tab')
    open_picker('AMB.TXT')
    status(1,7)
    save_exact('/AMB.TXT','МАМА!!'.encode('cp1251'))
    print('PASS: tab widths, arrows, double-click, middle close, duplicate open, 32 tabs and slot reuse')
    print('PASS: CEdit codec selection, EOL history, non-BMP, 4 KiB split and failed conversion')
    print('PASS: CP866 and UTF-8 clipboard transfers between native editors')
    print('PASS: DocPack menu and full stock syscall manual, source toolbar and glyphs, navigation, search and replace, multiple tabs, clipboard, undo/redo and exact FAT32 edits')


if __name__ == '__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path,nargs='?')
    ap.add_argument('--prepare',action='store_true')
    args=ap.parse_args()
    if args.prepare:
        prepare(args.art)
    else:
        check(args.art,args.disk)

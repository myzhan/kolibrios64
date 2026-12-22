#!/usr/bin/env python3
"""Compile original C-- sources and exercise native callbacks and byte addresses."""
import argparse
import io
import zipfile
import lzma
import os
from pathlib import Path
import runpy
import subprocess
import sys
import socketserver
import struct
import threading
import tempfile
import time
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def compile_app(source, target, *args):
    subprocess.run([sys.executable, '-B', ROOT/'tools/cmm64.py', source, '-o', target, *args],
                   check=True)
    assert target.read_bytes().startswith(b'K64APP01')


def check_translation(work):
    sys.path.insert(0, str(ROOT/'tools'))
    from cmm64 import translate, read_source, iconv_binding
    local=work/'loop.cmm'
    local.write_text('#include "loop.cmm"')
    try:
        read_source(local)
    except ValueError as exc:
        assert 'recursive' in str(exc)
    else:
        raise AssertionError('recursive local source include was accepted')
    (work/'tool.cur').write_bytes(bytes([0,34,255]))
    local.write_text('// dword ignore = FROM "bad";\ndword tip = FROM "tool.cur";')
    assert 'byte tip[]={0,34,255};' in read_source(local)
    for size in ('', 'sizeof(file "tool.cur")'):
        local.write_text(f'byte tip[{size}] = FROM "tool.cur";')
        assert 'byte tip[]={0,34,255};' in read_source(local)
    local.write_text('byte tip[sizeof(file "other.cur")] = FROM "tool.cur";')
    try:
        read_source(local)
    except ValueError as exc:
        assert 'sizeof(file)' in str(exc)
    else:
        raise AssertionError('inconsistent embedded resource was accepted')
    local.write_text('byte outside = FROM "../tool.cur";')
    try:
        read_source(local)
    except ValueError as exc:
        assert 'outside' in str(exc)
    else:
        raise AssertionError('FROM escaped its program directory')
    assert translate('IF (a) && (b) RETURN 10b;') == 'if ((a) && (b)) return 0b10;'
    assert translate('IF (p = next()) && (! q = find(p)) BREAK;') == 'if (((p = next())) && (! (q = find(p)))) break;'
    assert translate('WHILE (p == next()) BREAK;') == 'while (p == next()) break;'
    literal = 'char s[]="IF (a) #x @copy() 10b >< ESBYTE[x]";'
    assert translate('IF (x) a.flags >< b.flags;')=='if (x) CMM_EXCHANGE(a.flags,b.flags);'
    assert translate(literal) == literal
    assert translate('char labels[]="Copy|Ctrl+C\r\n-\nOpen";') == r'char labels[]="Copy|Ctrl+C\n-\nOpen";'
    for probe in ('menu-host','resize-host'):
        subprocess.run([os.environ.get('CLANG','clang'),'-I',ROOT/'tools/cmm64',
                        HERE/'cmm'/(probe+'.c'),'-o',work/probe],check=True)
        subprocess.run([work/probe],check=True)
    assert 'cmm_path_capacity(buf)' in translate('PathShow_data p={0,0,0,8,96,1,0,0,0,#name,#buf,0};')
    for bad in ('PathShow_data p={0,0,0,8,96,1,0,0,0,#name,1234,0};','#include "../lib/missing.h"', '$int 0x40','DSBYTE[a[b]','DSBYTE[p] >< 5;'):
        try:
            translate(bad)
        except ValueError:
            continue
        raise AssertionError('unsupported source was accepted: '+bad)
    # Exercise translation of a real browser module independently of the
    # checked-in assembly. The host CSS adapter takes bounded input spans.
    browser = ROOT/'user/webview'
    sys.path.insert(0, str(browser))
    from css_source import css_source
    for module in ('css-selectors', 'css-background', 'css-flex', 'css-values'):
        (work/(module+'-translated.h')).write_text(css_source(module))
    for probe in ('layout-host', 'values-host'):
        subprocess.run([os.environ.get('CLANG','clang'), '-I', work,
                        HERE/'cmm'/(probe+'.c'), '-o', work/probe], check=True)
        subprocess.run([work/probe], check=True)
    scanner=translate((browser/'tag-scan.cmm').read_text())
    (work/'tag-scan-translated.h').write_text(scanner)
    subprocess.run([os.environ.get('CLANG','clang'),'-I',browser,'-I',work,
                    HERE/'cmm/tag-host.c','-o',work/'tag-host'],check=True)
    subprocess.run([work/'tag-host'],check=True)
    keywords = translate((browser/'keywords.cmm').read_text(),
                         addresses=('_list','p','e'), pointers=('_name','_v'))
    (work/'keywords-translated.h').write_text(keywords)
    colors = translate((browser/'colors.cmm').read_text(), pointers=('_s',))
    (work/'colors-translated.h').write_text(colors)
    hit = translate((browser/'hit.cmm').read_text(), addresses=('records','metrics','f'))
    hit += translate((browser/'form-hit.cmm').read_text(), addresses=('slots','ctrl','f'))
    (work/'hit-translated.h').write_text(hit)
    special = translate((browser/'special.cmm').read_text(), addresses=('bufpos','buf_end'))
    (work/'special-translated.h').write_text(special)
    shortcut = translate((HERE/'cmm/shortcut.cmm').read_text(),
                         addresses=('_path','_data','url_from_file'))
    (work/'shortcut-translated.h').write_text(shortcut)
    probe = work/'probe.c'
    probe.write_text("""
#include <assert.h>
#include "css-background-translated.h"
typedef unsigned long qword;
#include "special-translated.h"
typedef unsigned short word;
#include "hit-translated.h"
#include <stdbool.h>
static addr opened;
static void OpenPage(addr url) { opened=url; }
static bool UrlExtIs(addr path,const char *ext) {
    unsigned n=wv_length((const char *)path);
    return n>=3 && !strcmpi(path+n-3,ext);
}
#define strlen(s) wv_length((const char *)(s))
#include "shortcut-translated.h"
#undef strlen
#define COLOR(s) wv_css_color((const byte *)(s),sizeof(s)-1,0)
int main(void) {
    struct record { word x,glyph; dword y,ink,paper; byte style,flags; word link; };
    struct record cells[2]={{8,0x4e00,10,0,0,0,0,1},{16,'T',10,0,0,0,0,2}};
    byte metrics[64]={8,19};
    metrics[32]=8;
    metrics[33]=16;
    assert(sizeof(struct record)==20);
    assert(frag_at(23,10,(addr)cells,2,(addr)metrics)==1);
    cells[1].link=0;
    assert(frag_at(23,10,(addr)cells,2,(addr)metrics)==1);
    cells[1].x=0xffff;
    assert(frag_at(23,10,(addr)cells,2,(addr)metrics)==0);
    assert(frag_at(24,10,(addr)cells,2,(addr)metrics)==-1);
    cells[0].flags=128+6;
    assert(frag_at(8,12,(addr)cells,2,(addr)metrics)==-1);
    assert(frag_at(8,28,(addr)cells,2,(addr)metrics)==0);
    _Alignas(8) byte slots[6][FC_BYTES]={0};
    for (int i=0;i<6;i++) {
        slots[i][fc_kind]=FC_RADIO;
        slots[i][fc_name]='r';
        slots[i][fc_checked]=1;
        slots[i][fc_width]=20;
        slots[i][fc_height]=22;
        slots[i][fc_y]=30;
    }
    slots[1][fc_disabled]=1;
    slots[2][fc_width]=0;
    slots[3][fc_owner+4]=1;
    slots[4][fc_name+1]='a';
    assert(form_control_at(19,51,(addr)slots,6,30,22)==(addr)slots[5]);
    assert(!form_control_at(19,51,(addr)slots,6,31,22));
    assert(!form_control_at(20,51,(addr)slots,6,30,22));
    assert(!form_control_at(19,52,(addr)slots,6,30,22));
    assert(!form_is_clickable((addr)slots[1]) && form_is_clickable((addr)slots[0]));
    assert(form_radio((addr)slots[0],(addr)slots,6,1)==(addr)slots[5]);
    assert(form_radio((addr)slots[0],(addr)slots,6,-1)==(addr)slots[5]);
    form_radio((addr)slots[0],(addr)slots,6,0);
    for (int i=0;i<6;i++) assert(slots[i][fc_checked]==(i==0 || i==3 || i==4));
    slots[0][fc_name]=slots[5][fc_name]=0;
    form_radio((addr)slots[5],(addr)slots,6,0);
    assert(slots[0][fc_checked] && slots[5][fc_checked]);
    assert(frag_at(8,29,(addr)cells,2,(addr)metrics)==-1);
    char link[]="[InternetShortcut]\\nuRl=http://example/\\nextra";
    assert(!HandleUrlFiles((addr)"test.txt",(addr)link));
    assert(!HandleUrlFiles((addr)"test.url",(addr)"missing"));
    assert(!opened && HandleUrlFiles((addr)"test.URL",(addr)link));
    assert(opened==(addr)link+23 && !strcmpi(opened,"http://example/"));
    addr p = (addr)"hellip;ignored";
    for (unsigned i=0; i<7; i++) assert(GetUnicodeSymbol(p,p+i)=='&');
    assert(GetUnicodeSymbol(p,p+7)==((7UL<<32)|0x2026));
    p = (addr)"#X2190;";
    for (unsigned i=0; i<7; i++) assert(GetUnicodeSymbol(p,p+i)=='&');
    assert(GetUnicodeSymbol(p,p+7)==((7UL<<32)|0x2190));
    char types[][16]={"text","password","checkbox","radio","submit","hidden","reset","button",
                      "file","image","check","submitx","SuBmIt","post","POSTx",""};
    int expected[]={1,2,3,4,5,6,7,8,8,5,1,1,5,1,1,1};
    for (int i=0;i<16;i++) assert(wv_form_keyword(types[i],0)==expected[i]);
    assert(wv_form_keyword(types[5],1)==FC_BUTTON);
    assert(wv_form_keyword(types[6],1)==FC_RESET);
    assert(wv_form_keyword(types[15],1)==FC_SUBMIT);
    assert(wv_form_keyword(types[13],2)==1);
    assert(wv_form_keyword(types[14],2)==0);
    assert(COLOR("DarkOrange")==0xff8c00);
    assert(COLOR("#aBc")==0xaabbcc);
    assert(COLOR("E0F0AA")==0xe0f0aa);
    assert(COLOR("#fff0")==CLEAR);
    assert(COLOR("#123456FF")==0x123456);
    assert(COLOR("#red")==INVALID);
    assert(COLOR("badcolor")==INVALID);
    assert(COLOR("red\\0ignored")==INVALID);
    return 0;
}
""")
    subprocess.run([os.environ.get('CLANG','clang'), '-I',browser,'-I',work,'-I',ROOT/'tools/cmm64',
                    probe,'-o',work/'probe'],check=True)
    subprocess.run([work/'probe'],check=True)
    # Build the same conversion tables as the guest, including every
    # single-byte value and Unicode scalars outside the CP866 font.
    enc=work/'charset.cpp'
    enc.write_text((ROOT/'tools/cmm64/runtime.h').read_text()+'\n'+iconv_binding()+"""
#include <stdio.h>
int main(int argc,char **argv) {
    byte input[1024];
    unsigned long n=fread(input,1,sizeof(input)-1,stdin);
    input[n]=0;
    if (argc!=2 || !ChangeCharset(argv[1][0]-'0',CH_CP866,(addr)input)) return 1;
    fwrite(input,1,cmm_length((const char*)input),stdout);
}
""")
    subprocess.run([os.environ.get('CLANG','clang'),'-std=c++17',enc,'-o',work/'charset'],check=True)
    for i,codec in enumerate(('utf8','koi8_r','cp1251','cp1252','iso8859_5','cp866','utf8')):
        src=('Привет, ё! 中文 🌍'.encode('utf-8-sig') if codec=='utf8' else bytes(range(1,256)))
        expected=src.decode(codec,'replace').lstrip('\ufeff').encode('cp866','replace')
        assert subprocess.check_output([work/'charset',str(i)],input=src)==expected,codec
    subprocess.run([os.environ.get('CLANG','clang'),'-I',ROOT/'tools/cmm64',
                    HERE/'cmm/keyboard-host.c','-o',work/'keyboard-host'],check=True)
    subprocess.run([work/'keyboard-host'],check=True)
    boxlib=ROOT/'user/boxlib'
    subprocess.run([os.environ.get('CLANG','clang'),'-I',boxlib,boxlib/'library.c',
                    HERE/'cmm/box-host.c','-o',work/'box-host'],check=True)
    subprocess.run([work/'box-host'],check=True)


HTTP = runpy.run_path(str(HERE/'check-httpget.py'))


def check(work, bin_dir):
    with socketserver.ThreadingTCPServer(('127.0.0.1',0), HTTP['Peer']) as server:
        server.requests=[]
        server.cancel_started=threading.Event()
        server.finish_cancel=threading.Event()
        worker=threading.Thread(target=server.serve_forever,daemon=True)
        worker.start()
        try:
            check_guest(work,bin_dir,server)
        finally:
            server.finish_cancel.set()
            server.shutdown()
            worker.join()


def check_guest(work, bin_dir, server):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    check_translation(work)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {name: files[name] for name in ('/PROGRAMS/RUN.BIN','/PROGRAMS/WEBVIEW.BIN','/LIB/UNICODE.K64','/SYS/@OPEN','/PROGRAMS/FILES.BIN','/PROGRAMS/EOLITE.BIN','/SYS/DEVELOP/BOARD','/SYS/@RESHARE','/LIB/LIBINI.K64','/LIB/HTTP.K64','/LIB/BOXLIB.K64',
                                               '/LIB/PROC_LIB.K64','/SYS/File Managers/OPENDIAL','/LIB/SORT.K64',
                                               '/LIB/CNV_JPEG.K64','/LIB/CNV_GIF.K64','/SYS/UNZ')}
    cjk_font=ROOT/'user/charsets/fonts/CJK16.RAW'
    manifest['/FONTS/CJK16.RAW']=files.get('/FONTS/CJK16.RAW',cjk_font)
    fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    disk, serial = work/'desktop.img', work/'serial.log'
    sample = work/'encode.c'
    sample.write_bytes((HERE/'cmm/base64.h').read_bytes()+b'''
void main()
{
    char dataIn[]="Kevin van Zonneveld";
    char result[32];
    loop() switch(WaitEvent()) {
        case evReDraw:
            base64_encode(#dataIn,#result,19);
            DefineAndDrawWindow(20,30,360,160,WINDOW_NORMAL,0xDED7CE,"Base64",0);
            WriteText(10,10,0x90,0,result);
            break;
        case evButton: ExitProcess();
        case evKey: GetKeys(); break;
    }
}
''')
    rgb = work/'rgb.c'
    rgb.write_bytes(rb'''
#include "../lib/patterns/rgb.h"
#include "..\lib\patterns\history.h"
_history history;
void main() {
    loop() switch(WaitEvent()) {
        case evReDraw:
            DefineAndDrawWindow(20,30,360,160,WINDOW_NORMAL,0xDED7CE,"RGB",0);
            history.clear();
            if (history.back() || history.current()) ExitProcess();
            history.add("one");
            if (history.add("one")) ExitProcess();
            history.add("two");
            if (!history.back() || !history.forward()) ExitProcess();
            if (history.forward() || !history.back()) ExitProcess();
            history.add("other");
            if (history.forward() || history.items.count!=2) ExitProcess();
            WriteText(10,100,0x90,0,history.current());
            rgb.SetRgb(255,0,0);
            DrawBar(0,0,80,80,MixColors(rgb.RgbToDword(),0x00FF00,127));
            break;
        case evButton: ExitProcess();
        case evKey: GetKeys(); break;
    }
}
''')
    box = work/'box.c'
    box.write_bytes((HERE/'cmm/box.c').read_bytes().replace(
        b'// DL_CONTROLS',(ROOT/'user/dl/controls.cmm').read_bytes()))
    paste = work/'paste.c'
    paste.write_bytes((HERE/'cmm/paste.c').read_bytes().replace(
        b'// FORM_PASTE',(ROOT/'user/webview/form-paste.cmm').read_bytes()))
    paste_flags=('--address','fv_slot','--address','fv_find','--address','p','--address','s',
                 '--address','_text','--address','data','--address','slot')
    download = work/'download.c'
    download.write_bytes((HERE/'cmm/download.c').read_bytes().replace(b':PORT/',b':'+str(server.server_address[1]).encode()+b'/'))
    http = work/'http.c'
    http.write_bytes((HERE/'cmm/http.c').read_bytes().replace(b':PORT/',b':'+str(server.server_address[1]).encode()+b'/'))
    tag = work/'tag.c'
    (work/'tag-scan.cmm').write_bytes((ROOT/'user/webview/tag-scan.cmm').read_bytes())
    tag.write_bytes((HERE/'cmm/tag.c').read_bytes().replace(
        b'// TAG_SOURCE',(ROOT/'user/webview/tag.cmm').read_bytes()))
    tag_flags=tuple(arg for name in ('get_next_param','ps','pe','initial_pe','fixeq','val','attr')
                    for arg in ('--address',name))
    cache = work/'cache.c'
    cache.write_bytes((ROOT/'user/webview/cache-index.cmm').read_bytes()+b'\n'+
                      (HERE/'cmm/files.c').read_bytes())
    cache_flags = ('--pointer','_url','--pointer','_path','--pointer','u','--pointer','p',
                   '--address','data','--pointer','key_value','--pointer','key_name',
                   '--pointer','sec_name','--pointer','f_name')
    for app,fixture in [('webview','web'),('dl','dl')]:
        source=(HERE/('cmm/'+fixture+'-settings.c')).read_bytes()
        original=(ROOT/'user'/app/'settings.cmm').read_bytes()
        if app=='dl':
            original+=b'\n'+(ROOT/'user/dl/progress.cmm').read_bytes()
        (work/(fixture+'.c')).write_bytes(source.replace(b'// SETTINGS',original))
    config=work/'app.ini'
    config.write_bytes(b'[WebView]\r\nsmall_font=1\r\nshow_images=0\r\n[Keep]\r\nkey=value\r\n')
    manifest['/SETTINGS/APP.INI']=config
    sample_text=work/'sample.txt'
    sample_text.write_bytes(b'\xef\xbb\xbfAlpha first\r\nBeta\rALPHA last\n'+b'Lower row\n'*8+
                            b'W'*77+b'End\n'+b'Lower row\n'*42)
    manifest['/SAMPLE.TXT']=sample_text
    raw=sample_text.read_bytes()
    payload=lzma.compress(raw,format=lzma.FORMAT_RAW,
                          filters=[dict(id=lzma.FILTER_LZMA1,dict_size=1<<20)])
    assert payload[0]==0
    packed_text=work/'sample.kpk'
    packed_text.write_bytes(b'KPCK'+struct.pack('<II',len(raw),1)+payload[1:5][::-1]+payload[5:])
    manifest['/SAMPLE.KPK']=packed_text
    # A native marker app exercises the extractor without any game data.
    marker=work/'marker.c'
    marker.write_text('#include "../lib/fs.h"\nvoid main() { CreateFile(2,"OK","/PIGEX.OK"); }\n')
    compile_app(marker,work/'marker.bin')
    with zipfile.ZipFile(work/'pig.zip','w',zipfile.ZIP_DEFLATED) as z:
        z.write(work/'marker.bin','pig')
    manifest['/KOLIBRIOS/GAMES/PIG/PIG.ZIP']=work/'pig.zip'
    compile_app(ROOT/'user/lmenu/lmenu.c',work/'lmenu.bin')
    manifest['/SYS/DEVELOP/MENU']=work/'lmenu.bin'
    picked_file=work/'picked.txt'
    picked_file.write_bytes(b'From picker')
    manifest['/TEST/Example File.txt']=sample_text
    manifest['/TEST/A.BIN']=sample_text
    index=work/'index.ini'
    index.write_bytes(b'[css]\n/CACHE/SITE.CSS=https://site/a?x=y\n[img]\n/CACHE/SITE.CSS=/CACHE/PIX.BIN\n')
    manifest['/INDEX.INI']=index
    manifest['/PROGRAMS/SAMPLE/LONG NAME.TXT'] = HERE/'cmm/controls.c'
    for side in (18,32):
        manifest[f'/SYS/ICONS{side}.PNG']=ROOT/f'user/reshare/assets/icons{side}.png'
    # Files uses FAT directory order. End must select the text fixture
    # after the system icon sheets, not the final PNG.
    manifest['/SYS/Z.TXT']=picked_file
    manifest['/SIGNS.PNG']=ROOT/'user/webview/signs.png'
    def image_input(name,data):
        path=work/name
        path.write_bytes(data)
        manifest['/'+name]=path
    from PIL import Image
    from io import BytesIO
    from PIL.TiffImagePlugin import ImageFileDirectory_v2
    tiff=Image.new('RGBA',(2,1))
    tiff.putdata([(55,88,123,128),(9,10,11,255)])
    directory=ImageFileDirectory_v2()
    directory[274]=6  # rotate clockwise
    stream=BytesIO()
    tiff.save(stream,format='TIFF',compression='tiff_lzw',tiffinfo=directory)
    image_input('SIDE.TIF',stream.getvalue())
    image_input('SHORT.TIF',stream.getvalue()[:22])
    xcf=runpy.run_path(str(HERE/'check-xcf.py'))['make_fixtures']()
    image_input('MIX.XCF',xcf['/XCF/A.XCF'])
    image_input('INDEX.XCF',xcf['/XCF/B.XCF'])
    image_input('BROKEN.XCF',xcf['/BROKEN.XCF'])
    xbm=b'/* X10 */\n#define a_width 9\n#define a_height 2\nstatic short a_bits[]={1,0x100};'
    image_input('OLD.XBM',xbm)
    image_input('CUT.XBM',xbm[:-3])
    screen=bytearray(6912)
    screen[0]=128
    screen[256]=64
    screen[6144]=0x4a  # BRIGHT red on blue
    image_input('STATIC.Z80',screen)
    screen[6144]|=128
    image_input('FLASH.Z80',bytes(17)+screen)
    jpeg=runpy.run_path(str(HERE/'check-jpeg2raw.py'))
    jpeg_pixels={}
    for name,(encoded,raw) in zip(('RGB','PROG','CMYK','GREY'),jpeg['fixtures']()):
        image_input(name+'.JPG',encoded)
        jpeg_pixels[name]=raw[int.from_bytes(raw[28:32],'little'):]
    image_input('SHORT.JPG',encoded[:26])
    gif=runpy.run_path(str(HERE/'check-gif2raw.py'))
    def gce(disposal,delay):
        return bytes([33,249,4,4*disposal+1,delay,0,0,0])
    # The blue patch restores the previous state. The following orange
    # patch clears its own area before the final frame is composited.
    movie=(gif['screen'](3,1)+gce(1,35)+gif['frame'](0,0,3,1,[1,0,0])+
           gce(3,47)+gif['frame'](1,0,1,1,[1],gif['LOCAL'][3:]+gif['LOCAL'][:3])+
           gce(2,51)+gif['frame'](2,0,1,1,[1])+
           gce(1,57)+gif['frame'](1,0,1,1,[1])+b';')
    image_input('MOVIE.GIF',movie)
    image_input('SHORT.GIF',movie[:-1])
    def chunk(tag,data):
        return len(data).to_bytes(4,'big')+tag+data+zlib.crc32(tag+data).to_bytes(4,'big')
    png=runpy.run_path(str(HERE/'check-kiv-png.py'))
    grid=[[png['adam_sample'](x,y) for x in range(9)] for y in range(9)]
    image_input('ADAM.PNG',png['adam_rgb'](grid))
    adam_pixels=b''.join(c[::-1]+b'\xff' for row in grid for c in row)
    key=bytes.fromhex('1234 5678 9abc')
    rows=[key+key[:-1]+b'\xbd']*5
    raw=bytes(png['filtered'](rows,6))
    image_input('KEY.PNG',png['png'](2,5,16,2,[zlib.compress(raw)],chunk(b'tRNS',key)))
    packed=png['adam7']([[0,1],[1,0]],lambda row:bytes([row[0]<<7]),1)
    palette=chunk(b'PLTE',bytes.fromhex('ff0000 00ff00'))+chunk(b'tRNS',bytes([255,128]))
    def indexed(data):
        return png['png'](2,2,1,3,[zlib.compress(data)],palette,interlace=1)
    image_input('CUT.PNG',indexed(packed[:-1]))
    def icon(kind,data):
        return struct.pack('<HHHBBBBHHII',0,kind,1,2,2,0,0,1,1,len(data),22)+data
    image_input('ADAM.ICO',icon(1,indexed(packed)))
    dib=struct.pack('<IiiHH6I',40,2,4,1,1,0,0,0,0,0,0)
    colors=bytes.fromhex('0000ff00 00ff0000 80000000 40000000')
    cursor=icon(2,dib+colors+bytes.fromhex('40000000 80000000'))
    image_input('MASK.CUR',cursor)
    image_input('CUT.CUR',icon(2,dib+colors+bytes(7)))
    bitmap=struct.pack('<2sIII',b'BM',14+len(dib+colors),0,62)
    image_input('PAL.BMP',bitmap+dib[:8]+struct.pack('<i',2)+dib[12:]+colors)
    tga=struct.pack('<BBB9xHHBB',0,0,10,2,2,24,16)
    image_input('RUN.TGA',tga+bytes.fromhex('82 0000ff 00 00ff00'))
    image_input('BAD.TGA',tga+bytes.fromhex('84 0000ff'))
    image_input('MONO.WBMP',bytes.fromhex('0000 8101 01 80')+bytes(16))
    header=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',bytes.fromhex('00000002000000010806000000'))
    stream=zlib.compress(bytes.fromhex('00ff0000800000ffff'))
    for name,data in [('STRIP',stream),('BAD',stream[:-1]+bytes([stream[-1]^1])),('SHORT',zlib.compress(b'x'))]:
        path=work/(name+'.PNG')
        path.write_bytes(header+chunk(b'IDAT',data[:3])+chunk(b'IDAT',data[3:])+chunk(b'IEND',b''))
        manifest['/'+path.name]=path
    # First red byte is a newline and must survive PNM header parsing.
    source_rgb=bytes([10,2,3])+bytes(range(4,19))
    source=work/'test.pnm'
    source.write_bytes(b'P6\n# source\n3 2\n255\n'+source_rgb)
    manifest['/TEST.PNM']=source
    # Nine pixels per row force different packed strides after a quarter turn.
    editor_source=work/'edit.pnm'
    editor_pixels=[(255,0,0),(127,127,127),(126,126,126),(0,255,255)] + [(255,255,255)]*5
    editor_pixels+= [(0,0,0)]*8+[(0,255,0)]
    editor_source.write_bytes(b'P6\n9 2\n255\n'+b''.join(map(bytes,editor_pixels)))
    manifest['/EDIT.PNM']=editor_source
    large_editor=Image.new('RGB',(800,700),(11,23,42))
    for x,y in [(1,0),(1,1),(180,1),(180,179)]:
        large_editor.putpixel((x,y),(x,y,42))
    large_editor.save(work/'pan.png')
    manifest['/PAN.PNG']=work/'pan.png'
    (work/'img-export.cmm').write_bytes((HERE/'cmm/img-export.cmm').read_bytes())
    image=work/'libimg.c'
    image.write_bytes((HERE/'cmm/libimg.c').read_bytes())
    (work/'img-scaled.cmm').write_bytes((ROOT/'user/webview/img-scaled.cmm').read_bytes())
    for name, src, flags in [('imgcodec',HERE/'cmm/img-codecs.c',()),
                             ('imgedit',ROOT/'user/imgedit/imgedit.c',()),
                             ('libimg',image,('--address','img_scaled','--address','_img','--address','scaled')),
                             ('pigex',ROOT/'user/cmm_pigex/pigex.c',()),
                             ('pigtest',HERE/'cmm/pigtest.c',()),
                             ('cmmt',ROOT/'user/cmm_template/t.c',()),
                             ('window', ROOT/'user/cmm_window/window.c', ()),
                             ('console',ROOT/'user/cmm_console/console.c',()),
                             ('math',ROOT/'user/cmm_math/math.c',()),
                             ('menutest',ROOT/'user/cmm_menu/menu.c',()),
                             ('conprobe',HERE/'cmm/conprobe.c',()),
                             ('odtest',HERE/'cmm/dialog.c',()),
                             ('ipcmm',HERE/'cmm/ipc.c',()),
                             ('quark',ROOT/'user/quark/quark.c',()),
                             ('box',box,()),
                             ('paste',paste,paste_flags),
                             ('http',http,()),
                             ('dltest',download,()),
                             ('dlcmm',ROOT/'user/dl/dlcmm.c',()),
                             ('cache',cache,cache_flags),
                             ('tag',tag,tag_flags),
                             ('webcfg',work/'web.c',()),
                             ('dlcfg',work/'dl.c',('--pointer','section','--pointer','path')),
                             ('controls', HERE/'cmm/controls.c', ()),
                             ('array', ROOT/'user/cmm_array/array.c', ()),
                             ('collections', ROOT/'user/cmm_collections/collections.c', ()),
                             ('rgbstate', rgb, ()),
                             ('rgb', ROOT/'user/cmm_rgb/rgb.c', ()),
                             ('info', ROOT/'user/cmm_info/info.c', ()),
                             ('graphics', HERE/'cmm/graphics.c', ()),
                             ('timers', ROOT/'user/cmm_timers/timers.c', ()),
                             ('blank', HERE/'cmm/template.c', ()),
                             ('encode', sample, ('--address','data','--address','buffer','--address','end'))]:
        output = work/(name+'.bin')
        compile_app(src, output, *flags)
        manifest['/PROGRAMS/'+name.upper()+'.BIN'] = output
    # Exercise the real browser's DL launch path with the C-- receiver.
    manifest['/PROGRAMS/DL.BIN'] = work/'dlcmm.bin'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       netdevs=('user,id=knet,ipv6=off',),
                       devices=('virtio-blk-pci,drive=desktop','virtio-net-pci-non-transitional,netdev=knet'),
                       drives=(drive,)):
        ui = Desktop(work)
        ui.wait('desktop', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def launch(name):
            ui.click(32,754)
            ui.click(100,699)
            for ch in name:
                ui.key({' ':'spc','-':'minus'}.get(ch,HTTP['KEYS'].get(ch,ch)))
            ui.key('ret')

        def text(x,y,value,ink='000000',bg='ded7ce'):
            expected = HW['runtime']['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
            w = len(value)*24
            start = 3*(1024*y+x)
            return lambda frame: all(frame[start+i*3072:start+i*3072+w] == expected[i*w:(i+1)*w]
                                     for i in range(16))

        def picker_visible(frame,title='Open file'):
            return any(HW['runtime']['caption_at'](frame,title,x,y)
                       for x,y in ((200,204),(328,324),(328,320)))
        launch('conprobe')
        def console_done(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/CON.OK')==b'OK'
            except fat['Fat32Error']:
                return False
        ui.wait('C-- list navigation, console attachment and UTF-8',console_done)
        launch('console')
        greeting=text(200,74,'Console test','ffffff','000080')
        ui.wait('original console example VGA colors',greeting)
        ui.key('esc')
        ui.wait('console closed',lambda f:not greeting(f))
        launch('math')
        math_title=text(200,74,'Math interpreter v1.0','c0c0c0','000000')
        ui.wait('C-- math console',math_title)
        for key in ('9','minus','4','backspace','2','ret'):
            ui.key(key)
        ui.wait('edited expression',text(200,122,'Result: 7','c0c0c0','000000'))
        for key in ('8','slash','0','ret'):
            ui.key(key)
        ui.wait('guarded divide',text(200,170,'Invalid expression','c0c0c0','000000'))
        ui.key('ret')
        ui.wait('empty line exits math',lambda f:not math_title(f))
        launch('menutest')
        def menu_ready(f):
            i=3*(1024*150+237)
            return f[i:i+3]==bytes.fromhex('cccccc')
        ui.wait('C-- menu example',menu_ready)
        onion=text(248,170,'Onion',bg='ddd7cf')
        tomato=text(248,218,'Tomato',bg='ddd7cf')
        ui.click(320,149)
        ui.wait('vegetables default third item',lambda f:onion(f) and not tomato(f))
        ui.key('home')
        ui.key('ret')
        ui.wait('menu example selection',lambda f:not onion(f) and not tomato(f))
        ui.click(320,149)
        ui.wait('menu example remembers first item',lambda f:tomato(f) and not onion(f))
        ui.key('esc')
        ui.wait('menu example popup closed',lambda f:not tomato(f))
        ui.click(380,149)
        dog=text(392,194,'Dog',bg='ddd7cf')
        ui.wait('independent right-aligned menu',dog)
        ui.key('esc')
        ui.wait('animal popup closed',lambda f:not dog(f))
        ui.click(553,112)
        ui.wait('menu example closed',lambda f:not menu_ready(f))
        launch('ipcmm')
        def ipc_done(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/IPC.OK')==b'OK'
            except fat['Fat32Error']:
                return False
        ui.wait('C-- IPC queue and cross-process delivery',ipc_done)
        launch('quark')
        def page(y,s,bg='fcf0da'):
            return text(155,y,s,'171501',bg)
        ui.wait('Quark introduction',page(113,' Quark'))
        ui.key('ctrl-o')
        ui.wait('Quark open dialog',picker_visible)
        ui.key('end')
        ui.key('kp_enter')
        ui.wait('Quark reads selected file',page(113,'From picker'))
        ui.key('ctrl-l')
        ui.key('ctrl-a')
        for ch in '/sample.txt':
            ui.key(HTTP['KEYS'].get(ch,ch))
        ui.key('ret')
        ui.wait('Quark UTF-8 BOM and line endings',
                lambda f:page(113,'Alpha first')(f) and page(131,'Beta')(f) and page(149,'ALPHA last')(f))
        ui.wait('Quark wraps at 77 columns',page(329,'End'))
        ui.drag((785,632),(965,672))
        ui.move(996,698)
        ui.wait('Quark reflows past 480000 pixels',lambda f:
                text(771,311,'End','171501','fcf0da')(f) and page(329,'Lower row')(f))
        ui.drag((965,672),(785,632))
        ui.move(996,698)
        ui.wait('Quark restores wrap after shrinking',page(329,'End'))
        ui.key('ctrl-i')
        # Eolite can be offset by one window slot when launched from Quark.
        paths=[text(x,255,'/SAMPLE.TXT','e9edf2','263b4c') for x in (83,119)]
        def properties(frame):
            return any(matches(frame) for matches in paths)
        ui.wait('Quark opens Eolite properties',properties)
        ui.key('esc')
        ui.wait('Eolite property sheet closed',lambda f:not properties(f))
        ui.key('esc')
        ui.wait('Quark returns from Eolite',page(113,'Alpha first'))
        ui.key('ctrl-tab')
        charset=text(697,465,'UTF-8',bg='ddd7cf')
        ui.wait('Quark charset list',charset)
        ui.key('down')  # wrap AUTO to UTF-8
        ui.key('ret')
        ui.wait('Quark charset selected',lambda f:not charset(f) and page(113,'Alpha first')(f))
        ui.key('ctrl-e')
        other=text(589,230,'Other',bg='ddd7cf')
        ui.wait('Quark reopen menu',other)
        ui.click(603,237)
        def chooser(frame):
            return any(text(x,y,'Open with','ade8f4','182532')(frame)
                       for x,y in ((216,236),(344,356)))
        ui.wait('Quark launches Open with',chooser)
        ui.key('esc')
        ui.wait('Open with dismissed',lambda f:not chooser(f))
        ui.key('esc')  # close Files so the viewer receives the selection keys
        ui.wait('Quark returns from chooser',page(113,'Alpha first'))
        ui.move(430,300)
        HW['runtime']['monitor'](work,'mouse_move 0 0 -1')
        ui.wait('Quark wheel down',page(113,'Lower row'))
        HW['runtime']['monitor'](work,'mouse_move 0 0 1')
        ui.wait('Quark wheel up',page(113,'Alpha first'))
        # Grab near the end of the thumb. A centered grab would jump
        # several lines on the initial press even without any motion.
        def strip(frame,y):
            off=3*(1024*y+780)
            return frame[off:off+3]
        thumb=bytes.fromhex('b2aca0')
        paper=bytes.fromhex('fcf0da')
        ui.click(780,348)
        ui.wait('Quark thumb keeps the grab offset',lambda f:
                page(113,'Alpha first')(f) and strip(f,117)==thumb and strip(f,610)==paper)
        ui.drag((780,348),(740,625))
        ui.wait('Quark drag outside track to last page',lambda f:
                page(113,'Lower row')(f) and strip(f,117)==paper and strip(f,610)==thumb)
        ui.click(780,117)
        ui.wait('Quark track click restores start',page(113,'Alpha first'))
        for key in ('shift-right',)*5:
            ui.key(key)
        ui.wait('Quark highlighted selection',page(113,'Alph','d8caa7'))
        # The second label must extend past Quark's right edge (790).
        # The in-window fallback would clamp this popup left.
        ui.move(770,300)
        HW['runtime']['monitor'](work,'mouse_button 2')
        HW['runtime']['monitor'](work,'mouse_button 0')
        ui.wait('Quark context menu with separator',text(783,334,'Reveal in folder',bg='ddd7cf'))
        for key in ('end','down','ret'):
            ui.key(key)
        ui.wait('Quark context copy',text(506,619,'Copied',bg='ddd7cf'))
        for key in ('ctrl-f','ctrl-v','ret'):
            ui.key(key)
        ui.wait('Quark selection, clipboard and search',page(147,'Alpha','fec53a'))
        ui.key('ctrl-o')
        ui.wait('Quark reopen',picker_visible)
        ui.key('esc')
        ui.wait('Quark cancel preserves search',
                lambda f:not picker_visible(f) and page(147,'Alpha','fec53a')(f))
        ui.key('f3')
        ui.wait('Quark next match',page(183,'ALPHA','fec53a'))
        ui.key('shift-f3')
        ui.wait('Quark prior match',page(147,'Alpha','fec53a'))
        ui.key('esc')
        ui.click(435,91)
        cosmos=text(421,134,'Cosmos',bg='ddd7cf')
        ui.wait('Quark theme menu',cosmos)
        ui.key('esc')
        ui.wait('Quark cancel theme',lambda f:not cosmos(f) and page(131,'Beta')(f))
        ui.click(435,91)
        ui.wait('Quark theme menu reopened',cosmos)
        dairy=text(421,110,'Dairy',bg='ddd7cf')
        ui.move(438,141)
        ui.wait('Quark hover without click',lambda f:dairy(f) and not cosmos(f))
        ui.click(32,754)
        ui.wait('Start menu dismisses Quark popup',lambda f:not dairy(f) and not cosmos(f))
        ui.key('esc')
        ui.click(435,91)
        ui.wait('Quark popup after focus returns',cosmos)
        ui.click(438,141)
        ui.wait('Quark Cosmos palette',text(155,131,'Beta','d8d8d2','282923'))
        ui.drag((785,632),(965,672))
        ui.move(996,698)
        ui.wait('Quark expanded before exit',text(771,311,'End','d8d8d2','282923'))
        ui.key('esc')
        def preferences(_):
            try:
                data=fat['Fat32'](disk.read_bytes()).read('/SETTINGS/APP.INI')
                return all(key in data for key in (b'[Quark]',b'ColorScheme=1',b'Encoding=0',
                                                  b'WinW=820',b'WinH=603',b'[Keep]'))
            except fat['Fat32Error']:
                return False
        ui.wait('Quark settings saved',preferences)
        launch('quark /sample.txt')
        restored=text(771,311,'End','d8d8d2','282923')
        ui.wait('Quark restores large canvas and theme',restored)
        ui.key('esc')
        ui.wait('Quark closes restored window',lambda f:not restored(f))
        launch('quark /sample.kpk')
        ui.wait('Quark opens KPCK text with the same content and layout',restored)
        ui.key('esc')
        ui.wait('Quark closes packed document',lambda f:not restored(f))
        launch('odtest')
        ui.wait('C-- picker ready',text(30,64,'Ready'))
        ui.key('ret')
        ui.wait('C-- filtered file list',picker_visible)
        ui.key('kp_enter')
        ui.wait('C-- save as',lambda f:picker_visible(f,'Save file'))
        for key in ('n','e','w','ret'):
            ui.key(key)
        ui.wait('C-- folder picker',lambda f:picker_visible(f,'Choose folder'))
        ui.key('f4')
        def picked(_):
            try:
                vol=fat['Fat32'](disk.read_bytes(),long_names=True)
                return vol.read('/PICK.OK')==b'OK' and len(vol.readdir('/TEST'))==2
            except fat['Fat32Error']:
                return False
        ui.wait('C-- picker output and cancellation safety',picked)
        archive=io.BytesIO()
        with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
            z.writestr('TEST.TXT',b'Unz data')
        server.fixtures={'/archive':(b'Bundle pack.ZIP',archive.getvalue()),
                         '/image-zip':(b'image.zip',archive.getvalue()),
                         '/ten':(b'taken.bin',b'new'),'/speed':(b'speed.bin',HTTP['PAYLOAD'][:37])}
        launch('dltest')
        def dl_saved(_):
            try:
                v=fat['Fat32'](disk.read_bytes(),long_names=True)
                return (v.read('/DLTEST.OK')==b'OK' and v.read('/FIXED.BIN')==b''.join(HTTP['CHUNKS']) and
                        v.read('/Downloads/raw.bin')==HTTP['PAYLOAD'][:37] and
                        v.read('/Downloads/1_raw.bin')==HTTP['PAYLOAD'][:37] and
                        v.read('/Downloads/chosen.bin')==b'name' and
                        v.read('/Downloads/9_taken.bin')==b'old' and
                        v.read('/Downloads/10_taken.bin')==b'new' and
                        v.read('/Downloads/image.zip')==archive.getvalue() and
                        v.read('/Downloads/Bundle pack/TEST.TXT')==b'Unz data')
            except fat['Fat32Error']:
                return False
        ui.wait('DL staged save, short read, redirects and naming',dl_saved,timeout=60)
        assert [r[1] for r in server.requests]==['/chunk.bin','/short.bin','/missing','/dir/jump.bin',
            '/raw.bin?one','/raw.bin?two','/raw.bin','/raw.bin','/named','/ten','/image-zip','/archive'],server.requests
        server.requests.clear()
        launch('dlcmm')
        # DL chooses its initial position once. Locate the address field
        # by a nonblank glyph row and verify the full label before clicking.
        glyph=HW['runtime']['glyph_line']('http:',bytes(3),bytes.fromhex('ffffff'))
        def download_manager(frame):
            width=5*24
            row=next(i for i in range(16) if 0 in glyph[i*width:(i+1)*width])
            needle=glyph[row*width:(row+1)*width]
            start=0
            while (at:=frame.find(needle,start))>=0:
                start=at+1
                y,x=divmod(at//3,1024)
                y-=row
                if at%3 or not (127<=x<427 and 146<=y<446): continue
                if text(x,y,'http:','000000','ffffff')(frame):
                    return x-127,y-146
            return False
        dx,dy=ui.wait('C-- Download Manager',download_manager)
        ui.key('ctrl-a')
        for ch in 'http://10.0.2.2:'+str(server.server_address[1])+'/chunk.bin':
            ui.key(HTTP['KEYS'].get(ch,ch))
        ui.key('ret')
        def visible_saved(f):
            try:
                i=3*(1024*(181+dy)+615+dx)
                return (f[i:i+3]==bytes.fromhex('74da00') and
                        fat['Fat32'](disk.read_bytes(),long_names=True).read('/Downloads/chunk.bin')==b''.join(HTTP['CHUNKS']))
            except fat['Fat32Error']:
                return False
        ui.wait('interactive C-- download',visible_saved)
        pixels=runpy.run_path(str(HERE/'demo-session.py'))['pixels']
        font=(ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()
        message='File saved as /Downloads/chunk.bin'
        x=1000-6*len(message)
        def saved_notice(frame):
            # The earlier -e notice may still occupy the first five rows.
            for y in (39,99):
                points=[(x+i*6+col,y+row) for i in range(len(message))
                        for row in range(9) for col in range(5)]
                if pixels(frame,points)==expected_notice:
                    return True
            return False
        expected_notice=tuple((208,)*3 if font[ord(c)*9+row] & (1<<col) else (34,)*3
                              for c in message for row in range(9) for col in range(5))
        ui.wait('DL saved path in desktop notification',saved_notice)
        ui.click(521+dx,235+dy)  # New download
        for key in ('ctrl-a','ctrl-v','ret'):
            ui.key(key)
        assert server.cancel_started.wait(10),server.requests
        def receiving(f):
            i=3*(1024*(181+dy)+150+dx)
            return f[i:i+3]==bytes.fromhex('297ffd')
        ui.wait('C-- DL received partial data',receiving)
        ui.wait('C-- DL live status',text(125+dx,198+dy,'Downloading... 0.0 MB received (',bg='ddd7cf'))
        ui.click(372+dx,235+dy)  # Cancel
        ui.wait('C-- DL reset after cancellation',lambda f:not receiving(f))
        server.finish_cancel.set()
        ui.click(624+dx,112+dy)
        v=fat['Fat32'](disk.read_bytes(),long_names=True)
        assert 'cancel.bin' not in {e.name.lower() for e in v.readdir('/Downloads')}
        assert [r[1] for r in server.requests]==['/chunk.bin','/cancel.bin']
        server.cancel_started=threading.Event()
        server.finish_cancel=threading.Event()
        server.requests.clear()
        launch('dlcmm -test http://10.0.2.2:'+str(server.server_address[1])+'/speed')
        dx,dy=ui.wait('DL speed test',download_manager)
        result=text(125+dx,198+dy,'Received 37 bytes (',bg='ddd7cf')
        ui.wait('DL speed summary',result)
        ui.key('ret')
        ui.wait('DL speed retry',lambda f:len(server.requests)>=2 and result(f))
        ui.key('esc')
        assert [r[1] for r in server.requests]==['/speed','/speed']
        server.requests.clear()
        v=fat['Fat32'](disk.read_bytes(),long_names=True)
        assert not {'image','speed.bin','1_speed.bin'} & {e.name.lower() for e in v.readdir('/Downloads')}
        origin='http://10.0.2.2:'+str(server.server_address[1])
        launch('dlcmm')
        dx,dy=ui.wait('DLCMM destination controls',download_manager)
        def set_download_url(path):
            ui.key('ctrl-a')
            for ch in origin+path:
                ui.key(HTTP['KEYS'].get(ch,ch))
        def choose_folder():
            ui.wait('DL folder picker',lambda f:picker_visible(f,'Choose folder'))
        def download_ready():
            ui.wait('DL ready',text(125+dx,198+dy,'Ready to download',bg='ddd7cf'))
        def download_done():
            ui.wait('DL complete',text(125+dx,198+dy,'Download completed successfully.',bg='ddd7cf'))
        set_download_url('/named')
        ui.key('f3')
        choose_folder()
        ui.key('backspace')
        ui.key('f4')
        download_ready()
        ui.key('f2')
        ui.wait('DL save as',lambda f:picker_visible(f,'Save file'))
        for key in ('m','y','spc','f','i','l','e','dot','b','i','n','ret'):
            ui.key(key)
        download_ready()
        ui.click(200+dx,235+dy)
        choose_folder()
        ui.key('esc')
        download_ready()
        assert not server.requests
        ui.key('ret')
        download_done()
        v=fat['Fat32'](disk.read_bytes(),long_names=True)
        assert v.read('/my file.bin')==b'name'
        ui.key('n')
        download_ready()
        set_download_url('/short.bin')
        ui.key('ret')
        ui.wait('DL short response',text(125+dx,198+dy,'Download interrupted, nothing saved.',bg='ddd7cf'))
        set_download_url('/speed')
        ui.key('ret')
        download_done()
        v=fat['Fat32'](disk.read_bytes(),long_names=True)
        assert v.read('/my file.bin')==b'name' and v.read('/speed.bin')==HTTP['PAYLOAD'][:37]
        assert 'short.bin' not in {e.name.lower() for e in v.root()}
        assert [r[1] for r in server.requests]==['/named','/short.bin','/speed']
        ui.key('esc')
        server.requests.clear()
        server.fixtures['/fromweb']=(b'fromweb.zip',archive.getvalue())
        launch('webview '+origin+'/fromweb')
        dx,dy=ui.wait('WebView hands its connection to DLCMM',download_manager)
        ui.wait('DLCMM shows the original URL',text(127+dx,146+dy,origin+'/fromweb','000000','ffffff'))
        ui.wait('DLCMM receives the attachment',text(125+dx,198+dy,'Download completed successfully.',bg='ddd7cf'))
        ui.click(624+dx,112+dy)
        ui.key('esc')
        v=fat['Fat32'](disk.read_bytes(),long_names=True)
        assert v.read('/Downloads/fromweb.zip')==archive.getvalue()
        assert 'fromweb' not in {e.name.lower() for e in v.readdir('/Downloads')}
        assert [r[1] for r in server.requests]==['/fromweb']
        server.requests.clear()
        launch('box')
        def bar(frame,x):
            i=3*(1024*181+x)
            return frame[i:i+3]
        ui.wait('DL half progress',lambda f:bar(f,362)==bytes.fromhex('297ffd')
                and bar(f,363)==bytes.fromhex('ffffff'))
        ui.wait('BoxLib abbreviated path and background',
                text(115,214,'/sys/a...e.txt','123456','ffffcc'))
        # Independently sample the original MSB-first bitmap. The small
        # renderer covers 12x9 pixels, while the large one uses all 16x16.
        start=(ord('中')-0x3000)*32
        tile=cjk_font.read_bytes()[start:start+32]
        ink,paper=bytes.fromhex('123456'),bytes.fromhex('ffffcc')
        def wide_label(y,w,h):
            rows=[]
            for j in range(h):
                row=bytearray()
                for i in range(w):
                    lit=any(tile[r*2+c//8]&(128>>(c%8))
                            for r in range(j*16//h,(j+1)*16//h)
                            for c in range(i*16//w,(i+1)*16//w))
                    row+=ink if lit else paper
                rows.append(row)
            return lambda f:all(f[off:off+3*w]==row for j,row in enumerate(rows)
                                for off in [3*(1024*(y+j)+115)])
        large_label=wide_label(236,16,16)
        small_label=wide_label(258,12,9)
        following=text(131,236,'A','123456','ffffcc')
        ui.wait('UTF-8 CJK path in both fonts and adjacent ASCII cell',
                lambda f:large_label(f) and small_label(f) and following(f))
        for key in ('a','b','c','shift-left','shift-left','x','home'):
            ui.key(key)
        white='ffffff'
        ui.wait('DL shift selection replaced',text(117,146,'http://ax','000000',white))
        ui.drag((173,152),(117,152))
        ui.move(660,300)
        ui.wait('DL mouse selection',text(117,146,'http://','000000','94aece'))
        for key in ('z','home','right','insert','b','ctrl-a','ctrl-c','end','ctrl-v','home'):
            ui.key(key)
        ui.wait('DL clipboard append',text(117,146,'zbxzbx','000000',white))
        for key in ('shift-right','shift-right','shift-right','ctrl-x','ctrl-a','ctrl-v','ret'):
            ui.key(key)
        ui.wait('DL Enter completes progress',lambda f:bar(f,609)==bytes.fromhex('74da00'))
        ui.key('q')
        ui.key('esc')
        def edited(_,expected=b'zbx'):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/EDIT.TXT')==expected
            except fat['Fat32Error']:
                return False
        ui.wait('DL disabled input and Esc',edited)
        launch('paste')
        def pasted(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/PASTE.TXT')=='zbxzbxa b cя'.encode('cp866')
            except fat['Fat32Error']:
                return False
        ui.wait('WebView form paste across processes',pasted)
        # The last slot now holds a UTF-8 я. Paste it and type the same
        # character with the Russian keyboard layout in a fresh process.
        launch('box')
        ui.wait('DL clipboard destination',lambda f:bar(f,362)==bytes.fromhex('297ffd'))
        for key in ('ctrl-a','ctrl-v','alt-2','z','alt-1','ctrl-a','ctrl-c','esc'):
            ui.key(key)
        ui.wait('DL clipboard and keyboard CP866',lambda f:edited(f,'яя'.encode('cp866')))
        # Convert the prior CP866 clipboard, cut a double-cell glyph,
        # paste it at the end, then enter a scalar absent from CP866 (ö).
        launch('box utf8')
        ui.wait('UTF-8 edit field',text(117,146,'A','000000',white))
        for key in ('end','ctrl-v','home','right','shift-right','ctrl-x',
                    'end','ctrl-v','alt-4','semicolon','alt-1','esc'):
            ui.key(key)
        ui.wait('UTF-8 conversion, cut, paste and keyboard',
                lambda f:edited(f,'AZяя中ö'.encode()))
        launch('http')
        def downloaded(_):
            try:
                volume=fat['Fat32'](disk.read_bytes())
                return (volume.read('/FORM.BIN')==b'a=b&c=d' and
                        volume.read('/CHUNK.BIN')==b''.join(HTTP['CHUNKS']))
            except fat['Fat32Error']:
                return False
        ui.wait('native HTTP downloads and POST',downloaded,timeout=60)
        assert [(m,t) for m,t,_,_ in server.requests]==[
            ('GET','/chunk.bin'),('GET','/short.bin'),('GET','/dir/jump.bin'),
            ('GET','/missing'),('GET','/invalid.bin'),('GET','/cancel.bin'),('POST','/form')],server.requests
        assert server.cancel_started.is_set()
        server.finish_cancel.set()
        headers=server.requests[-1][-1]
        assert headers[b'x-cmm']==b'test' and headers[b'content-type']==b'application/x-www-form-urlencoded'
        launch('blank')
        def solid(frame):
            off = 3*(1024*150+110)
            return frame[off:off+840] == frame[off:off+3]*280
        ui.wait('template window', solid)
        ui.click(250,200)
        ui.key('f2')
        ui.key('right')
        ui.key('esc')
        ui.wait('template raw E0 make and break then text Esc', lambda frame: not solid(frame))
        launch('cmmt')
        ui.wait('stock C-- template',solid)
        ui.key('esc')
        ui.wait('stock C-- template closes',lambda frame:not solid(frame))
        launch('window')
        def pixel(f,x,y):
            off = 3*(1024*y+x)
            return f[off:off+3]
        def window_origin(f):
            for y in range(24,70):
                if (pixel(f,310,y+120)==bytes.fromhex('66af86') and
                    pixel(f,310,y+109)==bytes.fromhex('ffffff') and
                    pixel(f,310,y+110)==bytes.fromhex('66af86')):
                    return y
        top = ui.wait('window drawing callback',window_origin)
        font6 = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()
        def small(frame):
            # Ignore the overlapping scaled ASCII grid. Match set pixels.
            return all(pixel(frame,300+i*6+x,top+50+y)==bytes(3)
                       for i,c in enumerate(b'Textline small') for y in range(9)
                       for x in range(5) if font6[c*9+y]&(1<<x))
        ui.wait('classic small font',small)
        ui.click(538,top-12)
        font8 = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
        launch('controls')
        ui.wait('C-- UTF-8 folder, file ranges, empty and malformed KPCK',
                lambda f:pixel(f,110,258)==bytes.fromhex('315ac8'))
        ui.wait('relative folder and long name',lambda f:all(
            pixel(f,100+i*8+x,224+y)==bytes(3)
            for i,c in enumerate(b'LONG NAME.TXT') for y in range(16)
            for x in range(8) if font8[c*16+y]&(1<<x)))
        def square(f):
            return pixel(f,106,120)
        ui.wait('initial checkbox',lambda f:square(f)==bytes.fromhex('ffffff'))
        ui.click(150,119)
        ui.wait('label toggled checkbox',lambda f:square(f)==bytes.fromhex('58c33c'))
        ui.click(105,119)
        ui.move(350,260)
        ui.wait('box toggled checkbox',lambda f:square(f)==bytes.fromhex('ffffff'))
        ui.click(150,119)
        ui.click(150,149)
        ui.click(146,185)
        ui.wait('button callback after disabled click',lambda f:
                pixel(f,270,135)==bytes.fromhex('123456') and
                pixel(f,106,150)==bytes.fromhex('cccccc'))
        # The button also starts the original asset publisher. Rechecking
        # must now render the shared BGR sprite instead of the fallback.
        ui.click(150,119)
        ui.wait('unchecked before shared image',lambda f:square(f)==bytes.fromhex('ffffff'))
        ui.click(150,119)
        sprite=(ROOT/'user/reshare/assets/checkbox.bgr').read_bytes()
        ui.wait('shared checkbox image',lambda f:all(
            pixel(f,101+i%13,115+i//13)==sprite[3*i:3*i+3][::-1] for i in range(169)))
        ui.click(418,82)
        launch('graphics')
        def formats(f):
            values=['000000','000000','669922','669922','994411','373737',
                    'f8f8f8','f8fcf8','123456','edcba9']
            return (all(pixel(f,210+i,194)==bytes.fromhex(v) for i,v in enumerate(values)) and
                    pixel(f,210,195)==bytes.fromhex('994411') and
                    pixel(f,800,431)==bytes.fromhex('123456') and pixel(f,801,431)==bytes.fromhex('ffff37'))
        ui.wait('C-- clipped palettes, packed images and split tile upload',formats)
        for x,size,work_colors in ((220,32,False),(260,18,False),(290,18,True)):
            raw=zlib.decompress((ROOT/f'user/reshare/assets/icons{size}.bgra.z').read_bytes())
            expected=[]
            for n in range(size*size):
                color=int.from_bytes(raw[n*4:n*4+4],'little')
                if size==32 and not color: color=0xabcdef
                if work_colors: color={0xffffffff:0x182532,0xffcacbd6:0x263b4c}.get(color,color)
                expected.append((color&0xffffff).to_bytes(3,'big'))
            ui.wait(f'C-- shared icons {size} work={work_colors}',lambda f:all(
                pixel(f,x+n%size,214+n//size)==rgb for n,rgb in enumerate(expected)))
        ui.key('esc')
        launch('rgb')
        ui.wait('RGB sample opens',lambda f:pixel(f,310,261)==bytes(3) and
                pixel(f,565,290)==bytes.fromhex('e0dfe3'))
        ui.click(620,286)
        ui.wait('RGB blue ramp',lambda f:pixel(f,340,451)==bytes((0,0,200)))
        ui.click(620,326)
        ui.wait('RGB red and green ramp',lambda f:pixel(f,340,451)==bytes((40,200,0)))
        ui.click(620,366)
        ui.wait('RGB stretched desktop',lambda f:pixel(f,800,420)==bytes((200,140,0)) and
                pixel(f,912,630)==bytes((228,210,0)))
        ui.key('esc')
        launch('info')
        def info(f):
            if pixel(f,859,645)!=bytes.fromhex('5555ff') or pixel(f,880,630)!=bytes((220,210,0)):
                return False
            for y,text_line in ((665,b'K64APP01'),(690,b'v1.0')):
                for i,c in enumerate(text_line):
                    for row in range(9):
                        for bit in range(6):
                            color='ffff55' if font6[9*c+row]&(1<<bit) else '414155'
                            if pixel(f,874+i*12+bit*2,y+2*row)!=bytes.fromhex(color): return False
            return True
        ui.wait('borderless info, live ABI and version',info)
        ui.key('esc')
        ui.wait('info closes with Esc',lambda f:not info(f))
        launch('libimg')
        def image_pixels(f):
            return b''.join(pixel(f,x,194) for x in range(210,216))==bytes.fromhex(
                '30312b 80007f 00ff00 008080 0000ff eeeeee')
        ui.wait('PNG palette, cropped draw, alpha blend and WebView scaling',image_pixels)
        ui.key('s')
        def exported(_):
            try:
                volume=fat['Fat32'](disk.read_bytes())
                return volume if volume.read('/SCREEN.PNG') else None
            except fat['Fat32Error']:
                return None
        volume=ui.wait('EasyShot crop on FAT32',exported)
        def exported_pixels(name,shape,mode):
            payload=volume.read('/'+name)
            with Image.open(BytesIO(payload)) as saved:
                saved.verify()
            with Image.open(BytesIO(payload)) as saved:
                assert saved.size==shape and saved.mode==mode, name
                return saved.tobytes()
        assert exported_pixels('SCREEN.PNG',(6,1),'RGB')==bytes.fromhex(
            '30312b 80007f 00ff00 008080 0000ff eeeeee')
        assert exported_pixels('OUT.PNG',(3,2),'RGB')==source_rgb
        assert exported_pixels('OUT.PNM',(3,2),'RGB')==source_rgb
        assert exported_pixels('OUT.BMP',(2,3),'RGB')==b''.join(
            source_rgb[i*3:i*3+3] for i in (5,2,4,1,3,0))
        assert exported_pixels('ALPHA.PNG',(2,1),'RGBA')==bytes.fromhex('ff000080 0000ffff')
        assert zlib.crc32(exported_pixels('LARGE.PNG',(18,1350),'RGBA'))==0x29f28b63
        ui.key('esc')
        ui.wait('libimg exit',lambda f:not image_pixels(f))
        launch('imgedit /edit.pnm')
        def editor_row(f,y,n):
            return b''.join(pixel(f,275+i,138+y) for i in range(n))
        ui.wait('ImageEditor Pro launch file',lambda f:editor_row(f,0,9)==b''.join(map(bytes,editor_pixels[:9])))
        ui.click(876,84)
        ui.move(996,698)
        ui.wait('ImageEditor maximized unscaled pixels',lambda f:
                b''.join(pixel(f,163+i,66) for i in range(9))==b''.join(map(bytes,editor_pixels[:9]))
                and pixel(f,968,607)==bytes.fromhex('1d1d1d'))
        ui.click(988,12)
        ui.wait('ImageEditor restore',lambda f:editor_row(f,0,9)==b''.join(map(bytes,editor_pixels[:9])))
        ui.drag((907,691),(727,341))
        ui.move(996,698)
        ui.wait('ImageEditor minimum client size',lambda f:
                pixel(f,749,413)==bytes.fromhex('788690') and editor_row(f,0,1)==bytes.fromhex('ff0000'))
        ui.drag((747,411),(907,691))
        ui.move(996,698)
        ui.wait('ImageEditor resized client and grip',lambda f:pixel(f,909,693)==bytes.fromhex('788690'))
        ui.key('ctrl-o')
        ui.wait('ImageEditor open',picker_visible)
        ui.key('esc')
        ui.wait('cancel open retains original',lambda f:not picker_visible(f) and
                editor_row(f,0,1)==bytes.fromhex('ff0000'))
        ui.click(171,240)
        ui.click(540,116)
        ui.wait('ImageEditor gray',lambda f:editor_row(f,0,4)==bytes([85]*3+[127]*3+[126]*3+[170]*3))
        ui.click(484,116)
        mono=[255 if sum(c)//3>=127 else 0 for c in editor_pixels]
        ui.wait('ImageEditor mono',lambda f:editor_row(f,0,9)==b''.join(bytes([c])*3 for c in mono[:9]))
        ui.click(172,278)
        ui.key('ctrl-r')
        ui.wait('ImageEditor rotate packed rows',lambda f:all(
            editor_row(f,j,2)==bytes([mono[9+j]]*3+[mono[j]]*3) for j in range(9)))
        ui.click(500,116)
        ui.key('ctrl-h')
        ui.wait('ImageEditor horizontal flip',lambda f:editor_row(f,0,1)==b'\xff'*3)
        ui.click(168,311)
        ui.key('ctrl-a')
        ui.key('1')
        ui.key('8')
        ui.key('ret')
        ui.wait('ImageEditor keep ratio 18x4',lambda f:pixel(f,292,141)==bytes(3) and
                pixel(f,293,141)==pixel(f,292,142)==bytes.fromhex('1d1d1d'))
        ui.key('ctrl-s')
        ui.click(365,116)
        ui.click(550,116)
        ui.wait('ImageEditor export dialog',lambda f:picker_visible(f,'Save file'))
        ui.key('ret')
        def editor_export(_):
            try:
                volume=fat['Fat32'](disk.read_bytes(),long_names=True)
                return volume.read('/EDIT_IEP.PNG')
            except fat['Fat32Error']:
                return None
        exported_file=ui.wait('ImageEditor saved PNG',editor_export)
        with Image.open(BytesIO(exported_file)) as saved:
            assert saved.size==(18,4)
            assert saved.getpixel((0,0))==(255,255,255) and saved.getpixel((17,3))==(0,0,0)
        ui.key('esc')
        ui.wait('ImageEditor exit',lambda f:pixel(f,293,141)!=bytes.fromhex('1d1d1d'))
        launch('imgedit /pan.png')
        def origin(x,y):
            return lambda f:pixel(f,275,138)==bytes((x,y,42))
        ui.wait('ImageEditor large canvas',origin(11,23))
        ui.click(888,666)
        ui.wait('ImageEditor right arrow',origin(1,0))
        ui.click(902,651)
        ui.wait('ImageEditor down arrow',origin(1,1))
        ui.drag((310,666),(888,666))
        ui.wait('ImageEditor drag horizontal thumb',origin(180,1))
        ui.drag((902,175),(902,651))
        ui.wait('ImageEditor drag vertical thumb',origin(180,179))
        ui.key('esc')
        ui.wait('ImageEditor closes panned canvas',lambda f:not origin(180,179)(f))
        launch('imgcodec')
        def codecs(_):
            try:
                disk_view=fat['Fat32'](disk.read_bytes())
                return disk_view if disk_view.read('/CODEC.OK')==b'OK' else None
            except fat['Fat32Error']:
                return None
        disk_view=ui.wait('Raster formats, JPEG and GIF transforms',codecs)
        assert disk_view.read('/ADAM.BIN')==adam_pixels
        for name,expected in jpeg_pixels.items():
            assert disk_view.read('/'+name+'.BIN')==expected,name
        launch('imgedit /movie.gif')
        def gif_row(hex_colors):
            return lambda f:editor_row(f,0,3)==bytes.fromhex(hex_colors)
        first=gif_row('fe8040 000000 000000')
        second=gif_row('fe8040 4080fe 000000')
        third=gif_row('fe8040 000000 fe8040')
        fourth=gif_row('fe8040 fe8040 000000')
        ui.wait('GIF first frame',first)
        ui.key('pgdn')
        ui.wait('GIF local palette',second)
        ui.key('pgdn')
        ui.wait('GIF restore previous',third)
        ui.key('pgdn')
        ui.wait('GIF clear rectangle',fourth)
        ui.key('pgup')
        ui.wait('GIF step back',third)
        ui.key('spc')
        ui.wait('GIF automatic advance',fourth)
        ui.wait('GIF playback wraps',first)
        ui.key('esc')
        ui.wait('GIF close',lambda f:pixel(f,293,141)!=bytes.fromhex('1d1d1d'))
        launch('tag')
        def parsed(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/TAG.OK')==b'OK'
            except fat['Fat32Error']:
                return False
        ui.wait('WebView tag parser, exchange and random bounds',parsed)
        launch('cache')
        def saved(_):
            try:
                volume = fat['Fat32'](disk.read_bytes())
                return (volume.read('/CACHE/PASS')==b'OK' and
                        volume.read('/CACHE/SITE.CSS')==b'abcde' and
                        {e.name for e in volume.readdir('/CACHE')} - {'.','..'} == {'SITE.CSS','PASS'})
            except fat['Fat32Error']:
                return False
        ui.wait('WebView cache and file operations',saved)
        def config_saved(name):
            try:
                volume=fat['Fat32'](disk.read_bytes())
                data=volume.read('/SETTINGS/APP.INI')
                return (volume.read('/'+name+'.OK')==b'OK' and b'small_font=0' in data and
                        b'proxy_address=http://proxy/' in data and b'[Keep]\r\nkey=value' in data)
            except fat['Fat32Error']:
                return False
        for name in ('web','dl'):
            launch(name+'cfg')
            ui.wait(name+' shared APP.INI',lambda f:config_saved(name.upper()))
        launch('collections')
        def board(_):
            try:
                content = fat['Fat32'](disk.read_bytes()).read('/BOARDLOG.TXT')
            except fat['Fat32Error']:
                return None
            return content if b'Kolibri' in content else None
        log = ui.wait('collection output',board)
        expected = []
        for values in ('0 1 2 3','0 1 4','0 9 4','0 9 4 0 0 0 6','4 9 0 0 0 0 6'):
            expected.extend(['-> '+values,*values.split()])
        expected.extend(['Hello','World','Hello','0','Hello','Kolibri'])
        assert ('\n'.join(expected)+'\n').encode() in log, log[-300:]
        ui.key('esc')
        def scaled_number(x,y,value):
            # 0x81 selects the 6x9 face at double size.
            red,white=bytes.fromhex('ff0000'),bytes.fromhex('ffffff')
            expected=[b''.join((red if font6[c*9+r]&(1<<bit) else white)*2
                               for c in value.encode() for bit in range(6))
                      for r in range(9)]
            start=3*(1024*y+x)
            return lambda f: all(f[start+i*3072:start+i*3072+len(row)]==row
                                 for i,row in enumerate(expected[r//2] for r in range(18)))
        launch('array')
        for n,(key,value) in enumerate([('9990','345'),('120','222'),('123','Okey')]):
            for x,v in ((215,key),(295,value)):
                ui.wait('array lookup '+v,scaled_number(x,234+n*25,v))
        ui.click(538,212)
        launch('rgbstate')
        ui.wait('RGB methods',lambda f:f[3*(80*1024+40):3*(80*1024+40)+3]==bytes.fromhex('7f8000'))
        ui.wait('history branch',text(30,154,'other'))
        launch('encode')
        ui.wait('Base64 result',text(30,64,'S2V2aW4gdmFuIFpvbm5ldmVsZA=='))
        launch('timers')
        ui.wait('initial redraw',text(120,124,'Start!'))
        ui.wait('timer callback',text(120,124,'1'))
        finished=text(120,124,'10')
        ui.wait('tenth callback',finished,timeout=60)
        time.sleep(2)
        ui.wait('cancelled interval',finished,timeout=3)
        launch('pigtest')
        def extracted(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/PIGEX.OK')==b'OK'
            except fat['Fat32Error']:
                return False
        ui.wait('PIGEX launches native marker after UNZ exits',extracted)
    print('PASS C-- console, math, list box, menu, IPC, Quark, PROC_LIB OpenDialog, DL streaming and cancellation, template, directory, fonts, buttons, files, WebView cache, native LibINI, BoxLib, clipboard and HTTP, containers, RGB and history methods, Base64 and interval callback on K64')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cmm-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())

#!/usr/bin/env python3
"""Open the original Welcome HTML, compare stock assets and browse a local HTTP site."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import argparse
import base64
import io
import runpy
import tempfile
import threading
import time
import zipfile
from PIL import Image
from fixture_manifest import fixture_manifest

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']
X, Y = 132, 80
TOP, BOTTOM = Y+65, Y+519
keys = {':':'shift-semicolon','/':'slash','.':'dot',' ':'spc','-':'minus'}
FONT = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
CP866_FONT = (ROOT/'user/charsets/fonts/cp866-8x16.raw').read_bytes()
LOCAL_JPEG_COLOR = (182, 44, 122)
HTTP_JPEG_COLOR = (56, 159, 209)
LOCAL_GIF_COLOR = (36, 121, 94)
INLINE_GIF_COLOR = (209, 56, 112)
INLINE_PNG_COLOR = (108, 65, 210)
HTTP_GIF_COLOR = (192, 100, 44)
DOCX_XML = (b'<?xml version="1.0" encoding="UTF-8"?>\n'
            b'<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main" '
            b'xmlns:a="urn:drawing"><w:body>'
            b'<w:p><w:r><w:t xml:space="preserve">First </w:t></w:r>'
            b'<w:r><w:t>line &amp; text</w:t><w:instrText>Hidden field</w:instrText>'
            b'<a:t>Hidden drawing text</a:t></w:r></w:p>'
            b'<w:p><w:r><w:t>Tab</w:t><w:tab/><w:t>stop</w:t>'
            b'<w:br/><w:t>Line break</w:t></w:r></w:p></w:body></w:document>')
DOCX_FORMAT = (b'<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">'
               b'<w:body><w:p><w:r><w:rPr><w:b/><w:i/><w:u w:val="single"/><w:strike/>'
               b'<w:color w:val="336699"/></w:rPr><w:t>Word</w:t></w:r>'
               b'<w:r><w:rPr><w:b/><w:b w:val="0"/><w:i w:val="off"/>'
               b'<w:u w:val="none"/><w:strike w:val="false"/></w:rPr>'
               b'<w:t xml:space="preserve"> Plain</w:t></w:r></w:p>'
               b'<w:p><w:pPr><w:jc w:val="right"/></w:pPr><w:r><w:t>Right</w:t></w:r></w:p>'
               b'<w:tbl><w:tblGrid><w:gridCol w:w="1000"/><w:gridCol w:w="2000"/>'
               b'<w:gridCol w:w="1000"/></w:tblGrid>'
               b'<w:tr><w:tc><w:p><w:r><w:t>Left</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Middle</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Edge</w:t></w:r></w:p></w:tc></w:tr>'
               b'<w:tr><w:tc><w:tcPr><w:gridSpan w:val="2"/></w:tcPr>'
               b'<w:p><w:r><w:t>Merged</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Aligned</w:t></w:r></w:p></w:tc></w:tr>'
               b'</w:tbl><w:p><w:r><w:t>After the Word table</w:t></w:r></w:p></w:body></w:document>')
DOCX_VMERGE = (b'<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main">'
              b'<w:body><w:tbl><w:tblGrid><w:gridCol w:w="1000"/><w:gridCol w:w="2000"/>'
              b'<w:gridCol w:w="1000"/></w:tblGrid>'
              b'<w:tr><w:tc><w:tcPr><w:gridSpan w:val="2"/><w:vMerge w:val="restart"/></w:tcPr>'
              b'<w:p><w:r><w:t>Merged one</w:t></w:r></w:p>'
              b'<w:p><w:r><w:t>Merged two</w:t></w:r></w:p>'
              b'<w:p><w:r><w:t>Merged three</w:t></w:r></w:p>'
              b'<w:p><w:r><w:t>Merged four</w:t></w:r></w:p></w:tc>'
              b'<w:tc><w:p><w:r><w:t>Row A</w:t></w:r></w:p></w:tc></w:tr>'
              b'<w:tr><w:tc><w:tcPr><w:gridSpan w:val="2"/><w:vMerge/></w:tcPr>'
              b'<w:tbl><w:tr><w:tc><w:p><w:r><w:t>Hidden nested</w:t></w:r></w:p>'
              b'</w:tc></w:tr></w:tbl><w:p><w:r><w:t>Hidden default</w:t></w:r></w:p></w:tc>'
              b'<w:tc><w:p><w:r><w:t>Row B</w:t></w:r></w:p></w:tc></w:tr>'
              b'<w:tr><w:tc><w:tcPr><w:gridSpan w:val="2"/><w:vMerge w:val="continue"/></w:tcPr>'
              b'<w:p><w:r><w:t>Hidden explicit</w:t></w:r></w:p></w:tc>'
              b'<w:tc><w:p><w:r><w:t>Row C</w:t></w:r></w:p></w:tc></w:tr>'
              b'<w:tr><w:tc><w:tcPr><w:vMerge/></w:tcPr>'
              b'<w:p><w:r><w:t>Mismatch kept</w:t></w:r></w:p></w:tc><w:tc><w:p/></w:tc>'
              b'<w:tc><w:p><w:r><w:t>Row D</w:t></w:r></w:p></w:tc></w:tr>'
              b'<w:tr><w:tc><w:tcPr><w:vMerge/></w:tcPr>'
              b'<w:p><w:r><w:t>Orphan kept</w:t></w:r></w:p></w:tc><w:tc><w:p/></w:tc>'
              b'<w:tc><w:p><w:r><w:t>Row E</w:t></w:r></w:p></w:tc></w:tr>'
              b'</w:tbl><w:p><w:r><w:t>After the merge</w:t></w:r></w:p>'
              b'<w:tbl><w:tr><w:tc><w:tcPr><w:vMerge w:val="restart"/></w:tcPr>'
              b'<w:p><w:r><w:t>Tall first</w:t></w:r></w:p>'
              b'<w:p><w:r><w:t>Tall second</w:t></w:r></w:p>'
              b'<w:p><w:r><w:t>Tall last</w:t></w:r></w:p></w:tc></w:tr>'
              b'<w:tr><w:tc><w:tcPr><w:vMerge/></w:tcPr><w:p/></w:tc></w:tr>'
              b'</w:tbl><w:p><w:r><w:t>After the final table</w:t></w:r></w:p></w:body></w:document>')


def jpeg(size, color, **kwargs):
    output = io.BytesIO()
    Image.new('RGB', size, color).save(output, format='JPEG', **kwargs)
    return output.getvalue()


def gif(color):
    first = Image.new('P', (96, 48), 0)
    first.putpalette([0, 0, 0, *color, 0, 255, 0] + [0]*759)
    first.paste(1, (8, 4, 88, 44))
    second = first.copy()
    second.paste(2, (8, 4, 88, 44))
    output = io.BytesIO()
    first.save(output, 'GIF', save_all=True, append_images=[second],
               transparency=0, disposal=2, duration=20, loop=0, interlace=True)
    return output.getvalue()


def color_sample(frame, color):
    # Repeated pixels also allow for a one-code-value difference between
    # the fixture encoder and the native integer decoder.
    from itertools import product
    return any(frame.count(bytes(rgb) * 20) > 65
               for rgb in product(*(range(value-1, value+2) for value in color)))


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    adam_rgb = runpy.run_path(str(Path(__file__).with_name('check-kiv-png.py')))['adam_rgb']
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with Image.open(ROOT / 'user/webview/signs.png') as signs:
        width = signs.width
        pixels = list(map(bytes, signs.convert('RGB').getdata()))
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / 'signs.png'
        path.write_bytes(adam_rgb([pixels[i:i+width] for i in range(0, len(pixels), width)]))
        manifest['/RES/SYSTEM/SIGNS.PNG'] = path
        local_jpeg = Path(directory) / 'LOCAL.JPG'
        local_jpeg.write_bytes(jpeg((1024, 768), LOCAL_JPEG_COLOR, progressive=True))
        broken_jpeg = Path(directory) / 'BROKEN.JPG'
        broken_jpeg.write_bytes(b'\xff\xd8\xff\xdb\x00\x43\x00\x01')
        html = Path(directory) / 'TESTJPG.HTM'
        html.write_bytes(b'<title>Local JPEG</title><body><img src="BROKEN.JPG" alt="Unavailable">'
                         b'<img src="LOCAL.JPG"></body>')
        for asset in (local_jpeg, broken_jpeg, html):
            manifest['/' + asset.name] = asset
        styles = Path(directory) / 'STYLES.HTM'
        styles.write_bytes(b'<title>Page styles</title><body text=blue bgcolor=#f1f2f3>'
                           b'<ol><li>First</li><li>Second</li></ol><hr color=green>'
                           b'<div style="text-align:right"><span style="color:red; '
                           b'background-color:yellow">Right</span></div>'
                           b'<p><del>Old</del></p></body>')
        tables = Path(directory) / 'TABLES.HTM'
        tables.write_bytes(b'<title>Table layout</title><div align=center><table width=400>'
                           b'<tr><td>Even left<!-- <td> -->'
                           b'<script>"<td width=1>"</script><td>Even right</tr>'
                           b'<tr><td width=25%>Quarter<td width=100>Fixed<td>Remaining'
                           b'<tr><th><span style="font-weight:normal">Header</span><td>Row end'
                           b'<tr><td>Lead<table><tr><td>Nested left<td>Nested right</tr></table>'
                           b'<span style="color:red">Tail<td>Outer second</tr>'
                           b'</table></div>After table')
        plain = Path(directory) / 'TESTTEXT.TXT'
        plain.write_bytes(b'<b>Raw</b>\n&amp; text\n')
        manifest['/STYLES.HTM'] = styles
        manifest['/TABLES.HTM'] = tables
        manifest['/TESTTEXT.TXT'] = plain
        local_gif = Path(directory) / 'LOCAL.GIF'
        local_gif.write_bytes(gif(LOCAL_GIF_COLOR))
        inline = Path(directory) / 'INLINE.HTM'
        png = io.BytesIO()
        Image.new('RGB', (79, 37), INLINE_PNG_COLOR).save(png, 'PNG')
        inline.write_bytes(b'<title>Inline assets</title>'
                           b'<img src="data:image/gif;base64,R0lG=BAD" alt="Missing">'
                           b'<img src="ignored.gif" data-src="LOCAL.GIF">'
                           b'<img src="data:image/gif;base64,'
                           + base64.b64encode(gif(INLINE_GIF_COLOR)) + b'">'
                           b'<img src="data:IMAGE/PNG;BASE64,'
                           + base64.b64encode(png.getvalue()).rstrip(b'=') + b'">')
        manifest['/LOCAL.GIF'] = local_gif
        manifest['/INLINE.HTM'] = inline
        pages = {
            'WIN.HTM': ('<!-- <meta charset=utf-8> -->'
                        '<script><meta charset=utf-8></script>'
                        '<meta http-equiv="Content-Type" '
                        'content="text/html; charset=Windows-1251">'
                        '<title>Привет</title><img alt="Привет">').encode('cp1251'),
            'DOS.TXT': 'Привет ┌─┐'.encode('cp866'),
            'KOI.XML': ('<?xml version="1.0" encoding="KOI8-R"?>'
                        '<title>Кои</title>Привет').encode('koi8_r'),
            'KOIU.HTM': '<meta charset=KOI8-U><title>Київ</title>Київ'.encode('koi8_u'),
            'BOM.HTM': '\ufeff<meta charset=cp866>Привет'.encode('utf-8'),
            'MANUAL.HTM': '<meta charset=cp866>Привет'.encode('cp1251'),
            'WEST.HTM': ('<meta charset=windows-1252><title>Café</title>\n'
                         'Café €…').encode('cp1252'),
            'FRAME.HTM': (b'<title>Frame fixture</title>'
                          b'<iframe src="child.htm">Unpainted fallback</iframe>After'),
            'CHILD.HTM': (b'<title>Frame child</title>Child content' + b'<br>'*40
                          + b'<a id="arrival">Anchor reached</a>' + b'<br>'*28),
            'LINKED.HTM': (b'<title>Linked image</title><a href="child.htm#arrival">'
                           b'<img src="data:image/png;base64,' + base64.b64encode(png.getvalue())
                           + b'"></a>'),
            'PAGE.URL': b'\xef\xbb\xbf[InternetShortcut]\r\nURL=/frame.htm\r\n',
            'HISTORY.URL': b'[InternetShortcut]\r\nURL=WebView:history\r\n',
            'LOOP.URL': b'[InternetShortcut]\nURL=/loop.url\n',
        }
        for name, contents in pages.items():
            page = Path(directory) / name
            page.write_bytes(contents)
            manifest['/'+name] = page
        default_xml = (b'<document xmlns="http://schemas.openxmlformats.org/wordprocessingml/2006/main">'
                       b'<body><p><r><t>Stored Word body</t></r></p></body></document>')
        for name, member, body, method in [
            ('WORD 1.DOCX', 'word/document.xml', DOCX_XML, zipfile.ZIP_DEFLATED),
            ('FORMAT.DOCX', 'word/document.xml', DOCX_FORMAT, zipfile.ZIP_DEFLATED),
            ('VMERGE.DOCX', 'word/document.xml', DOCX_VMERGE, zipfile.ZIP_DEFLATED),
            ('STORED.DOCX', 'word/document.xml', default_xml, zipfile.ZIP_STORED),
            ('MISSING.DOCX', 'word/styles.xml', b'<styles/>', zipfile.ZIP_STORED),
            ('OVERSIZE.DOCX', 'word/document.xml', b' '*(256*1024+1), zipfile.ZIP_DEFLATED),
        ]:
            package = Path(directory)/name
            with zipfile.ZipFile(package,'w',compression=method) as archive:
                archive.writestr(member,body)
                archive.writestr('word/media/ignored.bin',b'Unrelated resource')
            manifest['/'+name] = package
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def ui(frame,x,y,value,ink='000000',bg='ffffff',rows=16):
    width = len(value)*24
    mask = h['runtime']['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
    at = 3*(1024*y+x)
    return all(frame[at+i*3072:at+i*3072+width] == mask[i*width:(i+1)*width] for i in range(rows))


def unicode_line(frame, x, y, value):
    def glyph(character, row, column):
        offset = ord(character)*16+row
        if offset < len(FONT):
            return FONT[offset] & (1 << column)
        if character == '€':
            euro = (0,0,0,56,68,4,31,4,15,4,68,56,0,0,0,0)
            return euro[row] & (1 << column)
        if character == '…':
            return row in (11,12) and column in (1,3,5)
        index = character.encode('cp866')[0]
        return CP866_FONT[index*16+row] & (0x80 >> column)
    for row in range(16):
        expected = b''.join(bytes(3) if glyph(character, row, column) else b'\xff'*3
                            for character in value for column in range(8))
        start = 3*(1024*(y+row)+x)
        if frame[start:start+len(expected)] != expected:
            return False
    return True


def check(art, wheel_only=False):
    desktop = h['Desktop'](art)
    model = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    def type_text(value):
        for c in value:
            desktop.key(keys.get(c,c))
    def title(value):
        desktop.wait('WebView tab '+value, lambda f:ui(f,X+7,Y+47,value))
    def address(value):
        desktop.key('f6')
        type_text(value)
        desktop.key('ret')
    desktop.click(32,754)
    desktop.click(100,338)
    desktop.move(945,670)
    title('Welcome notes')
    green = bytes.fromhex('1bb71a')
    def welcome(frame):
        # Reconstruct the first bold, double-size W from the original font.
        matches = []
        for row in range(16):
            bits = FONT[ord('W')*16+row]
            bits |= bits<<1
            for col in range(8):
                if bits & 1<<col:
                    matches.append((col*2,row*2))
        for y0 in range(TOP,TOP+66):
            x0=X+8
            if all(frame[3*((y0+dy)*1024+x0+dx):3*((y0+dy)*1024+x0+dx)+3]==green for dx,dy in matches):
                return True
        return False
    desktop.wait('original green Welcome heading',welcome)
    desktop.move(X+320,TOP+120)
    def scroll_steps(direction):
        for _ in range(3):
            h['runtime']['monitor'](art, f'mouse_move 0 0 {direction}')
            time.sleep(.12)

    scroll_steps(-1)
    desktop.wait('wheel scrolls the document down',lambda f:not welcome(f))
    scroll_steps(1)
    desktop.wait('wheel returns to the page heading',welcome)
    if wheel_only:
        print('PASS: USB wheel scrolls the Welcome page in both directions')
        return
    desktop.key('end')
    signs = Image.open(ROOT/'user/webview/signs.png').convert('RGB')
    def image_visible(frame):
        # The stock image is predominantly (254,254,254), including its margins.
        # Match distinctive coloured signature pixels from three different rows;
        # the browser caches a 2:1 sample and scales it to the page width.
        vw = 728-8
        candidates = []
        for sy in (360,420,500):
            for sx in range(0,800,2):
                pix = signs.getpixel((sx,sy))
                if min(pix)<96 and max(pix)-min(pix)>40:
                    candidates.append((sx,sy,pix))
                    break
        if len(candidates)<2:
            return False
        for width in range(vw-3,vw+7):
            height=width*600//800
            top=BOTTOM-(2*19+8)-height
            for off in range(-3,4):
                if all(h['pixels'](frame,[(X+8+(sx//2*width+399)//400, top+off+(sy//2*height+299)//300)])[0]==pix
                       for sx,sy,pix in candidates):
                    return True
        return False
    desktop.wait('actual inline PNG from the distribution',image_visible)
    desktop.key('ctrl-f')
    type_text('Floppy'.lower())
    desktop.key('ret')
    desktop.wait('search match',lambda f:ui(f,X+6,BOTTOM+1,'Match found','404040','eaeaea'))
    desktop.key('ctrl-t')
    desktop.wait('independent new tab',lambda f:ui(f,X+158+7,Y+47,'New tab'))
    desktop.key('shift-tab')
    title('Welcome notes')
    desktop.key('ctrl-tab')
    desktop.wait('return to the second tab',lambda f:ui(f,X+165,Y+47,'New tab'))
    desktop.key('ctrl-h')
    desktop.wait('history belongs to the second tab',
                 lambda f:ui(f,X+165,Y+47,'History')
                 and ui(f,X+8,TOP+27,'about:home','0000ff',rows=13)
                 and not ui(f,X+8,TOP+46,'/SYS/WELCOME.HTM','0000ff',rows=13))
    desktop.click(X+24,TOP+32)
    desktop.move(945,670)
    desktop.wait('history reopens the internal home page',lambda f:ui(f,X+165,Y+47,'New tab'))
    desktop.key('ctrl-w')
    title('Welcome notes')
    address('/history.url')
    title('History')
    desktop.wait('Internet Shortcut opens formatted browser history',
                 lambda f:ui(f,X+8,TOP+27,'/SYS/WELCOME.HTM','0000ff',rows=13))
    desktop.key('ctrl-left')
    title('Welcome notes')
    desktop.key('ctrl-n')
    title('New tab')
    desktop.key('esc')
    title('Welcome notes')
    desktop.key('ctrl-j')
    desktop.wait('Download Manager opened from WebView',
                 lambda f:ui(f,195,258,'Ready to download ^_^','000000','eaeaea'))
    desktop.key('esc')
    title('Welcome notes')

    address('/testjpg.htm')
    title('Local JPEG')
    desktop.wait('progressive JPEG after a broken image', lambda f:color_sample(f, LOCAL_JPEG_COLOR))
    address('/inline.htm')
    title('Inline assets')
    desktop.wait('invalid base64 displays alternate text', lambda f:ui(f,X+8,TOP+8,'Missing'))
    desktop.wait('local GIF and embedded GIF/PNG', lambda f:all(
        color_sample(f, color) for color in (LOCAL_GIF_COLOR, INLINE_GIF_COLOR, INLINE_PNG_COLOR)))
    address('/styles.htm')
    title('Page styles')
    desktop.wait('numbered list and body text color', lambda f:ui(f,X+8,TOP+8,'1. First','0000ff','f1f2f3')
                 and ui(f,X+8,TOP+27,'2. Second','0000ff','f1f2f3'))
    desktop.wait('horizontal rule color', lambda f:h['pixels'](f,[(X+16,TOP+54),(X+685,TOP+54)])
                 == ((0,128,0),(0,128,0)))
    desktop.wait('right-aligned CSS text and background', lambda f:ui(f,X+688,TOP+65,'Right','ff0000','ffff00'))
    desktop.wait('strike-through across letters', lambda f:h['pixels'](f,[(X+8,TOP+100),(X+16,TOP+100)])
                 == ((0,0,255),(0,0,255)))
    address('/tables.htm')
    title('Table layout')
    desktop.wait('table widths, header alignment, and differing row lengths', lambda f:
                 ui(f,X+168,TOP+8,'Even left') and ui(f,X+368,TOP+8,'Even right')
                 and ui(f,X+168,TOP+27,'Quarter') and ui(f,X+268,TOP+27,'Fixed')
                 and ui(f,X+368,TOP+27,'Remaining')
                 and ui(f,X+244,TOP+46,'Header') and ui(f,X+368,TOP+46,'Row end'))
    desktop.wait('nested table stays in its cell and following text restores page margins', lambda f:
                 ui(f,X+168,TOP+65,'Lead') and ui(f,X+368,TOP+65,'Outer second')
                 and ui(f,X+168,TOP+84,'Nested left Nested right')
                 and ui(f,X+168,TOP+103,'Tail','ff0000') and ui(f,X+8,TOP+122,'After table'))
    address('/testtext.txt')
    desktop.wait('local plain text preserves tags and entities', lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>')
                 and ui(f,X+8,TOP+27,'&amp; text'))
    desktop.key('f2')
    desktop.wait('CEdit opens the existing local file',
                 lambda f:ui(f,158,150,'testtext.txt','000000','ffffff'))
    desktop.key('ctrl-w')
    desktop.wait('return to the local source page',lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>'))

    address('/word 1.docx')
    def word_body(frame):
        return (ui(frame,X+8,TOP+8,'First line & text')
                and ui(frame,X+8,TOP+27,'Tab stop')
                and ui(frame,X+8,TOP+46,'Line break'))
    desktop.wait('DOCX paragraphs, runs, entities and line breaks',word_body)
    desktop.key('ctrl-u')
    desktop.wait('DOCX View source exposes the main XML',
                 lambda f:ui(f,X+165,Y+47,'Page source')
                 and ui(f,X+8,TOP+8,'<?xml version="1.0"'))
    desktop.key('ctrl-w')
    desktop.wait('DOCX body returns after closing source',word_body)
    desktop.key('f2')
    desktop.wait('CEdit opens a copy of the DOCX XML',
                 lambda f:ui(f,158,150,'WV-','000000','ffffff'))
    volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
    copies = volume.readdir('/TMP')
    assert len(copies) == 1 and copies[0].name.endswith('.XML'), copies
    assert volume.read('/TMP/'+copies[0].name) == DOCX_XML
    desktop.key('ctrl-w')
    desktop.wait('return to the DOCX body',word_body)
    address('/format.docx')
    def word_style(frame):
        for row in range(16):
            expected = bytearray()
            for char in 'Word':
                bits = FONT[ord(char)*16+row]
                bits = (bits | (bits << 1)) << ((16-row)//8)
                if row in (8,14):
                    bits = 255
                for col in range(8):
                    expected.extend(bytes.fromhex('336699' if bits & (1 << col) else 'ffffff'))
            start = 3*((TOP+8+row)*1024+X+8)
            if frame[start:start+len(expected)] != expected:
                return False
        return ui(frame,X+40,TOP+8,' Plain') and ui(frame,X+688,TOP+27,'Right')
    desktop.wait('DOCX direct run formatting and paragraph alignment',word_style)
    desktop.wait('DOCX grid widths and horizontal merge',
                 lambda f:ui(f,X+8,TOP+46,'Left') and ui(f,X+192,TOP+46,'Middle')
                 and ui(f,X+543,TOP+46,'Edge') and ui(f,X+8,TOP+65,'Merged')
                 and ui(f,X+543,TOP+65,'Aligned') and ui(f,X+8,TOP+84,'After the Word table'))
    address('/vmerge.docx')
    def word_vertical_merge(frame):
        labels = ('Merged one','Merged two','Merged three','Merged four',
                  'Mismatch kept','Orphan kept','After the merge',
                  'Tall first','Tall second','Tall last','After the final table')
        return (all(ui(frame,X+8,TOP+8+19*row,label) for row,label in enumerate(labels))
                and all(ui(frame,X+543,TOP+8+19*row,label)
                        for row,label in ((0,'Row A'),(1,'Row B'),(2,'Row C'),(4,'Row D'),(5,'Row E'))))
    desktop.wait('DOCX vertical merge preserves rows and grid columns',word_vertical_merge)
    address('/stored.docx')
    desktop.wait('stored DOCX with the default XML namespace',
                 lambda f:ui(f,X+8,TOP+8,'Stored Word body'))
    for bad in ('/missing.docx','/oversize.docx'):
        address(bad)
        desktop.wait('DOCX error for '+bad,lambda f:ui(f,X+6,BOTTOM+1,
                     'Cannot open DOCX body (256 KiB XML limit).','404040','eaeaea'))
    volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
    assert [entry.name for entry in volume.readdir('/TMP')] == [copies[0].name]
    desktop.click(32,754)
    desktop.click(100,699)
    type_text('open /stored.docx')
    desktop.key('ret')
    desktop.wait('native file association opens DOCX in WebView',
                 lambda f:ui(f,X+8,TOP+8,'Stored Word body'))
    desktop.key('esc')
    desktop.wait('return from associated DOCX',lambda f:ui(f,X+6,BOTTOM+1,
                 'Cannot open DOCX body (256 KiB XML limit).','404040','eaeaea'))

    def encoded_page(path, text, tab=None):
        address(path)
        desktop.wait('decoded '+path, lambda f:unicode_line(f,X+8,TOP+8,text)
                     and (tab is None or unicode_line(f,X+7,Y+47,tab)))

    encoded_page('/win.htm', 'Привет', 'Привет')
    encoded_page('/dos.txt', 'Привет ┌─┐')
    encoded_page('/koi.xml', 'Привет', 'Кои')
    encoded_page('/koiu.htm', 'Київ', 'Київ')
    encoded_page('/bom.htm', 'Привет')
    address('/manual.htm')
    status_x = X+748-116+12
    desktop.wait('declared CP866 label', lambda f:ui(f,status_x,BOTTOM+1,'CP866','404040','eaeaea'))
    desktop.click(status_x+8,BOTTOM+8)
    desktop.click(status_x+8,BOTTOM-160+3*20+6)
    desktop.move(945,670)
    desktop.wait('manual Windows-1251 override', lambda f:unicode_line(f,X+8,TOP+8,'Привет'))
    encoded_page('/dos.txt', 'Привет ┌─┐')
    desktop.key('alt-left')
    desktop.wait('history restores encoding override', lambda f:unicode_line(f,X+8,TOP+8,'Привет'))

    encoded_page('/west.htm', 'Café €…', 'Café')
    desktop.key('ctrl-u')
    desktop.wait('source opens in its own tab', lambda f:ui(f,X+165,Y+47,'Page source')
                 and ui(f,X+8,TOP+8,'<meta charset=windows-1252>')
                 and unicode_line(f,X+8,TOP+27,'Café €…'))
    address('/child.htm')
    desktop.wait('new navigation in source tab returns to page view',
                 lambda f:ui(f,X+8,TOP+8,'Child content'))
    desktop.key('alt-left')
    desktop.wait('source view survives history navigation', lambda f:ui(f,X+165,Y+47,'Page source')
                 and ui(f,X+8,TOP+8,'<meta charset=windows-1252>'))
    desktop.key('ctrl-w')
    desktop.wait('original page survives closing source tab',
                 lambda f:unicode_line(f,X+8,TOP+8,'Café €…'))

    address('/loop.url')
    desktop.wait('cycle in Internet Shortcut is limited',
                 lambda f:ui(f,X+6,BOTTOM+1,'Shortcut redirect limit reached.','404040','eaeaea'))
    address('/page.url')
    title('Frame fixture')
    desktop.wait('Internet Shortcut and iframe link', lambda f:ui(f,X+8,TOP+8,'IFRAME: ')
                 and ui(f,X+8,TOP+27,'After'))
    desktop.click(X+8+8*8+8,TOP+14)
    desktop.move(945,670)
    title('Frame child')
    desktop.key('alt-left')
    title('Frame fixture')

    def auxiliary(x, y, button=2):
        desktop.move(x, y)
        for state in (button, 0):
            h['runtime']['monitor'](art, f'mouse_button {state}')
            time.sleep(.15)

    def context(x, y, row):
        auxiliary(x, y)
        desktop.move(945,670)
        desktop.wait('link context menu', lambda f:ui(f,x+8,y+3,'Open in new tab','000000','c8def7'))
        desktop.click(x+35,y+10+row*22)
        desktop.move(945,670)

    frame_x = X+8+8*8+8
    frame_y = TOP+14
    context(frame_x,frame_y,2)
    desktop.wait('copy link feedback', lambda f:ui(f,X+6,BOTTOM+1,'Link copied.','404040','eaeaea'))
    desktop.click(32,754)
    desktop.click(100,492)
    desktop.click(300,544)
    desktop.move(945,670)
    desktop.wait('clipboard contains the resolved local target',
                 lambda f:any(ui(f,x,y,'/child.htm','e9edf2','182532')
                              for x,y in ((424,278),(552,398))))
    desktop.key('esc')
    title('Frame fixture')

    context(frame_x,frame_y,0)
    desktop.wait('link opens in second tab',lambda f:ui(f,X+165,Y+47,'Frame child'))
    desktop.key('ctrl-w')
    title('Frame fixture')

    auxiliary(frame_x,frame_y)
    desktop.key('down')
    desktop.key('ret')
    desktop.move(945,670)
    title('Frame child')
    desktop.key('esc')
    title('Frame fixture')

    address('/linked.htm')
    title('Linked image')
    desktop.wait('linked image loaded',lambda f:color_sample(f,INLINE_PNG_COLOR))
    auxiliary(X+28,TOP+24,4)
    desktop.move(945,670)
    desktop.wait('middle-click on image opens the target anchor',
                 lambda f:ui(f,X+165,Y+47,'Frame child')
                 and ui(f,X+8,TOP,'Anchor reached'))
    desktop.key('ctrl-w')
    title('Linked image')

    long_query = 'q=' + '0123456789'*125
    download_request = '/asset%7Citem.bin?'+long_query
    window_request = '/window?'+long_query
    history_request = '/history-probe?literal=&amp;' + '&x=1'*400

    class Peer(BaseHTTPRequestHandler):
        def do_GET(self):
            self.server.seen.append(self.path)
            if self.path in ('/history-menu',history_request):
                if self.path == '/history-menu':
                    body = f'<title>History fixture</title><a href="{history_request}">Visit test address</a>'.encode()
                else:
                    body = b'<title>History target</title>Address received'
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/text':
                body = b'<b>HTTP</b>\n&amp; raw\n'
                self.send_response(200)
                self.send_header('Content-Type', 'TeXt/PlAiN; charset=utf-8')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/legacy':
                body = '<meta charset=cp866>Привет'.encode('iso8859_5')
                self.send_response(200)
                self.send_header('Content-Type', 'text/html; note="ignored; charset=utf-8"; CHARSET = "ISO-8859-5"')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/actions':
                body = (f'<title>Link actions</title><a href="asset|item.bin?{long_query}#download">'
                        f'Get file</a><br><a href="{window_request}">Open long address</a>').encode('ascii')
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == window_request:
                body = b'<title>Long target</title>Complete address received'
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == download_request:
                body = b'WebView delegated download'
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.send_header('Content-Disposition', 'attachment; filename="LINK.BIN"')
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/start':
                self.send_response(302)
                self.send_header('Location','/dir/page.htm')
                self.end_headers()
                return
            if self.path == '/dir/page.htm':
                self.wfile.write(b'HTTP/1.1 103 Early Hints\r\nContent-Type: text/plain\r\n\r\n')
                body = (b'<title>HTTP test</title><body bgcolor="#e0f0d0"><script>hidden</script>'
                        b'<a href="../end">Next page</a><br><img src="wrong" data-src="sample.png">'
                        b'<img src="wrong" data-src="wrong" data-large-image="photo">'
                        b'<img src="wired.gif"><img src="bad.png" alt="Unavailable"></body>')
            elif self.path == '/dir/sample.png':
                self.send_response(302)
                self.send_header('Location','/images/pixels.png')
                self.end_headers()
                return
            elif self.path == '/images/pixels.png':
                out = io.BytesIO()
                Image.new('RGB',(61,33),(27,78,123)).save(out,format='PNG')
                body = out.getvalue()
            elif self.path == '/dir/photo':
                body = jpeg((75, 34), HTTP_JPEG_COLOR)
                # APP15 padding takes the valid JPEG past the previous HTTP
                # image limit. A suffix-free URL also exercises sniffing.
                app = b'\xff\xef' + (50_002).to_bytes(2, 'big') + bytes(50_000)
                body = body[:2] + app * 3 + body[2:]
            elif self.path == '/dir/bad.png':
                body = b'corrupt'
            elif self.path == '/dir/wired.gif':
                body = gif(HTTP_GIF_COLOR)
            else:
                body = b'<title>Next page</title><h1><font color=#ad3817>Success</font></h1>'
            self.send_response(200)
            self.send_header('Content-Length',str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        def log_message(self,*args):
            pass
    with ThreadingHTTPServer(('127.0.0.1',0),Peer) as peer:
        peer.seen = []
        threading.Thread(target=peer.serve_forever,daemon=True).start()
        try:
            address(f'http://10.0.2.2:{peer.server_port}/start')
            title('HTTP test')
            desktop.wait('HTML body colour',lambda f:h['pixels'](f,[(X+500,TOP+120)])[0]==(224,240,208))
            desktop.wait('redirected remote inline PNG',lambda f:f.count(bytes.fromhex('1b4e7b')*20)>65)
            desktop.wait('remote JPEG over 128 KiB', lambda f:color_sample(f, HTTP_JPEG_COLOR))
            desktop.wait('HTTP GIF first frame', lambda f:color_sample(f, HTTP_GIF_COLOR))
            desktop.wait('document address retained after image redirect',lambda f:ui(f,X+123,Y+14,'http://10.0.2.2:'+str(peer.server_port)+'/dir/page.htm'))
            desktop.click(X+24,TOP+14)
            title('Next page')
            assert peer.seen[:4] == ['/start','/dir/page.htm','/dir/sample.png','/images/pixels.png'] and peer.seen[-1]=='/end',peer.seen
            assert '/dir/photo' in peer.seen and '/dir/wrong' not in peer.seen, peer.seen
            desktop.key('alt-left')
            title('HTTP test')
            desktop.key('alt-right')
            title('Next page')
            desktop.key('f11')
            before_hidden = len(peer.seen)
            address(f'http://10.0.2.2:{peer.server_port}/start')
            desktop.wait('hidden images show alternate text',
                         lambda f:ui(f,X+8,TOP+27,'Unavailable','000000','e0f0d0'))
            assert set(peer.seen[before_hidden:]) <= {'/start','/dir/page.htm'}, peer.seen
            desktop.key('f11')
            desktop.wait('remote image rendering restored',lambda f:color_sample(f,HTTP_GIF_COLOR))
            desktop.move(945,670)
            address(f'http://10.0.2.2:{peer.server_port}/text')
            desktop.wait('HTTP text/plain preserves tags and entities', lambda f:ui(f,X+8,TOP+8,'<b>HTTP</b>')
                         and ui(f,X+8,TOP+27,'&amp; raw'))
            copies = set()
            for occurrence in range(2):
                if occurrence == 0:
                    desktop.key('f2')
                else:
                    desktop.click(X+724,Y+20)
                    desktop.click(X+590,Y+156)
                desktop.wait('CEdit opens a remote source copy',
                             lambda f:ui(f,158,150,'WV-','000000','ffffff'))
                volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
                names = {entry.name for entry in volume.readdir('/TMP')
                         if entry.name.startswith('WV-') and entry.name.endswith('.HTM')}
                assert len(names - copies) == 1 and copies <= names, (copies,names)
                assert all(volume.read('/TMP/'+name) == b'<b>HTTP</b>\n&amp; raw\n' for name in names)
                copies = names
                desktop.key('ctrl-w')
                desktop.wait('return to the HTTP page',lambda f:ui(f,X+8,TOP+8,'<b>HTTP</b>'))
            desktop.key('ctrl-t')
            desktop.wait('second tab for history testing',lambda f:ui(f,X+165,Y+47,'New tab'))
            address(f'http://10.0.2.2:{peer.server_port}/history-menu')
            desktop.wait('history fixture page',lambda f:ui(f,X+165,Y+47,'History fixture'))
            desktop.click(X+24,TOP+14)
            desktop.wait('long history target',lambda f:ui(f,X+165,Y+47,'History target'))
            desktop.click(X+724,Y+20)
            desktop.click(X+590,Y+179)
            prefix = f'http://10.0.2.2:{peer.server_port}/history-'
            def history_row(frame):
                if not ui(frame,X+165,Y+47,'History'):
                    return False
                return next((y for y in range(TOP+27,BOTTOM-35,19)
                             if ui(frame,X+8,y,prefix,'0000ff',rows=13)
                             and ui(frame,X+8,y+19,'probe?literal=&amp;','0000ff',rows=13)),False)
            row = desktop.wait('history preserves escaped URL text',history_row)
            before_reopen = peer.seen.count(history_request)
            desktop.click(X+30,row+7)
            desktop.move(945,670)
            desktop.wait('history link reopens the original long URL',lambda f:ui(f,X+165,Y+47,'History target'))
            assert peer.seen.count(history_request) == before_reopen+1, peer.seen[-3:]
            desktop.key('ctrl-left')
            desktop.wait('Ctrl+Left returns to history',history_row)
            desktop.key('ctrl-right')
            desktop.wait('Ctrl+Right returns to the visited page',lambda f:ui(f,X+165,Y+47,'History target'))
            desktop.key('ctrl-w')
            encoded_page(f'http://10.0.2.2:{peer.server_port}/legacy', 'Привет')
            desktop.click(X+724,Y+20)
            desktop.click(X+590,Y+136)
            desktop.move(945,670)
            desktop.wait('online source from WebView menu', lambda f:ui(f,X+165,Y+47,'Page source')
                         and ui(f,X+8,TOP+8,'<meta charset=cp866>')
                         and unicode_line(f,X+8+20*8,TOP+8,'Привет'))
            desktop.key('ctrl-w')
            address(f'http://10.0.2.2:{peer.server_port}/actions')
            title('Link actions')
            context(X+24,TOP+33,1)
            title('Long target')
            assert window_request in peer.seen, peer.seen
            desktop.key('esc')
            title('Link actions')

            context(X+24,TOP+33,2)
            desktop.wait('long link copied to clipboard',
                         lambda f:ui(f,X+6,BOTTOM+1,'Link copied.','404040','eaeaea'))
            desktop.click(32,754)
            desktop.click(100,699)
            type_text('replace')
            desktop.key('ctrl-a')
            desktop.key('ctrl-v')
            desktop.key('home')
            type_text('webview ')
            desktop.key('ret')
            desktop.move(945,670)
            title('Long target')
            assert peer.seen.count(window_request) == 2, peer.seen
            desktop.key('esc')
            title('Link actions')

            desktop.click(32,754)
            desktop.click(100,699)
            type_text('term')
            desktop.key('ret')
            desktop.move(945,670)
            def shell_line(frame, value):
                return any(ui(frame,x,y+16*row,value,'e9edf2','10171f')
                           for x,y in ((204,234),(332,354)) for row in range(17))
            desktop.wait('Shell prompt for clipboard input',
                         lambda f:shell_line(f,'0:/> '))
            type_text('run /programs/webview.bin ')
            desktop.key('ctrl-v')
            desktop.key('ret')
            title('Long target')
            assert peer.seen.count(window_request) == 3, peer.seen
            desktop.key('esc')
            desktop.wait('Shell reports the long command exit',
                         lambda f:shell_line(f,'Exit status: 0'))
            desktop.key('esc')
            title('Link actions')

            context(X+24,TOP+14,3)
            until = time.monotonic()+15
            while time.monotonic() < until:
                volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
                try:
                    if volume.read('/Downloads/LINK.BIN') == b'WebView delegated download':
                        break
                except model['Fat32Error']:
                    pass
                time.sleep(.1)
            else:
                raise AssertionError(f'WebView download did not finish: {peer.seen}')
            assert download_request in peer.seen, peer.seen
            desktop.key('esc')
            title('Link actions')
            address('https://example.test')
            desktop.wait('explicit HTTPS status',lambda f:ui(f,X+6,BOTTOM+1,'HTTPS transport unavailable.','404040','eaeaea'))
        finally:
            peer.shutdown()
    print('PASS: Welcome HTML, tables, PNG/JPEG/GIF, embedded and lazy images, inline styles, '
          'plain text, encodings, source tabs, shortcuts, iframe links, link actions and history')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('--wheel-only',action='store_true')
    ap.add_argument('--prepare',action='store_true')
    args = ap.parse_args()
    if args.prepare:
        prepare(args.art)
    else:
        check(args.art, args.wheel_only)

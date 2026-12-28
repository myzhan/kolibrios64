#!/usr/bin/env python3
"""Open the original Welcome HTML, compare stock assets and browse a local HTTP site."""
from contextlib import contextmanager
from html import escape
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import argparse
import base64
import io
import runpy
import socket
import tempfile
import threading
import time
import zipfile
from PIL import Image
import media_hid
from fixture_manifest import fixture_manifest

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']
X, Y = 132, 80
TOP, BOTTOM = Y+65, Y+519
keys = {':':'shift-semicolon','/':'slash','.':'dot',' ':'spc','-':'minus'}
FONT = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
CJK_FONT = (ROOT/'user/charsets/fonts/CJK16.RAW').read_bytes()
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
               b'<w:t xml:space="preserve"> Plain</w:t></w:r>'
               b'<w:r><w:rPr><w:vertAlign w:val="superscript"/></w:rPr><w:t>2</w:t></w:r>'
               b'<w:r><w:rPr><w:vertAlign w:val="subscript"/></w:rPr><w:t>3</w:t></w:r></w:p>'
               b'<w:p><w:pPr><w:jc w:val="right"/></w:pPr><w:r><w:t>Right</w:t></w:r></w:p>'
               b'<w:tbl><w:tblGrid><w:gridCol w:w="1000"/><w:gridCol w:w="2000"/>'
               b'<w:gridCol w:w="1000"/></w:tblGrid>'
               b'<w:tr><w:tc><w:p><w:r><w:t>Left</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Middle</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Edge</w:t></w:r></w:p></w:tc></w:tr>'
               b'<w:tr><w:tc><w:tcPr><w:gridSpan w:val="2"/></w:tcPr>'
               b'<w:p><w:r><w:t>Merged</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Aligned</w:t></w:r></w:p></w:tc></w:tr>'
               b'</w:tbl><w:p><w:r><w:t>After the Word table</w:t></w:r></w:p>'
               b'<w:tbl><w:tr><w:tc><w:tbl><w:tblGrid><w:gridCol w:w="1"/><w:gridCol w:w="2"/></w:tblGrid>'
               b'<w:tr><w:tc><w:p><w:r><w:t>Inner</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Next</w:t></w:r></w:p></w:tc></w:tr></w:tbl>'
               b'<w:p><w:r><w:t>Back</w:t></w:r></w:p></w:tc>'
               b'<w:tc><w:p><w:r><w:t>Outer</w:t></w:r></w:p></w:tc></w:tr></w:tbl></w:body></w:document>')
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


LONG_PAGE = 'page'+('я'*120)+'.htm'
SHORTER_PAGE = 'page'+('я'*119)+'.htm'


CONVERTED_COLOR = (198, 103, 47)


@contextmanager
def converter_fixture():
    class Converter(BaseHTTPRequestHandler):
        def do_GET(self):
            seed = self.path == '/gallery'
            if seed:
                body = (b'<title>Converted</title>'
                        b'<img src="https://source.test/a.SVG?x=+&amp;v=7" width=200 style="height:48px">'
                        b'<img src="https://source.test/photo.webp" width=100 height=40>')
            elif self.headers.get('Cookie'):
                self.send_error(400)
                return
            elif self.path == '/get?url=https://source.test/a.SVG%3Fx%3D%2B%26v%3D7&output=png&w=200&h=48&fit=inside':
                out = io.BytesIO()
                Image.new('RGB',(72,48),CONVERTED_COLOR).save(out,'PNG')
                body = out.getvalue()
            elif self.path == '/get?url=https://source.test/photo.webp&output=jpg&w=100':
                body = jpeg((100,40),HTTP_JPEG_COLOR)
            else:
                self.send_error(404)
                return
            self.send_response(200)
            if seed:
                self.send_header('Set-Cookie','private=gallery')
            self.send_header('Content-Length',str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self,*args):
            pass

    with ThreadingHTTPServer(('127.0.0.1',0),Converter) as server:
        worker = threading.Thread(target=server.serve_forever,daemon=True)
        worker.start()
        try:
            yield server.server_port
        finally:
            server.shutdown()
            worker.join()


def prepare(disk, converter_port=None):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    adam_rgb = runpy.run_path(str(Path(__file__).with_name('check-kiv-png.py')))['adam_rgb']
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with Image.open(ROOT / 'user/webview/signs.png') as signs:
        width = signs.width
        pixels = list(map(bytes, signs.convert('RGB').getdata()))
    with tempfile.TemporaryDirectory() as directory:
        if converter_port:
            ini = next(k for k in manifest if k.upper() == '/SETTINGS/APP.INI')
            config = Path(directory)/'webview.ini'
            original = Path(manifest[ini]).read_text()
            assert 'image_converter=' in original
            config.write_text(original.replace('image_converter=',f'image_converter=http://10.0.2.2:{converter_port}/get?url=',1))
            manifest[ini] = config
        path = Path(directory) / 'signs.png'
        path.write_bytes(adam_rgb([pixels[i:i+width] for i in range(0, len(pixels), width)]))
        manifest['/RES/SYSTEM/SIGNS.PNG'] = path
        fonts = Path(directory)/'FONTS.HTM'
        fonts.write_text('<title>Font sizes</title><small>АБ</small>Text'
                         '<font size="5">W</font><span style="font-size:18px">M</span>'
                         'End<br>H<sub>2</sub>Ox<sup>3</sup><br>'
                         '<a href="/testjpg.htm"><sub>Go</sub></a>',encoding='utf-8')
        manifest['/FONTS.HTM'] = fonts
        local_jpeg = Path(directory) / 'LOCAL.JPG'
        local_jpeg.write_bytes(jpeg((1024, 768), LOCAL_JPEG_COLOR, progressive=True))
        broken_jpeg = Path(directory) / 'BROKEN.JPG'
        broken_jpeg.write_bytes(b'\xff\xd8\xff\xdb\x00\x43\x00\x01')
        html = Path(directory) / 'TESTJPG.HTM'
        html.write_bytes(b'<title>Local JPEG</title><body><img src="BROKEN.JPG" alt="Unavailable">'
                         b'<img src="LOCAL.JPG"></body>')
        for asset in (local_jpeg, broken_jpeg, html):
            manifest['/' + asset.name] = asset
        local_sheet = Path(directory) / 'LAYOUT.CSS'
        local_sheet.write_bytes(b'\xef\xbb\xbf@import "CSS/CHILD.CSS" screen;'
                                b'@media screen and (min-width:40em){.side {text-align:right} #target {background:green}}')
        child_sheet = Path(directory) / 'CHILD.CSS'
        child_sheet.write_bytes(b'@import url("HIDE.CSS"); .side {text-align:left}')
        hide_sheet = Path(directory) / 'HIDE.CSS'
        hide_sheet.write_bytes(b'.gone {display:none}')
        manifest['/CSS/CHILD.CSS'] = child_sheet
        manifest['/CSS/HIDE.CSS'] = hide_sheet
        manifest['/LAYOUT.CSS'] = local_sheet
        styles = Path(directory) / 'STYLES.HTM'
        styles.write_bytes(b'<title>Page styles</title><body text=blue bgcolor=#f1f2f3>'
                           b'<ol><li>First</li><li>Second</li></ol><hr color=green>'
                           b'<div class="gone"><div>Invisible</div>Also invisible</div>'
                           b'<div class="side"><span id="target" class="label other" style="color:blue">'
                           b'Right</span></div><p><del>Old</del></p></body>'
                           b'<link rel="stylesheet" href="LAYOUT.CSS" media="(height > 400px)">'
                           b'<style>'
                           b'body .side > span.label { color: red !important }'
                           b'#target { background: yellow } span {background:green}</style>')
        spacing = Path(directory)/'SPACE.HTM'
        spacing.write_bytes(b'<title>Text flow</title><span style="white-space:pre-wrap">A  B\r\nC\tD</span>'
                            b'<br><table cellspacing=0 cellpadding=0 width=160 style="table-layout:fixed"><tr><td nowrap>1234567890CUT</td><td>Safe</td></tr></table>End'
                            b'<table cellspacing=0 cellpadding=0 width=301 style="table-layout:fixed"><tr><td colspan=2>Group<td>Third<tr><td>A<td>B<td>C</table>'
                            b'<table cellspacing=0 cellpadding=0 width=300 style="table-layout:fixed"><tr><td rowspan=2 colspan=2>One<br>Two<br>Three<td>Side'
                            b'<tr><td>Below<tr><td width=60>A<td width=120>B<td>C</table>Done'
                            b'<table width=200><tr><td>Pad<td>Gap<tr><td colspan=2>Wide</table>Last'
                            b'<table width=200 border=2 bgcolor=red style="table-layout:fixed;border-right-color:blue;border-bottom-color:#123456">'
                            b'<td style="border-right:1px solid #abc">A<br>B<br>C<td bgcolor=lime>Middle</table>'
                            b'<table cellspacing=0 cellpadding=0 width=180><td>ABCDEFGHI<td>XYZ</table>'
                            b'<table cellspacing=0 cellpadding=0><td><table cellspacing=0 cellpadding=0>'
                            b'<td>A<small>BC</small>D<td style="width:56px">Inner</table><td>Next</table>')
        manifest['/SPACE.HTM'] = spacing
        tables = Path(directory) / 'TABLES.HTM'
        tables.write_bytes(b'<title>Table layout</title><div align=center><table cellspacing=0 cellpadding=0 width=400>'
                           b'<tr><td colspan=2>Even left<!-- <td> -->'
                           b'<script>"<td width=1>"</script><td>Even right</tr>'
                           b'<tr><td width=25%>Quarter<td width=100>Fixed<td>Remaining'
                           b'<tr><th colspan=2><span style="font-weight:normal">Header</span><td>Row end'
                           b'<tr><td colspan=2>Lead<table cellspacing=0 cellpadding=0 width=100% style="table-layout:fixed"><tr><td>Nested left<td>Nested right</tr></table>'
                           b'<span style="color:red">Tail<td>Outer second</tr>'
                           b'</table></div>After table'
                           b'<table width=200 cellspacing=0 cellpadding=0 style="table-layout:fixed">'
                           b'<thead hidden><tr><td>Skip</td></tr></thead>'
                           b'<tbody class=band valign=bottom bgcolor=lime><tr height=42><td>Left<td>Right</tbody>'
                           b'</table>Restored<style>tbody.band > tr > td{padding-inline:4px;padding-block:2px;color:blue}</style>'
                           b'<blockquote style="margin-block:0;line-height:31px">Quote<br>Again</blockquote>'
                           b'<dl style="margin:0"><dt>Term<dd>Meaning</dl>End'
                           b'<div style="box-sizing:border-box;width:120px;margin:0 auto 12px;'
                           b'padding:4px;border:2px solid red;background:lime">Box</div>'
                           b'<div style="margin-top:8px">After box</div>')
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
        sized = Path(directory) / 'SIZED.HTM'
        sized.write_bytes(b'<title>Image sizing</title>'
                          b'<img src="data:image/png;base64,bad" srcset=" LOCAL.GIF 1x, wrong.gif 2x" width=48>'
                          b'<img data-lazy-src="LOCAL.GIF.webp?size=2" height=24 src="wrong">'
                          b'<img data-original="LOCAL.GIF" width=20 height=12 style="width:50%;height:48px">'
                          b'<img class="thumb" data-srcset="LOCAL.GIF, wrong.gif" width=192 height=96>After'
                          b'<style>img.thumb { max-width:96px }</style>')
        manifest['/SIZED.HTM'] = sized
        flow = Path(directory)/'FLOW.HTM'
        flow.write_bytes(b'<title>Image flow</title>Left<img alt="" width=32 height=20>Right'
                         b'<img src="LOCAL.GIF" style="display:block;width:96px;height:48px">'
                         b'<img src="LOCAL.GIF" width=32 height=16 align=top>'
                         b'<img src="LOCAL.GIF" width=32 height=16 style="vertical-align:middle">'
                         b'<img src="LOCAL.GIF" width=32 height=16 style="vertical-align:bottom">'
                         b'<img src="LOCAL.GIF" width=612 height=80>Wrap')
        manifest['/FLOW.HTM'] = flow
        floats = Path(directory)/'FLOAT.HTM'
        floats.write_bytes(b'<title>Float layout</title>A<img align=left src="LOCAL.GIF" style="margin-right:8px">'
                           b'<img src="LOCAL.GIF" style="float:right;height:76px;width:96px">'
                           b'B<br>C<br clear=left>D<br style="clear:both">E<br>'
                           b'<img alt="" style="float:left;width:100%;height:24px"><hr color="#008000">'
                           b'<div style="float:left;height:38px;padding:4px;background:lime">Left</div>'
                           b'<table align=right width=96 cellspacing=0 cellpadding=0><tr>'
                           b'<td height=57 bgcolor=yellow>Right</td></tr></table>'
                           b'Wrap<br>Next<br clear=left>Lower<br clear=both>Clear')
        manifest['/FLOAT.HTM'] = floats
        bands = Path(directory)/'BANDS.PNG'
        stripes = Image.new('RGB',(80,40),(211,55,42))
        stripes.paste((35,82,190),(40,0,80,40))
        stripes.save(bands)
        fit = Path(directory)/'FIT.HTM'
        fit.write_bytes(b'<title>Object fit</title>'
                        b'<style>img{width:40px;height:40px;object-fit:cover}'
                        b'.left{object-position:left}[data-side="r=1"]{object-position:right}'
                        b'.inside{object-fit:contain;object-position:bottom}</style>'
                        b'<!-- <img src="wrong"> -->'
                        b'<img title="Next >>" SRC = "BANDS.PNG" class=left>'
                        b'<img alt=it\'s DATA-SIDE=r=1 src=BANDS.PNG>'
                        b'<a HREF = "/styles.htm" href="wrong.htm"><img src="BANDS.PNG" class=inside></a>End')
        manifest['/BANDS.PNG'] = bands
        manifest['/FIT.HTM'] = fit
        selection = Path(directory)/'SELECT.HTM'
        selection.write_text('<meta charset="utf-8"><title>Selection</title>'
                             '<a href="wrong.htm">Pick</a>&nbsp;me<br>pick again<br>Привет ПРИВЕТ')
        manifest['/SELECT.HTM'] = selection
        manifest['/LOCAL.GIF'] = local_gif
        manifest['/INLINE.HTM'] = inline
        pages = {
            'CJK.HTM': ('<meta charset="utf-8"><title>中文</title>A中文B<a href="child.htm">页</a>').encode(),
            'FOLD.HTM': (b'<title>Fold</title><details><summary>Options</summary>'
                         b'<input name=q size=8></details>After'),
            'RADIO.HTM': (b'<title>Switches</title><form><input type=radio name=r checked>'
                          b'<input type=radio name=r disabled><input type=radio name=r>'
                          b'<input type=radio checked><input type=radio>'
                          b'<input type=checkbox id=t><label for=t><img src="LOCAL.GIF" width=32 height=20></label>'
                          b'<input type=submit value=Go></form>'),
            'FIELDS.HTM': (b'<title>Fields</title><form><input name=q size=8>'
                           b'<input type=password name=p size=8>'
                           b'<input id=opt type=checkbox><label for=opt>First</label>'
                           b'<label>Other<input type=checkbox></label></form>'),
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
            'HOVER.HTM': (b'<title>Hover fixture</title><body alink="#127654">'
                          b'<a href="child.htm">Follow this link</a>'),
            'FRAME.HTM': (b'<title>Frame fixture</title>'
                          b'<iframe src="child.htm">Unpainted fallback</iframe>After'),
            'CHILD.HTM': (b'<title>Frame child</title>Child content' + b'<br>'*40
                          + b'<a id="arrival">Anchor reached</a>' + b'<br>'*28),
            'LINKED.HTM': (b'<title>Linked image</title><center>L<a href="child.htm#arrival">'
                           b'<img src="data:image/png;base64,' + base64.b64encode(png.getvalue())
                           + b'"></a>R</center>'),
            'IMGFOCUS.HTM': (b'<title>Image focus</title>' + b'<br>'*45
                             + b'<center><a href="child.htm#arrival">'
                             + b'<img src="data:image/png;base64,' + base64.b64encode(png.getvalue())
                             + b'"></a></center>' + b'<br>'*40),
            'PAGE.URL': b'\xef\xbb\xbf[InternetShortcut]\r\nURL=/frame.htm\r\n',
            'HISTORY.URL': b'[InternetShortcut]\r\nURL=WebView:history\r\n',
            'LOOP.URL': b'[InternetShortcut]\nURL=/loop.url\n',
        }
        for i in range(9):
            pages[f'H{i}.HTM']=f'<title>Visit {i}</title><a href="/h{i+1}.htm">Next visit</a>'.encode()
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
        # Exceed a 2 KiB history slot without creating long host filenames.
        base = '/' + '/'.join(str(i)+'d'*210 for i in range(10))
        deep = base + '/nested/start page.htm'
        assert 2048 < len(deep) < 4096
        start = Path(directory)/'deep.htm'
        start.write_text('<title>Deep entry</title><a href="file://'+
                         deep.replace(' ', '%20')+'?view=/test">Open deep page</a>')
        child = Path(directory)/'child-page.htm'
        child.write_text('<title>Long path</title><a href="../word%201.docx">Open package</a>'
                         '<br><img src=".././local%20image.gif?size=1#preview">')
        for i, (name, label) in enumerate(((LONG_PAGE, 'Picked page'), (SHORTER_PAGE, 'Edited path'))):
            page = Path(directory)/f'picker{i}.htm'
            page.write_text(f'<title>{label}</title><p>{label}</p>')
            manifest['/'+name] = page
        manifest['/DEEP.HTM'] = start
        manifest[deep] = child
        manifest[base+'/local image.gif'] = local_gif
        manifest[base+'/word 1.docx'] = manifest['/WORD 1.DOCX']
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def ui(frame,x,y,value,ink='000000',bg='ffffff',rows=16):
    width = len(value)*24
    mask = h['runtime']['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
    at = 3*(1024*y+x)
    return all(frame[at+i*3072:at+i*3072+width] == mask[i*width:(i+1)*width] for i in range(rows))


CLASSIC = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()

def compact_line(frame, x, y, value):
    for row in range(9):
        at = 3*(1024*(y+row)+x)
        expected = b''.join((b'\0'*3 if CLASSIC[code*9+row] & (1<<bit) else b'\xff'*3)
                            for code in value.encode('cp866') for bit in range(6))
        if frame[at:at+len(expected)] != expected:
            return False
    return True


def tab_label(frame,index,text,count=2):
    width = 748//5 if count==5 else min(220,(748-22)//count)
    cells = sum(2 if 0x3000 <= ord(c) < 0xa000 else 1 for c in text)
    left = X + index*width + (width-13-8*cells)//2
    return unicode_line(frame,left,Y+47,text)


def unicode_line(frame, x, y, value, fg=bytes(3), bg=b"\xff"*3):
    def glyph(character, row, column):
        if 0x3000 <= ord(character) < 0xa000:
            offset = (ord(character)-0x3000)*32+row*2
            return CJK_FONT[offset+column//8] & (0x80 >> (column%8))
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
        expected = b''.join(fg if glyph(character, row, column) else bg
                            for character in value for column in range(16 if 0x3000 <= ord(character) < 0xa000 else 8))
        start = 3*(1024*(y+row)+x)
        if frame[start:start+len(expected)] != expected:
            return False
    return True


def check(art, wheel_only=False, converter_port=None):
    if not wheel_only:
        media_hid.ready(art)
    desktop = h['Desktop'](art)
    model = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    def type_text(value):
        for c in value:
            desktop.key(keys.get(c,c))
    def title(value):
        desktop.wait('WebView tab '+value, lambda f:tab_label(f,0,value))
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
    # Exercise the real Welcome document, including a held drag outside
    # the gutter. Read the thumb on its left edge, away from the pointer.
    track = X+748-16
    def thumb(frame):
        return [y for y in range(TOP,BOTTOM)
                if frame[3*(1024*y+track+2):3*(1024*y+track+3)]==b'\xb5'*3]
    def start_thumb(frame):
        rows = thumb(frame)
        if rows and rows[0]==TOP and rows[-1]<BOTTOM-50:
            return len(rows)
    height = desktop.wait('Welcome scrollbar at top',start_thumb)
    desktop.move(track+11, TOP+3)
    h['runtime']['monitor'](art,'mouse_button 1')
    try:
        time.sleep(.15)
        desktop.move(track-24, TOP+45)
        desktop.wait('held thumb follows original grip away from the track',
                     lambda f:thumb(f)==list(range(TOP+42,TOP+42+height)))
        desktop.move(track-24, BOTTOM+4)
        desktop.wait('held drag clamps to the last row',
                     lambda f:thumb(f)==list(range(BOTTOM-height,BOTTOM)) and not welcome(f))
    finally:
        h['runtime']['monitor'](art,'mouse_button 0')
    time.sleep(.15)
    desktop.move(track-30, TOP+10)
    desktop.wait('release stops scrolling',lambda f:thumb(f)==list(range(BOTTOM-height,BOTTOM)))
    desktop.drag((track+10,BOTTOM-4),(track+10,TOP-3))
    desktop.move(track-24, TOP+10)
    desktop.wait('drag restores page heading',lambda f:start_thumb(f)==height and welcome(f))
    print('PASS: WebView scrollbar grip, held drag, release and both ends')
    if wheel_only:
        print('PASS: USB wheel scrolls the Welcome page in both directions')
        return
    # The address field uses byte indices but selects complete glyphs.
    ax,ay = X+123,Y+14
    desktop.key('f6')
    type_text('abcde')
    desktop.drag((ax+8,ay+6),(ax+32,ay+6))
    desktop.move(945,670)
    desktop.wait('select only the middle of the address',
                 lambda f:ui(f,ax,ay,'a') and ui(f,ax+8,ay,'bcd','ffffff','266dd3')
                 and ui(f,ax+32,ay,'e'))
    for key in ('ctrl-x','end'):
        desktop.key(key)
    desktop.wait('cut only selected URL bytes', lambda f:ui(f,ax,ay,'ae'))
    for key in ('shift-left','ctrl-v','end'):
        desktop.key(key)
    desktop.wait('paste replaces a backward selection',lambda f:ui(f,ax,ay,'abcd'))
    for key in ('left','shift-home','ctrl-c','delete','end','ctrl-v'):
        desktop.key(key)
    desktop.wait('copy a prefix and move it after the suffix',lambda f:ui(f,ax,ay,'dabc'))
    for key in ('home','right','shift-end','x'):
        desktop.key(key)
    desktop.wait('typing replaces a suffix',lambda f:ui(f,ax,ay,'dx'))
    desktop.key('esc')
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
            # block_finish_document adds one trailing line, then the 8px page margin.
            top=BOTTOM-(19+8)-height
            for off in range(-3,4):
                if all(h['pixels'](frame,[(X+8+(sx//2*width+399)//400, top+off+(sy//2*height+299)//300)])[0]==pix
                       for sx,sy,pix in candidates):
                    return True
        return False
    desktop.wait('actual inline PNG from the distribution',image_visible)
    desktop.key('ctrl-f')
    type_text('Floppy'.lower())
    desktop.key('ret')
    fx,fy=X+87,Y+536-27+6
    def find_status(index):
        expected='not found' if index=='0/0' else index.replace('/',' / ')
        desktop.wait('find '+index,lambda f:ui(f,X+383,fy,expected,'222222','eaeaea'))
    find_status('2/2')
    desktop.wait('query remains after Enter',lambda f:ui(f,fx,fy,'floppy'))
    desktop.key('ctrl-t')
    desktop.wait('independent new tab',lambda f:tab_label(f,1,'New tab'))
    desktop.key('shift-tab')
    title('Welcome notes')
    desktop.key('ctrl-tab')
    desktop.wait('return to the second tab',lambda f:tab_label(f,1,'New tab'))
    desktop.key('ctrl-h')
    desktop.wait('history belongs to the second tab',
                 lambda f:tab_label(f,1,'History')
                 and ui(f,X+8,TOP+27,'about:home','0000ff',rows=13)
                 and not ui(f,X+8,TOP+46,'/SYS/WELCOME.HTM','0000ff',rows=13))
    desktop.click(X+24,TOP+32)
    desktop.move(945,670)
    desktop.wait('history reopens the internal home page',lambda f:tab_label(f,1,'New tab'))
    desktop.key('ctrl-w')
    title('Welcome notes')
    # A fresh tab starts with about:home. Cross multiple block growth
    # boundaries, then check pages and back/forward after the old limit.
    desktop.key('ctrl-t')
    def second(label):
        desktop.wait('history tab '+label,lambda f:tab_label(f,1,label))
    second('New tab')
    address('/h0.htm')
    second('Visit 0')
    for i in range(1,9):
        desktop.click(X+20,TOP+14)
        desktop.move(945,670)
        second('Visit '+str(i))
    address('/h8.htm')
    desktop.key('ctrl-left')
    second('Visit 7')
    desktop.key('ctrl-right')
    second('Visit 8')
    desktop.key('ctrl-h')
    second('History')
    def history_line(frame,i,value):
        return ui(frame,X+8,TOP+27+19*i,value,'0000ff',rows=13)
    def newest(f):
        return history_line(f,0,'Older visits') and history_line(f,1,'/h2.htm') and history_line(f,7,'/h8.htm')
    def oldest(f):
        return history_line(f,0,'about:home') and history_line(f,2,'/h1.htm') and history_line(f,3,'Newer visits')
    def visit_row(i):
        desktop.click(X+24,TOP+32+19*i)
        desktop.move(945,670)
    desktop.wait('newest history slice',newest)
    visit_row(0)
    desktop.wait('earliest visits retained',oldest)
    visit_row(3)
    desktop.wait('newer visits without recording the pager',newest)
    visit_row(0)
    desktop.wait('return to older slice',oldest)
    visit_row(1)
    second('Visit 0')
    desktop.key('ctrl-left')
    desktop.wait('history restores page after back',oldest)
    desktop.key('ctrl-left')
    second('Visit 8')
    for i in reversed(range(8)):
        desktop.key('ctrl-left')
        second('Visit '+str(i))
    desktop.key('ctrl-left')
    second('New tab')
    desktop.key('ctrl-w')
    title('Welcome notes')
    address('/history.url')
    title('History')
    desktop.wait('Internet Shortcut opens formatted browser history',
                 lambda f:ui(f,X+8,TOP+27,'/SYS/WELCOME.HTM','0000ff',rows=13))
    desktop.key('ctrl-left')
    title('Welcome notes')
    media_hid.key(desktop, 'ac_forward')
    title('History')
    media_hid.key(desktop, 'ac_back')
    title('Welcome notes')
    # Press and release before waiting for the next frame. Both edges
    # must survive, but only the press may traverse the tab history.
    old_position = tuple(desktop.cursor)
    desktop.move(X+320,TOP+120)
    qmp = runpy.run_path(str(Path(__file__).with_name('check-hot-angles.py')))['qmp']
    with socket.socket(socket.AF_UNIX) as connection:
        connection.settimeout(10)
        connection.connect(str(art/'qmp.sock'))
        with connection.makefile('rwb') as stream:
            stream.readline()
            qmp(stream,'qmp_capabilities')
            for button, page in (('extra','History'), ('side','Welcome notes')):
                for down in (True, False):
                    qmp(stream,'input-send-event',events=[
                        {'type':'btn','data':{'button':button,'down':down}}])
                title(page)
    desktop.move(*old_position)
    def run_browser(command):
        desktop.click(32,754)
        desktop.click(100,699)
        type_text(command)
        desktop.key('ret')
        desktop.move(945,670)
    run_browser('/sys/network/webview /h0.htm')
    desktop.wait('same image under the system alias joins WebView',
                 lambda f:tab_label(f,1,'Visit 0'))
    run_browser('webview /h1.htm')
    desktop.wait('a second forwarded address opens another tab',
                 lambda f:tab_label(f,2,'Visit 1',3))
    desktop.key('ctrl-w')
    desktop.wait('previous forwarded page survives',lambda f:tab_label(f,1,'Visit 0'))
    desktop.key('ctrl-w')
    title('Welcome notes')
    run_browser('webview -source /h0.htm')
    title('Page source')
    desktop.wait('independent source launch shows HTML markup',
                 lambda f:ui(f,X+8,TOP+8,'<title>Visit 0</title>'))
    desktop.key('esc')
    title('Welcome notes')
    run_browser('webview -new /h1.htm')
    title('Visit 1')
    desktop.key('esc')
    title('Welcome notes')
    desktop.key('ctrl-n')
    title('New tab')
    desktop.key('esc')
    title('Welcome notes')
    desktop.key('ctrl-e')
    desktop.wait('WebView opens the shared settings in CEdit',
                 lambda f:ui(f,158,150,'APP.INI','000000','ffffff'))
    desktop.key('ctrl-w')
    title('Welcome notes')
    desktop.key('ctrl-j')
    desktop.wait('Download Manager opened from WebView',
                 lambda f:ui(f,195,258,'Ready to download ^_^','000000','eaeaea'))
    desktop.key('esc')
    title('Welcome notes')

    desktop.click(X+724,Y+20)
    desktop.click(X+590,Y+246)
    desktop.wait('Download Manager from the main menu',
                 lambda f:ui(f,195,258,'Ready to download ^_^','000000','eaeaea'))
    desktop.key('esc')
    title('Welcome notes')

    address('/fonts.htm')
    title('Font sizes')
    desktop.wait('compact Cyrillic and nested HTML and CSS sizes',
                 lambda f:compact_line(f,X+8,TOP+26,'АБ') and ui(f,X+20,TOP+21,'Text')
                 and ui(f,X+80,TOP+21,'End'))
    desktop.wait('HTML script placement and baseline restoration',
                 lambda f:ui(f,X+8,TOP+40,'H') and compact_line(f,X+16,TOP+48,'2')
                 and ui(f,X+22,TOP+40,'Ox') and compact_line(f,X+38,TOP+41,'3'))
    desktop.click(X+18,TOP+74)
    title('Local JPEG')
    desktop.wait('progressive JPEG after a broken image', lambda f:color_sample(f, LOCAL_JPEG_COLOR))
    address('/inline.htm')
    title('Inline assets')
    desktop.wait('invalid base64 displays alternate text', lambda f:ui(f,X+8,TOP+37,'Missing'))
    desktop.wait('local GIF and embedded GIF/PNG', lambda f:all(
        color_sample(f, color) for color in (LOCAL_GIF_COLOR, INLINE_GIF_COLOR, INLINE_PNG_COLOR)))
    address('/sized.htm')
    title('Image sizing')
    desktop.wait('responsive image sources and explicit dimensions',
                 lambda f:h['pixels'](f,[(X+20,TOP+40),(X+75,TOP+40),
                                         (X+300,TOP+28),(X+512,TOP+28)]) == (LOCAL_GIF_COLOR,)*4
                 and ui(f,X+560,TOP+37,'After'))
    def auxiliary(x, y, button=2):
        desktop.move(x, y)
        for state in (button, 0):
            h['runtime']['monitor'](art, f'mouse_button {state}')
            time.sleep(.15)

    auxiliary(X+20,TOP+40)
    desktop.move(945,670)
    desktop.wait('standalone image menu',lambda f:
                 ui(f,X+28,TOP+43,'Open image','000000','c8def7')
                 and ui(f,X+28,TOP+65,'Save image','707070','f2f2f2')
                 and ui(f,X+28,TOP+87,'Copy image address','000000','f2f2f2'))
    desktop.key('up')
    desktop.key('ret')
    desktop.wait('copy selected srcset image',lambda f:ui(f,X+6,BOTTOM+1,'Link copied.','404040','eaeaea'))
    desktop.key('f6')
    desktop.key('ctrl-v')
    desktop.wait('resolved local image URL',lambda f:ui(f,X+123,Y+14,'/LOCAL.GIF'))
    desktop.key('esc')
    address('/flow.htm')
    title('Image flow')
    desktop.wait('decorative box, block break, vertical alignment and word wrap',
                 lambda f:ui(f,X+8,TOP+9,'Left') and ui(f,X+72,TOP+9,'Right')
                 and ui(f,X+8,TOP+156,'Wrap')
                 and h['pixels'](f,[(X+28,TOP+52),(X+24,TOP+84),(X+56,TOP+116),
                                    (X+88,TOP+148),(X+400,TOP+120)])==(LOCAL_GIF_COLOR,)*5)
    address('/float.htm')
    title('Float layout')
    desktop.wait('opposite image floats and selective clearance',
                 lambda f:ui(f,X+112,TOP+8,'AB') and ui(f,X+112,TOP+27,'C')
                 and ui(f,X+8,TOP+56,'D') and ui(f,X+8,TOP+84,'E')
                 and h['pixels'](f,[(X+28,TOP+32),(X+680,TOP+60),(X+24,TOP+135)])
                 == (LOCAL_GIF_COLOR,LOCAL_GIF_COLOR,(0,128,0)))
    desktop.wait('text wraps between a block and a table and clears each side', lambda f:
                 ui(f,X+12,TOP+150,'Left','000000','00ff00')
                 and ui(f,X+632,TOP+165,'Right','000000','ffff00')
                 and ui(f,X+48,TOP+146,'Wrap') and ui(f,X+48,TOP+165,'Next')
                 and ui(f,X+8,TOP+184,'Lower') and ui(f,X+8,TOP+203,'Clear'))
    if converter_port:
        address(f'10.0.2.2:{converter_port}/gallery')
        title('Converted')
        desktop.wait('fitted SVG and WebP conversion without cookies',lambda f:
                     h['pixels'](f,[(X+78,TOP+10),(X+81,TOP+10)]) == (CONVERTED_COLOR,(255,255,255))
                     and color_sample(f,HTTP_JPEG_COLOR))
    address('/fit.htm')
    title('Object fit')
    red,blue,white = (211,55,42),(35,82,190),(255,255,255)
    desktop.wait('left and right crops and bottom-aligned contain',
                 lambda f:h['pixels'](f,[(X+9,TOP+8),(X+47,TOP+47),(X+48,TOP+8),(X+87,TOP+47),
                                         (X+90,TOP+27),(X+90,TOP+28),(X+127,TOP+47)])
                 == (red,red,blue,blue,white,red,blue) and ui(f,X+128,TOP+29,'End'))
    # The transparent inset is still part of the link's image box.
    desktop.click(X+95,TOP+14)
    desktop.move(945,670)
    title('Page styles')
    desktop.wait('hanging list numbers and body text color', lambda f:
                 ui(f,X+28,TOP+27,'1.','0000ff','f1f2f3') and ui(f,X+48,TOP+27,'First','0000ff','f1f2f3')
                 and ui(f,X+28,TOP+46,'2.','0000ff','f1f2f3') and ui(f,X+48,TOP+46,'Second','0000ff','f1f2f3'))
    desktop.wait('horizontal rule color', lambda f:h['pixels'](f,[(X+16,TOP+92),(X+685,TOP+92)])
                 == ((0,128,0),(0,128,0)))
    desktop.wait('right-aligned CSS text and background', lambda f:ui(f,X+688,TOP+103,'Right','ff0000','ffff00'))
    desktop.wait('strike-through across letters', lambda f:h['pixels'](f,[(X+8,TOP+149),(X+16,TOP+149)])
                 == ((0,0,255),(0,0,255)))
    address('/space.htm')
    title('Text flow')
    desktop.wait('pre-wrap spacing and clipped nowrap cell', lambda f:
                 ui(f,X+8,TOP+8,'A  B') and ui(f,X+8,TOP+27,'C   D')
                 and ui(f,X+8,TOP+46,'1234567890Safe') and ui(f,X+8,TOP+65,'End')
                 and ui(f,X+209,TOP+84,'Third') and ui(f,X+109,TOP+103,'B') and ui(f,X+209,TOP+103,'C'))
    desktop.wait('rowspan shares later column widths and defers excess height', lambda f:
                 ui(f,X+8,TOP+122,'One') and ui(f,X+188,TOP+122,'Side')
                 and ui(f,X+188,TOP+150,'Below') and ui(f,X+8,TOP+160,'Three')
                 and ui(f,X+68,TOP+179,'B') and ui(f,X+188,TOP+179,'C')
                 and ui(f,X+8,TOP+198,'Done'))
    desktop.wait('default HTML table insets and column spacing', lambda f:
                 ui(f,X+11,TOP+220,'Pad') and ui(f,X+110,TOP+220,'Gap')
                 and ui(f,X+11,TOP+243,'Wide') and ui(f,X+8,TOP+265,'Last'))
    desktop.wait('table frame, inset and vertically centered second cell', lambda f:
                 ui(f,X+111,TOP+309,'Middle','000000','00ff00')
                 and h['pixels'](f,[(X+8,TOP+284),(X+10,TOP+286),(X+12,TOP+288)])
                 == ((119,119,119),(255,0,0),(153,153,153)))
    desktop.wait('independent right and bottom border colors', lambda f:
                 h['pixels'](f,[(X+106,TOP+300),(X+207,TOP+300),(X+18,TOP+352)])
                 == ((170,187,204),(0,0,255),(18,52,86)))
    desktop.wait('content-weighted HTML columns', lambda f: ui(f,X+143,TOP+353,'XYZ'))
    desktop.wait('nested HTML intrinsic widths', lambda f: ui(f,X+92,TOP+372,'Next'))
    address('/tables.htm')
    title('Table layout')
    desktop.wait('table widths, header alignment, and differing row lengths', lambda f:
                 ui(f,X+168,TOP+8,'Even left') and ui(f,X+368,TOP+8,'Even right')
                 and ui(f,X+168,TOP+27,'Quarter') and ui(f,X+268,TOP+27,'Fixed')
                 and ui(f,X+368,TOP+27,'Remaining')
                 and ui(f,X+244,TOP+46,'Header') and ui(f,X+368,TOP+46,'Row end'))
    desktop.wait('nested table stays in its cell and following text restores page margins', lambda f:
                 ui(f,X+168,TOP+65,'Lead') and ui(f,X+368,TOP+84,'Outer second')
                 and ui(f,X+168,TOP+84,'Nested left') and ui(f,X+268,TOP+84,'Nested right')
                 and ui(f,X+168,TOP+103,'Tail','ff0000') and ui(f,X+8,TOP+122,'After table'))
    desktop.wait('row group visibility, logical padding, baseline and style restoration', lambda f:
                 ui(f,X+12,TOP+162,'Left','0000ff','00ff00')
                 and ui(f,X+112,TOP+162,'Right','0000ff','00ff00')
                 and ui(f,X+8,TOP+183,'Restored'))
    desktop.wait('line spacing and implicit definition closure', lambda f:
                 ui(f,X+56,TOP+208,'Quote') and ui(f,X+56,TOP+239,'Again')
                 and ui(f,X+8,TOP+264,'Term') and ui(f,X+48,TOP+283,'Meaning')
                 and ui(f,X+8,TOP+302,'End'))
    desktop.wait('centered CSS box, painted sides and collapsed vertical margins', lambda f:
                 ui(f,X+314,TOP+327,'Box','000000','00ff00')
                 and ui(f,X+8,TOP+364,'After box')
                 and h['pixels'](f,[(X+308,TOP+330),(X+400,TOP+330),(X+427,TOP+330)])
                 == ((255,0,0),(0,255,0),(255,0,0)))
    address('/select.htm')
    title('Selection')
    desktop.drag((X+9,TOP+13),(X+64,TOP+13))
    desktop.move(945,670)
    desktop.wait('drag from link selects without opening it',
                 lambda f:ui(f,X+48,TOP+8,'me','ffffff','266dd3'))
    desktop.key('ctrl-c')
    desktop.key('f6')
    desktop.key('ctrl-v')
    desktop.wait('copied nonbreaking space becomes a plain space',
                 lambda f:ui(f,X+123,Y+14,'Pick me'))
    desktop.key('esc')
    desktop.drag((X+40,TOP+33),(X+8,TOP+33))
    desktop.move(945,670)
    desktop.wait('backward selection',lambda f:ui(f,X+8,TOP+27,'pick','ffffff','266dd3'))
    desktop.move(X+18,TOP+31)
    for state in (2,0):
        h['runtime']['monitor'](art,f'mouse_button {state}')
        time.sleep(.15)
    desktop.move(945,670)
    desktop.wait('selected text context menu',
                 lambda f:ui(f,X+26,TOP+35,'Copy      Ctrl+C','000000','c8def7'))
    desktop.key('ret')
    desktop.wait('selection copied',lambda f:ui(f,X+6,BOTTOM+1,'Selection copied.','404040','eaeaea'))
    desktop.key('ctrl-f')
    desktop.key('ctrl-v')
    find_status('1/2')
    desktop.wait('other hits highlighted',lambda f:ui(f,X+8,TOP+27,'pick','000000','ffef88'))
    desktop.key('shift-f3')
    find_status('2/2')
    desktop.wait('previous match wraps',lambda f:ui(f,X+8,TOP+27,'pick','000000','ffac44'))
    desktop.key('left')
    find_status('2/2')
    desktop.click(X+362,fy+6)
    desktop.move(945,670)
    find_status('1/2')
    desktop.click(X+340,fy+7)
    desktop.move(945,670)
    find_status('2/2')
    desktop.click(X+300,TOP+50)
    desktop.move(X+15,TOP+12)
    desktop.wait('hover leaves unfocused query visible',lambda f:ui(f,fx,fy,'pick'))
    desktop.key('ctrl-f')
    find_status('2/2')
    desktop.key('shift-ret')
    find_status('1/2')
    desktop.click(X+13,fy+5)
    desktop.move(945,670)
    desktop.wait('close clears highlights',lambda f:ui(f,X+8,TOP+27,'pick again'))
    desktop.key('f3')
    desktop.wait('F3 opens empty bar',lambda f:ui(f,X+32,fy,'Find:','222222','eaeaea'))
    long_query='abcdefghijklmnopqrstuvwxyz0123456789'
    type_text(long_query)
    desktop.wait('find box scrolls to caret',lambda f:ui(f,fx,fy,long_query[-28:]))
    desktop.key('ctrl-a')
    type_text('pickzz')
    find_status('0/0')
    desktop.drag((fx+48,fy+6),(fx+32,fy+6))
    desktop.move(945,670)
    desktop.wait('select the find suffix in reverse',
                 lambda f:ui(f,fx,fy,'pick')
                 and ui(f,fx+32,fy,'zz','ffffff','266dd3'))
    desktop.key('ctrl-x')
    find_status('1/2')
    desktop.key('ctrl-v')
    find_status('0/0')
    for key in ('home','shift-right','shift-right','ctrl-c','end','shift-left','shift-left','ctrl-v'):
        desktop.key(key)
    desktop.wait('paste a prefix over the selected find suffix',
                 lambda f:ui(f,fx,fy,'pickpi'))
    for key in ('left','left','shift-end','delete'):
        desktop.key(key)
    find_status('1/2')
    desktop.key('esc')
    desktop.drag((X+8,TOP+52),(X+56,TOP+52))
    desktop.key('ctrl-c')
    desktop.key('ctrl-f')
    desktop.key('ctrl-v')
    find_status('1/2')
    desktop.key('esc')
    desktop.key('ctrl-a')
    desktop.move(945,670)
    desktop.wait('select all includes second line',
                 lambda f:ui(f,X+8,TOP+27,'pick again','ffffff','266dd3'))
    desktop.key('ctrl-c')
    desktop.key('f6')
    desktop.key('ctrl-v')
    desktop.wait('multiline clipboard rejected by the single-line address field',
                 lambda f:ui(f,X+6,BOTTOM+1,'Paste needs a single line that fits the address bar.','404040','eaeaea'))
    type_text('abc')
    desktop.key('shift-left')
    desktop.key('ctrl-v')
    desktop.wait('rejected multiline paste keeps the selected URL range',
                 lambda f:ui(f,ax,ay,'ab') and ui(f,ax+16,ay,'c','ffffff','266dd3'))
    desktop.key('esc')
    # Ordinary text and blank space share the original rmb_menu. Use a
    # known previous page to check both history directions.
    address('/h0.htm')
    title('Visit 0')
    address('/testtext.txt')
    desktop.wait('local plain text preserves tags and entities', lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>')
                 and ui(f,X+8,TOP+27,'&amp; text'))
    def page_menu():
        x,y=X+300,TOP+60
        auxiliary(x,y)
        desktop.move(945,670)
        desktop.wait('page menu with shortcut labels',lambda f:
                     ui(f,x+8,y+3,'Back','000000','c8def7')
                     and ui(f,x+128,y+3,'Ctrl+<','000000','c8def7')
                     and ui(f,x+8,y+25,'Forward','000000','f2f2f2')
                     and ui(f,x+8,y+47,'View source','000000','f2f2f2')
                     and ui(f,x+8,y+69,'Edit source','000000','f2f2f2'))
        return x,y
    x,y=page_menu()
    desktop.key('ret')
    title('Visit 0')
    page_menu()
    desktop.move(x+125,y+32)
    desktop.wait('pointer highlights Forward',lambda f:
                 ui(f,x+8,y+25,'Forward','000000','c8def7'))
    desktop.key('ret')
    desktop.wait('page menu forward',lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>'))
    auxiliary(X+12,TOP+16)
    desktop.move(945,670)
    desktop.wait('ordinary text menu',lambda f:
                 ui(f,X+20,TOP+19,'Back','000000','c8def7'))
    desktop.click(X+42,TOP+70)
    desktop.wait('view source from page menu',lambda f:tab_label(f,1,'Page source'))
    desktop.key('ctrl-w')
    desktop.wait('return from source tab',lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>'))
    auxiliary(X+720,BOTTOM-4)
    desktop.move(945,670)
    desktop.wait('page menu clamped to bottom right',lambda f:
                 ui(f,X+572,BOTTOM-21,'Edit source','000000','f2f2f2'))
    desktop.key('esc')
    desktop.wait('dismiss page menu',lambda f:
                 not ui(f,X+572,BOTTOM-21,'Edit source','000000','f2f2f2'))
    page_menu()
    desktop.key('up')
    desktop.key('ret')
    desktop.wait('page menu edits the local file in CEdit',
                 lambda f:ui(f,158,150,'testtext.txt','000000','ffffff'))
    desktop.key('ctrl-w')
    desktop.wait('return after context edit',lambda f:ui(f,X+8,TOP+8,'<b>Raw</b>'))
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
    desktop.key('ctrl-o')
    desktop.wait('Files picker for local HTML',lambda f:any(
        h['runtime']['caption_at'](f,'Open file',x,y)
        for x,y in ((200,204),(328,324),(328,320))))
    root = model['Fat32']((art/'disk.img').read_bytes(),long_names=True).root()
    index = next(i for i,item in enumerate(root) if item.name==LONG_PAGE)
    for _ in range(index//11):
        desktop.key('right')
    for _ in range(index%11):
        desktop.key('down')
    desktop.key('ret')
    title('Picked page')
    desktop.wait('UTF-8 address suffix',lambda f:unicode_line(f,X+123,Y+14,'я'*61)
                 and ui(f,X+123+61*8,Y+14,'.htm'))
    desktop.key('f6')
    for key in ('end','left','left','left','left','left','right','backspace','ret'):
        desktop.key(key)
    title('Edited path')
    desktop.key('alt-left')
    title('Picked page')
    desktop.key('f6')
    for key in ('end','left','left','left','left','left','delete','ret'):
        desktop.key(key)
    title('Edited path')
    address('/deep.htm')
    title('Deep entry')
    desktop.click(X+28,TOP+14)
    desktop.move(945,670)
    title('Long path')
    desktop.wait('deep relative image with URI escapes',lambda f:color_sample(f,LOCAL_GIF_COLOR))
    desktop.key('ctrl-l')
    desktop.wait('select the whole long URL',lambda f:ui(f,X+123+53*8,Y+14,'m?view=/test','ffffff','266dd3'))
    desktop.key('ctrl-x')
    desktop.wait('address cut',lambda f:ui(f,X+6,BOTTOM+1,'Address copied.','404040','eaeaea'))
    desktop.key('ctrl-v')
    desktop.key('ctrl-v')
    desktop.wait('second paste rejected without changing the first',
                 lambda f:ui(f,X+6,BOTTOM+1,'Paste needs a single line','404040','eaeaea'))
    desktop.key('ret')
    desktop.wait('reopen pasted deep path',lambda f:ui(f,X+123+53*8,Y+14,'m?view=/test')
                 and color_sample(f,LOCAL_GIF_COLOR))
    desktop.click(X+28,TOP+14)
    desktop.move(945,670)
    desktop.wait('long relative DOCX passed to Unz',word_body)
    desktop.key('alt-left')
    title('Long path')
    desktop.key('alt-right')
    desktop.wait('forward restores the complete DOCX path',word_body)
    address('/deep.htm')
    title('Deep entry')
    address('/word 1.docx')
    desktop.wait('short DOCX after long history entry',word_body)
    desktop.key('ctrl-u')
    desktop.wait('DOCX View source exposes the main XML',
                 lambda f:tab_label(f,1,'Page source')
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
    desktop.wait('DOCX superscript and subscript on the same line',
                 lambda f:compact_line(f,X+88,TOP+9,'2') and compact_line(f,X+94,TOP+16,'3'))
    desktop.wait('DOCX grid widths and horizontal merge',
                 lambda f:ui(f,X+8,TOP+46,'Left') and ui(f,X+192,TOP+46,'Middle')
                 and ui(f,X+543,TOP+46,'Edge') and ui(f,X+8,TOP+65,'Merged')
                 and ui(f,X+543,TOP+65,'Aligned') and ui(f,X+8,TOP+84,'After the Word table'))
    desktop.wait('nested Word grid and parent column restoration',
                 lambda f:ui(f,X+8,TOP+103,'Inner') and ui(f,X+134,TOP+103,'Next')
                 and ui(f,X+368,TOP+103,'Outer') and ui(f,X+8,TOP+122,'Back'))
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
    # The association has no -new flag. A normal external launch joins
    # the running WebView, so close just that tab and check the prior page.
    desktop.key('ctrl-w')
    desktop.wait('return from associated DOCX',lambda f:ui(f,X+6,BOTTOM+1,
                 'Cannot open DOCX body (256 KiB XML limit).','404040','eaeaea'))

    def encoded_page(path, text, tab=None):
        address(path)
        desktop.wait('decoded '+path, lambda f:unicode_line(f,X+8,TOP+8,text)
                     and (tab is None or tab_label(f,0,tab)))

    encoded_page('/cjk.htm','A中文B','中文')
    desktop.drag((X+16,TOP+13),(X+48,TOP+13))
    desktop.move(945,670)
    for key in ('ctrl-c','f6','ctrl-v'):
        desktop.key(key)
    desktop.wait('paste two wide glyphs into address',lambda f:unicode_line(f,X+123,Y+14,'中文'))
    desktop.key('shift-left')
    desktop.key('backspace')
    desktop.wait('backspace removes only one wide character',
                 lambda f:unicode_line(f,ax,ay,'中') and ui(f,ax+17,ay,' '))
    desktop.key('shift-home')
    desktop.key('ctrl-v')
    desktop.wait('replace a complete two-cell UTF-8 scalar',lambda f:unicode_line(f,ax,ay,'中文'))
    desktop.click(X+123+16,Y+19)
    desktop.move(945,670)
    desktop.key('x')
    desktop.key('end')
    desktop.wait('edit address at a wide boundary',lambda f:unicode_line(f,X+123,Y+14,'中x文'))
    for key in ('esc','ctrl-f','ctrl-v'):
        desktop.key(key)
    find_status('1/1')
    desktop.key('shift-left')
    desktop.key('ctrl-x')
    desktop.wait('cut one two-cell glyph in the search box',
                 lambda f:unicode_line(f,fx,fy,'中')
                 and ui(f,fx+17,fy,' '))
    desktop.key('ctrl-v')
    find_status('1/1')
    # Reuse the reconstructed query for the text and password fields below.
    desktop.key('ctrl-a')
    desktop.wait('both wide glyphs selected after paste',
                 lambda f:unicode_line(f,fx,fy,'中文',bytes.fromhex('ffffff'),bytes.fromhex('266dd3')))
    desktop.key('ctrl-c')
    desktop.click(fx+16,fy+6)
    desktop.move(945,670)
    desktop.key('x')
    find_status('0/0')
    desktop.key('backspace')
    find_status('1/1')
    desktop.key('esc')
    desktop.click(X+8+48+13,TOP+15)
    desktop.move(945,670)
    desktop.wait('right half of a wide link',lambda f:ui(f,X+8,TOP+8,'Child content'))
    def finger(f,x,y):
        # Original engine/pointer.cur, hotspot (5,0), first two rows.
        return h['pixels'](f,[(x,y),(x+1,y),(x-1,y+1),(x,y+1),(x+1,y+1)])==(
            (68,)*3,(0,)*3,(68,)*3,(238,)*3,(229,)*3)
    def hand_at(x,y,expected=True):
        desktop.move(X+x,TOP+y)
        desktop.wait(f'form hand {expected} at {x},{y}',
                     lambda f:finger(f,X+x,TOP+y)==expected)
    address('/radio.htm')
    title('Switches')
    def radio_state(first,third,last):
        desktop.move(945,670)
        desktop.wait(f'radio choices {first},{third},{last}',lambda f:
                     all(ui(f,X+14+i*24,TOP+11,'o' if checked else ' ')
                         for i,checked in ((0,first),(2,third),(3,True),(4,last))))
    radio_state(True,False,False)
    hand_at(17,16)
    hand_at(40,16,False)
    desktop.click(X+17,TOP+16)
    desktop.key('right')
    radio_state(False,True,False)
    desktop.key('down')
    radio_state(True,False,False)
    desktop.key('up')
    radio_state(False,True,False)
    desktop.click(X+113,TOP+16)
    radio_state(False,True,True)
    hand_at(165,16)
    desktop.click(X+165,TOP+16)
    hand_at(209,16)
    desktop.wait('image label toggles checkbox',lambda f:ui(f,X+134,TOP+11,'x'))
    desktop.move(945,670)
    address('/fold.htm')
    title('Fold')
    def fold_state(expanded, edited=False):
        desktop.move(945,670)
        desktop.wait('expanded options' if expanded else 'collapsed options',
                     lambda f:ui(f,X+8,TOP+8,'Options')
                     and ui(f,X+8,TOP+(52 if expanded else 27),'After')
                     and (not edited or ui(f,X+13,TOP+30,'abc')))
    def toggle_options():
        desktop.click(X+20,TOP+14)
        desktop.move(945,670)
    fold_state(False)
    hand_at(20,14)
    toggle_options()
    fold_state(True)
    desktop.click(X+15,TOP+36)
    type_text('abc')
    toggle_options()
    fold_state(False)
    toggle_options()
    fold_state(True,True)
    desktop.key('ctrl-t')
    desktop.wait('new tab after expanding',lambda f:tab_label(f,1,'New tab'))
    desktop.key('ctrl-w')
    title('Fold')
    fold_state(True)
    desktop.key('f5')
    fold_state(False)
    address('/fields.htm')
    title('Fields')
    desktop.key('ctrl-f')
    type_text('other')
    find_status('1/1')
    desktop.click(X+20,TOP+15)
    desktop.move(945,670)
    desktop.wait('form focus keeps the find bar', lambda f:
                 ui(f,fx,fy,'other') and h['pixels'](f,[(X+8,TOP+8)])==((38,109,211),))
    desktop.key('tab')
    desktop.wait('form Tab preserves search and moves focus', lambda f:
                 ui(f,fx,fy,'other') and h['pixels'](f,[(X+88,TOP+8)])==((38,109,211),))
    desktop.click(X+13,fy+5)
    desktop.move(945,670)
    hand_at(208,15)
    hand_at(248,15)
    hand_at(20,15,False)
    desktop.click(X+20,TOP+15)
    desktop.key('ctrl-v')
    desktop.click(X+13+16,TOP+15)
    desktop.move(945,670)
    for key in ('x','end','tab','ctrl-v'):
        desktop.key(key)
    desktop.wait('wide form edit and one mask per scalar',
                 lambda f:unicode_line(f,X+13,TOP+11,'中x文') and ui(f,X+93,TOP+11,'**'))
    desktop.key('esc')
    desktop.click(X+208,TOP+15)
    desktop.click(X+248,TOP+15)
    desktop.move(945,670)
    desktop.wait('explicit and wrapping labels toggle their checkboxes',
                 lambda f:ui(f,X+174,TOP+11,'x') and ui(f,X+278,TOP+11,'x'))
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
    desktop.wait('source opens in its own tab', lambda f:tab_label(f,1,'Page source')
                 and ui(f,X+8,TOP+8,'<meta charset=windows-1252>')
                 and unicode_line(f,X+8,TOP+27,'Café €…'))
    address('/child.htm')
    desktop.wait('new navigation in source tab returns to page view',
                 lambda f:ui(f,X+8,TOP+8,'Child content'))
    desktop.key('alt-left')
    desktop.wait('source view survives history navigation', lambda f:tab_label(f,1,'Page source')
                 and ui(f,X+8,TOP+8,'<meta charset=windows-1252>'))
    desktop.key('ctrl-w')
    desktop.wait('original page survives closing source tab',
                 lambda f:unicode_line(f,X+8,TOP+8,'Café €…'))

    address('/hover.htm')
    title('Hover fixture')
    def hover_url(f,value):
        return ui(f,X+6,BOTTOM+1,value,'404040','eaeaea')
    def link_ink(f,color):
        return ui(f,X+8,TOP+8,'Follow',color,rows=14)
    desktop.wait('normal link color',lambda f:link_ink(f,'0000ff'))
    for _ in range(2):
        desktop.move(X+101,TOP+12)
        desktop.wait('alink color, raw href and hand cursor',lambda f:
                     link_ink(f,'127654') and hover_url(f,'child.htm') and finger(f,X+101,TOP+12))
        desktop.move(X+101,TOP+50)
        desktop.wait('leaving link restores cursor, text and status',lambda f:
                     link_ink(f,'0000ff') and not hover_url(f,'child.htm') and not finger(f,X+101,TOP+50))
    desktop.move(945,670)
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
    # ClipView lists oldest first, ten per page. Previous edit and copy
    # tests leave more than one page. Inspect the last occupied row.
    cx,cy=desktop.wait('Clipboard Viewer opens',lambda f:next(
        ((x,y) for x,y in ((216,238),(344,358))
         if ui(f,x,y,'Clipboard Viewer','ade8f4','182532')),None))
    desktop.key('pgdn')
    def copied_link(frame):
        for row in reversed(range(10)):
            y=cy+40+20*row
            if not ui(frame,cx,y,' ','e9edf2','182532'):
                return ui(frame,cx+208,y,'/child.htm','e9edf2','182532')
        return False
    desktop.wait('clipboard contains the resolved local target',copied_link)
    desktop.key('esc')
    title('Frame fixture')

    context(frame_x,frame_y,0)
    desktop.wait('link opens in second tab',lambda f:tab_label(f,1,'Frame child'))
    desktop.key('ctrl-w')
    title('Frame fixture')

    auxiliary(frame_x,frame_y)
    desktop.key('down')
    desktop.key('ret')
    desktop.move(945,670)
    title('Frame child')
    desktop.key('esc')
    title('Frame fixture')

    # A modified click uses the same resolved URL as the link menu.
    # Keep Ctrl held through the press and release; the next click is plain.
    desktop.move(frame_x,frame_y)
    h['runtime']['monitor'](art,'sendkey ctrl 700')
    time.sleep(.1)
    desktop.click(frame_x,frame_y)
    time.sleep(.7)
    desktop.move(945,670)
    desktop.wait('Ctrl-click opens a second tab',lambda f:tab_label(f,1,'Frame child'))
    desktop.key('ctrl-w')
    title('Frame fixture')

    address('/imgfocus.htm')
    title('Image focus')
    desktop.key('tab')
    desktop.wait('Tab scrolls an image-only anchor into view',lambda f:
                 hover_url(f,'child.htm#arrival') and
                 h['pixels'](f,[(X+360,TOP+24)])==(INLINE_PNG_COLOR,))
    desktop.key('ctrl-ret')
    desktop.wait('Ctrl+Enter opens focused image in tab at its fragment',
                 lambda f:tab_label(f,1,'Frame child') and ui(f,X+8,TOP,'Anchor reached'))
    desktop.key('ctrl-w')
    title('Image focus')

    address('/linked.htm')
    title('Linked image')
    desktop.wait('centered text and linked image share a line',
                 lambda f:ui(f,X+320,TOP+26,'L') and ui(f,X+407,TOP+26,'R')
                 and h['pixels'](f,[(X+328,TOP+9),(X+406,TOP+9)])==(INLINE_PNG_COLOR,)*2)
    desktop.move(X+350,TOP+24)
    desktop.wait('image link hover',lambda f:hover_url(f,'child.htm#arrival') and finger(f,X+350,TOP+24))
    h['runtime']['monitor'](art,'sendkey shift 700')
    time.sleep(.1)
    auxiliary(X+350,TOP+24,4)
    time.sleep(.7)
    desktop.move(945,670)
    desktop.wait('Shift+middle click opens the linked anchor in a new window',
                 lambda f:tab_label(f,0,'Frame child') and ui(f,X+8,TOP,'Anchor reached'))
    desktop.key('esc')
    title('Linked image')
    auxiliary(X+350,TOP+24,4)
    desktop.move(945,670)
    desktop.wait('middle-click on image opens the target anchor',
                 lambda f:tab_label(f,1,'Frame child')
                 and ui(f,X+8,TOP,'Anchor reached'))
    auxiliary(X+38,Y+53,4)
    desktop.move(945,670)
    desktop.wait('middle-click closes an inactive tab before the selected tab',
                 lambda f:tab_label(f,0,'Frame child')
                 and ui(f,X+8,TOP,'Anchor reached'))
    address('/linked.htm')
    title('Linked image')

    long_query = 'q=' + '0123456789'*125
    download_query = long_query+'9'*1100
    download_request = '/asset%7Citem.bin?'+download_query
    window_request = '/window?'+long_query
    history_request = '/history-probe?literal=&amp;' + '&x=1'*400

    attachment = bytes(range(256))*1025
    exported = b'POST response'+bytes(4200)+b'end'
    class Peer(BaseHTTPRequestHandler):
        def do_POST(self):
            data = self.rfile.read(int(self.headers.get('Content-Length',0)))
            if self.path == '/export.bin':
                self.server.exports.append(data)
                self.send_response(200)
                self.send_header('Content-Type','application/octet-stream')
                self.send_header('Transfer-Encoding','chunked')
                self.end_headers()
                for chunk in (exported[:1],exported[1:]):
                    self.wfile.write(f'{len(chunk):x}\r\n'.encode()+chunk+b'\r\n')
                self.wfile.write(b'0\r\n\r\n')
                return
            self.server.sessions.append(self.headers.get('Cookie'))
            self.server.posts.append((self.path,self.headers.get('Content-Type'),data))
            self.send_response(307 if self.path.startswith('/save?') else 303)
            self.send_header('Set-Cookie','sid=second' if self.path.startswith('/save?') else 'sid=')
            self.send_header('Location','/retry' if self.path.startswith('/save?') else '/done')
            self.end_headers()

        def do_GET(self):
            self.server.seen.append(self.path)
            if self.path == '/detached.bin':
                # No Content-Length. The last bytes and FIN arrive only
                # after the browser has opened another page and exited.
                self.send_response(200)
                self.send_header('Content-Type','application/octet-stream')
                self.send_header('Connection','close')
                self.end_headers()
                self.wfile.write(exported[:13])
                if self.server.finish_download.wait(25):
                    self.wfile.write(exported[13:])
                self.close_connection = True
                return
            if self.path == '/cut.bin':
                self.send_response(200)
                self.send_header('Content-Type','application/octet-stream')
                self.send_header('Content-Length','10000')
                self.end_headers()
                self.wfile.write(exported)
                self.close_connection = True
                return
            if self.path == '/attachment':
                self.send_response(200)
                self.send_header('Content-Disposition','AtTaChMeNt; filename="LINK.BIN"')
                self.send_header('Content-Type','text/plain')
                self.send_header('Content-Length',str(len(attachment)))
                self.end_headers()
                self.wfile.write(attachment)
                return
            if self.path == '/export':
                body = (b'<title>Export</title><form action="/export.bin" method=post>'
                        b'<input name=q value=one></form>')
                self.send_response(200)
                self.send_header('Content-Length',str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path.startswith('/reuse/'):
                self.server.reuse_cookies.append(self.headers.get('Cookie'))
            if self.path == '/done':
                self.server.sessions.append(self.headers.get('Cookie'))
            if self.path == '/forms':
                body = (b'<title>Form controls</title><form action="find?replace=1#old">'
                        b'<input name=q size=8 value=old><input type=checkbox name=opt checked>'
                        b'<input type=radio name=r value=a checked><input type=radio name=r value=b>'
                        b'<select name=lang><option>en</option><option>ru</option></select>'
                        b'<button name=go value=yes>Search</button><input type=reset>'
                        b'<input type=hidden name=k value="a&amp;b"><input disabled type=hidden name=no value=x>'
                        b'</form><base href="/folder/"><form method=post action="/save?keep=1">'
                        b'<input name=a size=8><input name=b size=8><input type=submit></form>'
                        b'<form action="/never"><input type=password name=p size=8></form>')
                self.send_response(200)
                self.send_header('Set-Cookie','sid=first; Path=/')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/tab-body':
                n = self.server.seen.count(self.path)
                body = f'<title>Body {n}</title>Response {n}'.encode()
                self.send_response(200)
                self.send_header('Cache-Control','no-store')
                self.send_header('Content-Length',str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/hold':
                if self.server.seen.count(self.path) == 1:
                    self.server.release_hold.wait(30)
                    return
                body = b'<title>Reloaded page</title>Second request'
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path in ('/history-menu',history_request):
                if self.path == '/history-menu':
                    body = f'<title>History fixture</title><a href="{escape(history_request)}">Visit test address</a>'.encode()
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
                self.send_header('Cache-Control','max-age=120')
                self.send_header('Content-Type', 'TeXt/PlAiN; charset=utf-8')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/legacy':
                body = '<meta charset=cp866>Привет'.encode('iso8859_5')
                self.send_response(200)
                self.send_header('Cache-Control','max-age=120')
                self.send_header('Content-Type', 'text/html; note="ignored; charset=utf-8"; CHARSET = "ISO-8859-5"')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            if self.path == '/actions':
                body = (f'<title>Link actions</title><a href="asset|item.bin?{download_query}#download">'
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
                self.wfile.write(b'HTTP/1.1 103 Early Hints\r\nContent-Type: text/plain\r\nContent-Disposition: attachment\r\n\r\n')
                body = (b'<title>HTTP test</title><body bgcolor="#e0f0d0"><script>hidden</script>'
                        b'<a href="../end">Next page</a><br><img src="wrong" data-src="sample.png">'
                        b'<img src="wrong" data-src="wrong" data-large-image="photo">'
                        b'<img srcset="wired.gif.WEBP?test=1 1x, wrong 2x"><img src="bad.png" alt="Unavailable"></body>')
            elif self.path == '/dir/sample.png':
                self.send_response(302)
                self.send_header('Location','/images/pixels.png')
                self.end_headers()
                return
            elif self.path == '/move':
                body = (b'<meta http-equiv="refresh" content="0; URL=landed?a=1&amp;b=2">'
                        b'<base href="/dest/"><title>Intermediate</title>')
            elif self.path == '/dest/landed?a=1&b=2':
                body = b'<title>Landed</title><meta http-equiv="refresh" content="11;url=wrong">'
            elif self.path in ('/crowded/a','/crowded/b'):
                body = (b'<title>Crowded '+self.path[-1:].encode()+b'</title>'
                        b'<link rel="stylesheet" href="theme.css"><body>'+
                        b''.join(f'<img src="tile{i}.png">'.encode() for i in range(14)))
            elif self.path == '/crowded/theme.css':
                body = b'body {background:#e1f2dc}'
            elif self.path.startswith('/crowded/tile'):
                out = io.BytesIO()
                Image.new('RGB',(20,20),(27,78,123)).save(out,format='PNG')
                body = out.getvalue()
            elif self.path in ('/reuse/a','/reuse/b'):
                body = (b'<title>Reuse '+self.path[-1:].encode()+b'</title>'
                        b'<link rel="stylesheet" href="theme.css"><body><img src="pixel.png">')
            elif self.path == '/reuse/theme.css':
                body = b'body {background:#e1f2dc}'
            elif self.path == '/docs/base.htm':
                body = (b'<title>Page base</title><!-- <base href="/bad/"> -->'
                        b'<link rel="stylesheet" href="missing.css">'
                        b'<link rel="stylesheet" href="theme.css?a=1&amp;b=2">'
                        b'<style>body {background:red}</style>'
                        b'<link rel="StyleSheet" href="theme.css?a=1&amp;b=2">'
                        b'<link rel="stylesheet" media="print" href="print.css">'
                        b'<body><a href="next?a=1&amp;b=2">Follow</a><br>'
                        b'<img class="omit" src="dont-fetch.png"><img src="pixels.png">'
                        b'<base href="../images/"><base href="/ignored/">')
            elif self.path == '/images/missing.css':
                self.send_error(404)
                return
            elif self.path == '/images/theme.css?a=1&b=2':
                self.send_response(302)
                self.send_header('Location','../styles/final.css')
                self.end_headers()
                return
            elif self.path in ('/styles/final.css','/styles/sub/hide.css'):
                if self.path == '/styles/final.css':
                    body = (b'@import url("sub/hide.css") screen; @import "paper.css" print;'
                            b'@media screen and (width>=700px) {body {background:#e1f2dc}}')
                else:
                    body = b'@import "../final.css#loop"; body {background:blue} .omit {display:none}'
                self.send_response(200)
                self.send_header('Content-Type','text/css')
                self.send_header('Content-Length',str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
            elif self.path in ('/images/pixels.png','/reuse/pixel.png'):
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
            elif self.path == '/dir/wired.gif?test=1':
                body = gif(HTTP_GIF_COLOR)
            else:
                body = b'<title>Next page</title><h1><font color=#ad3817>Success</font></h1>'
            self.send_response(200)
            if self.path.startswith(('/reuse/','/crowded/')):
                self.send_header('Cache-Control','public, max-age=120')
            self.send_header('Content-Length',str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        def log_message(self,*args):
            pass
    with ThreadingHTTPServer(('127.0.0.1',0),Peer) as peer:
        peer.seen = []
        peer.exports = []
        peer.posts = []
        peer.sessions = []
        peer.reuse_cookies = []
        peer.release_hold = threading.Event()
        peer.finish_download = threading.Event()
        threading.Thread(target=peer.serve_forever,daemon=True).start()
        try:
            address(f'10.0.2.2:{peer.server_port}/start')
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
            desktop.move(945,670)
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
            desktop.key('ctrl-minus')
            def compact_text(f):
                return (compact_line(f,X+8,TOP+8,'<b>HTTP</b>') and
                        compact_line(f,X+8,TOP+22,'&amp; raw'))
            desktop.wait('Ctrl+minus switches to 6x9 and 14 pixel line spacing',compact_text)
            volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
            saved = volume.read('/SETTINGS/APP.INI')
            assert b'small_font=1' in saved and b'search_engine=' in saved,saved
            desktop.key('ctrl-equal')
            desktop.wait('Ctrl+plus restores 8x16',lambda f:ui(f,X+8,TOP+27,'&amp; raw'))
            for y,check_font in ((268,compact_text),(290,lambda f:ui(f,X+8,TOP+27,'&amp; raw'))):
                desktop.click(X+724,Y+20)
                desktop.click(X+590,Y+y)
                desktop.wait('font size from main menu',check_font)
            volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
            assert volume.read('/SETTINGS/APP.INI') == saved.replace(b'small_font=1',b'small_font=0')
            assert peer.seen.count('/text') == 1,peer.seen
            desktop.key('ctrl-t')
            desktop.wait('second tab opens',lambda f:tab_label(f,1,'New tab'))
            desktop.key('shift-tab')
            desktop.wait('first tab displays HTTP content',lambda f:ui(f,X+8,TOP+8,'<b>HTTP</b>'))
            assert peer.seen.count('/text') == 1,peer.seen
            before_close = peer.seen.count('/text')
            desktop.click(X+32,Y+53)
            desktop.click(X+220+208,Y+53)
            desktop.move(945,670)
            desktop.wait('inactive tab closes without replacing the current page',
                         lambda f:ui(f,X+226,Y+47,'+','000000','eaeaea')
                         and ui(f,X+8,TOP+8,'<b>HTTP</b>'))
            assert peer.seen.count('/text') == before_close, peer.seen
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
            desktop.wait('second tab for history testing',lambda f:tab_label(f,1,'New tab'))
            address(f'http://10.0.2.2:{peer.server_port}/history-menu')
            desktop.wait('history fixture page',lambda f:tab_label(f,1,'History fixture'))
            desktop.click(X+24,TOP+14)
            desktop.wait('long history target',lambda f:tab_label(f,1,'History target'))
            desktop.click(X+724,Y+20)
            desktop.click(X+590,Y+179)
            # The wrapped link spans the menu position and turns red on hover.
            desktop.move(945,670)
            prefix = f'http://10.0.2.2:{peer.server_port}/history-'
            def history_row(frame):
                if not tab_label(frame,1,'History'):
                    return False
                return next((y for y in range(TOP+27,BOTTOM-35,19)
                             if ui(frame,X+8,y,prefix,'0000ff',rows=13)
                             and ui(frame,X+8,y+19,'probe?literal=&amp;','0000ff',rows=13)),False)
            row = desktop.wait('history preserves escaped URL text',history_row)
            before_reopen = peer.seen.count(history_request)
            desktop.click(X+30,row+7)
            desktop.move(945,670)
            desktop.wait('history link reopens the original long URL',lambda f:tab_label(f,1,'History target'))
            assert peer.seen.count(history_request) == before_reopen+1, peer.seen[-3:]
            desktop.key('ctrl-left')
            desktop.wait('Ctrl+Left returns to history',history_row)
            desktop.key('ctrl-right')
            desktop.wait('Ctrl+Right returns to the visited page',lambda f:tab_label(f,1,'History target'))
            desktop.key('ctrl-w')
            encoded_page(f'http://10.0.2.2:{peer.server_port}/legacy', 'Привет')
            desktop.click(X+724,Y+20)
            desktop.click(X+590,Y+136)
            desktop.move(945,670)
            desktop.wait('online source from WebView menu', lambda f:tab_label(f,1,'Page source')
                         and ui(f,X+8,TOP+8,'<meta charset=cp866>')
                         and unicode_line(f,X+8+20*8,TOP+8,'Привет'))
            assert peer.seen.count('/legacy') == 1,peer.seen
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
            desktop.wait('Run forwards the complete URL into the existing browser',
                         lambda f:tab_label(f,1,'Long target'))
            assert peer.seen.count(window_request) == 2, peer.seen
            desktop.key('ctrl-w')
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
            type_text('run /programs/webview.bin -new ')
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
            def downloaded(path, expected):
                desktop.wait('DL published '+path,lambda f:ui(f,195,258,
                             'Download completed succesfully.','000000','eaeaea'))
                volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
                assert volume.read('/Downloads/'+path) == expected,path
                desktop.key('esc')
                return volume

            downloaded('LINK.BIN',b'WebView delegated download')
            assert download_request in peer.seen, peer.seen
            title('Link actions')
            address(f'http://10.0.2.2:{peer.server_port}/attachment')
            volume = downloaded('1_LINK.BIN',attachment)
            title('Download')
            assert peer.seen.count('/attachment') == 1
            assert volume.read('/Downloads/LINK.BIN') == b'WebView delegated download'
            address(f'http://10.0.2.2:{peer.server_port}/export')
            title('Export')
            desktop.click(X+19,TOP+15)
            desktop.key('ret')
            downloaded('export.bin',exported)
            title('Download')
            assert peer.exports == [b'q=one'] and '/export.bin' not in peer.seen
            address(f'http://10.0.2.2:{peer.server_port}/cut.bin')
            desktop.wait('DL rolls back truncated attachment',lambda f:ui(f,195,258,
                         'Download interrupted, nothing saved.','000000','eaeaea'))
            volume = model['Fat32']((art/'disk.img').read_bytes(),long_names=True)
            assert not any(e.name.lower() == 'cut.bin' for e in volume.readdir('/Downloads'))
            assert peer.seen.count('/cut.bin') == 1
            desktop.key('esc')
            base_page = f'http://10.0.2.2:{peer.server_port}/docs/base.htm'
            start_base = len(peer.seen)
            address(base_page)
            title('Page base')
            desktop.wait('late BASE applies to the image and leaves the address intact',
                         lambda f:f.count(bytes.fromhex('1b4e7b')*20)>65 and ui(f,X+123,Y+14,base_page))
            desktop.wait('linked CSS replaces earlier style after a redirect',
                         lambda f:h['pixels'](f,[(X+510,TOP+110)])[0]==(225,242,220))
            assert peer.seen[start_base:] == ['/docs/base.htm','/images/missing.css',
                                              '/images/theme.css?a=1&b=2','/styles/final.css',
                                              '/styles/sub/hide.css','/images/pixels.png'],peer.seen[start_base:]
            desktop.click(X+24,TOP+14)
            title('Next page')
            assert peer.seen[-1] == '/images/next?a=1&b=2',peer.seen[-2:]
            address(f'http://10.0.2.2:{peer.server_port}/move')
            title('Landed')
            assert peer.seen[-2:] == ['/move','/dest/landed?a=1&b=2'],peer.seen[-3:]
            desktop.key('alt-left')
            title('Next page')
            assert peer.seen[-1] == '/images/next?a=1&b=2' and peer.seen.count('/move') == 1,peer.seen[-4:]
            # Create the same optional tmp0 used by the original WebView.
            desktop.click(32,754)
            desktop.click(100,493)
            desktop.click(300,728)
            desktop.move(945,670)
            tx,ty=desktop.wait('temporary volume control panel',lambda f:next(
                ((x,y) for x,y in ((216,236),(344,356))
                 if ui(f,x,y,'Temporary FAT32 volumes','ade8f4','182532')),None))
            for key in ('f2','3','3','ret'):
                desktop.key(key)
            desktop.wait('WebView tmp0 ready',lambda f:
                         ui(f,tx+38,ty+38,'/tmp0/','222222','ffffff') and
                         ui(f,tx+38,ty+59,'33','555555','ffffff'))
            desktop.key('esc')
            title('Next page')
            crowded_start = len(peer.seen)
            for page in ('a','b'):
                address(f'http://10.0.2.2:{peer.server_port}/crowded/{page}')
                title('Crowded '+page)
                desktop.wait('14 shared pictures and stylesheet on '+page,lambda f:
                    f.count(bytes.fromhex('1b4e7b')*20)>=280 and
                    h['pixels'](f,[(X+510,TOP+110)])[0]==(225,242,220))
            crowded=peer.seen[crowded_start:]
            assert crowded[0]=='/crowded/a' and crowded[-1]=='/crowded/b',crowded
            assert sorted(crowded[1:-1])==sorted(['/crowded/theme.css']+
                   [f'/crowded/tile{i}.png' for i in range(14)]),crowded
            desktop.key('ctrl-n')
            title('New tab')
            address(f'http://10.0.2.2:{peer.server_port}/crowded/a')
            title('Crowded a')
            desktop.wait('new process restores the shared stylesheet and 14 images',lambda f:
                f.count(bytes.fromhex('1b4e7b')*20)>=280 and
                h['pixels'](f,[(X+510,TOP+110)])[0]==(225,242,220))
            assert peer.seen[crowded_start+len(crowded):]==['/crowded/a'],peer.seen[crowded_start:]
            desktop.key('esc')
            title('Crowded b')
            reuse_start = len(peer.seen)
            def reused(frame):
                return (frame.count(bytes.fromhex('1b4e7b')*20)>65 and
                        h['pixels'](frame,[(X+510,TOP+110)])[0]==(225,242,220))
            for page in ('a','b'):
                address(f'http://10.0.2.2:{peer.server_port}/reuse/{page}')
                title('Reuse '+page)
                desktop.wait('shared CSS and PNG on '+page,reused)
            shared = ['/reuse/theme.css','/reuse/pixel.png']
            assert peer.seen[reuse_start:] == ['/reuse/a',*shared,'/reuse/b'],peer.seen[reuse_start:]
            for key, page in [('alt-left','a'),('alt-right','b')]:
                desktop.key(key)
                title('Reuse '+page)
                desktop.wait('cached document and assets on '+page,reused)
                assert len(peer.seen) == reuse_start+4,peer.seen[reuse_start:]
            desktop.key('f5')
            desktop.wait('refresh downloads both resources again',
                         lambda f:len(peer.seen)>=reuse_start+7 and reused(f))
            assert peer.seen[reuse_start+4:] == ['/reuse/b',*shared],peer.seen[reuse_start:]
            desktop.key('alt-left')
            title('Reuse a')
            desktop.wait('F5 preserves unrelated documents',reused)
            assert len(peer.seen) == reuse_start+7,peer.seen[reuse_start:]
            desktop.click(X+724,Y+20)
            desktop.click(X+590,Y+223)
            desktop.wait('Clear cache reloads the current page',
                         lambda f:len(peer.seen)>=reuse_start+10 and reused(f))
            desktop.key('alt-right')
            title('Reuse b')
            desktop.wait('cleared history entry is fetched again',reused)
            assert peer.seen[reuse_start+7:] == ['/reuse/a',*shared,'/reuse/b'],peer.seen[reuse_start:]
            desktop.key('ctrl-f5')
            desktop.wait('Ctrl+F5 also clears the shared cache',
                         lambda f:len(peer.seen)>=reuse_start+14 and reused(f))
            assert peer.seen[reuse_start+11:] == ['/reuse/b',*shared],peer.seen[reuse_start:]
            assert peer.reuse_cookies == [None]*14, peer.reuse_cookies
            forms = f'http://10.0.2.2:{peer.server_port}/forms'
            # The converter's cookie is on another port. /forms now sets a
            # cookie on this origin: fresh public responses must be bypassed.
            address(forms)
            title('Form controls')
            start = len(peer.seen)
            for page in ('a','b'):
                address(f'http://10.0.2.2:{peer.server_port}/reuse/{page}')
                title('Reuse '+page)
                desktop.wait('personalized CSS and PNG on '+page,reused)
            desktop.key('alt-left')
            title('Reuse a')
            desktop.wait('personalized history bypasses cache',reused)
            assert peer.seen[start:] == ['/reuse/a',*shared,'/reuse/b',*shared,'/reuse/a',*shared],peer.seen[start:]
            assert peer.reuse_cookies[14:] == ['sid=first']*9,peer.reuse_cookies
            address(forms)
            title('Form controls')
            desktop.wait('initial form defaults',lambda f:ui(f,X+13,TOP+11,'old')
                         and ui(f,X+165,TOP+11,'en','000000','eaeaea'))
            desktop.click(X+20,TOP+15)
            desktop.key('ctrl-a')
            type_text('redo')
            desktop.click(X+400,TOP+15)
            desktop.wait('reset restores initial text',lambda f:ui(f,X+13,TOP+11,'old'))
            desktop.click(X+18,TOP+15)
            desktop.key('ctrl-a')
            type_text('os 64')
            for key in ('tab','spc','tab','tab','spc','tab','up','down','up'):
                desktop.key(key)
            desktop.move(945,670)
            desktop.wait('select cycles to second value',lambda f:ui(f,X+165,TOP+11,'ru','000000','eaeaea'))
            desktop.key('tab')
            desktop.key('ret')
            title('Next page')
            assert peer.seen[-1]=='/folder/find?q=os+64&r=b&lang=ru&go=yes&k=a%26b',peer.seen[-2:]
            address(forms)
            title('Form controls')
            desktop.click(X+22,TOP+66)
            type_text('abc')
            desktop.move(945,670)
            desktop.wait('masked input',lambda f:ui(f,X+13,TOP+61,'***'))
            desktop.key('ret')
            desktop.wait('password excluded from GET',lambda f:ui(f,X+6,BOTTOM+1,
                         'Cannot send a password in a URL.','404040','eaeaea'))
            assert not any('/never' in path for path in peer.seen)
            desktop.click(X+19,TOP+40)
            type_text('one')
            desktop.key('tab')
            type_text('two')
            desktop.key('ret')
            title('Next page')
            assert peer.posts == [(path,'application/x-www-form-urlencoded',b'a=one&b=two')
                                  for path in ('/save?keep=1','/retry')],peer.posts
            assert peer.seen[-1] == '/done'
            assert peer.sessions == ['sid=first','sid=second',None],peer.sessions
            address(f'10.0.2.2:{peer.server_port}/tab-body')
            title('Body 1')
            desktop.key('ctrl-u')
            desktop.wait('source reuses displayed bytes',lambda f:tab_label(f,1,'Page source')
                         and ui(f,X+8,TOP+8,'<title>Body 1</title>Response 1'))
            for count in (3,4,5):
                desktop.key('ctrl-t')
                desktop.wait(f'{count} tabs',lambda f:tab_label(f,count-1,'New tab',count))
            desktop.key('ctrl-t')
            desktop.wait('sixth tab refused',lambda f:ui(f,X+6,BOTTOM+1,
                         'All tabs are in use.','404040','eaeaea'))
            desktop.key('ctrl-tab')
            desktop.wait('wrap to first document',lambda f:tab_label(f,0,'Body 1',5)
                         and ui(f,X+8,TOP+8,'Response 1'))
            desktop.click(X+149*3-12,Y+53)
            desktop.move(945,670)
            desktop.wait('close middle tab',lambda f:tab_label(f,0,'Body 1',4))
            desktop.key('ctrl-tab')
            desktop.wait('retained source',lambda f:tab_label(f,1,'Page source',4)
                         and ui(f,X+8,TOP+8,'<title>Body 1</title>Response 1'))
            for _ in range(3):
                desktop.key('ctrl-w')
            title('Body 1')
            assert peer.seen.count('/tab-body')==1,peer.seen
            desktop.key('f5')
            title('Body 2')
            assert peer.seen.count('/tab-body')==2,peer.seen
            address(f'10.0.2.2:{peer.server_port}/hold')
            desktop.wait('server has held the first request',lambda _: '/hold' in peer.seen)
            desktop.wait('loading indicator inside address bar',
                         lambda f:h['pixels'](f,[(X+119,Y+33)])[0]==(114,183,235))
            desktop.key('f5')
            desktop.wait('F5 cancels the in-flight page',
                         lambda f:ui(f,X+6,BOTTOM+1,'Loading cancelled','404040','eaeaea'))
            assert peer.seen.count('/hold') == 1, peer.seen
            peer.release_hold.set()
            desktop.click(X+90,Y+20)
            title('Reloaded page')
            assert peer.seen.count('/hold') == 2, peer.seen
            for query, key in (('kolibri os','ret'), ('example.test','ctrl-ret')):
                desktop.key('f6')
                type_text(query)
                desktop.key(key)
                expected = 'https://lite.duckduckgo.com/lite/?q='+query.replace(' ','+')
                desktop.wait('search stays offline without a proxy',
                             lambda f:ui(f,X+123,Y+14,expected)
                             and ui(f,X+6,BOTTOM+1,'HTTPS transport unavailable.','404040','eaeaea'))
            address('https://example.test')
            desktop.wait('explicit HTTPS status',lambda f:ui(f,X+6,BOTTOM+1,'HTTPS transport unavailable.','404040','eaeaea'))
            address(f'http://10.0.2.2:{peer.server_port}/detached.bin')
            title('Download')
            desktop.wait('DL receives the prefix while the origin waits',
                         lambda f:ui(f,195,258,'Downloading... 13','000000','eaeaea'))
            desktop.click(X+32,Y+53)
            address(f'http://10.0.2.2:{peer.server_port}/disconnected')
            title('Next page')
            desktop.key('esc')
            desktop.wait('DL remains after WebView exits',
                         lambda f:not tab_label(f,0,'Next page')
                         and ui(f,195,258,'Downloading... 13','000000','eaeaea'))
            peer.finish_download.set()
            downloaded('detached.bin',exported)
            assert peer.seen.count('/detached.bin') == 1
        finally:
            peer.release_hold.set()
            peer.finish_download.set()
            peer.shutdown()
    print('PASS: Welcome HTML, tables, PNG/JPEG/GIF, embedded and lazy images, inline styles, '
          'plain text, encodings, source tabs, shortcuts, iframe links, link actions and history')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('--wheel-only',action='store_true')
    ap.add_argument('--converter-port',type=int)
    ap.add_argument('--prepare',action='store_true')
    args = ap.parse_args()
    if args.prepare:
        prepare(args.art, args.converter_port)
    else:
        check(args.art, args.wheel_only, args.converter_port)

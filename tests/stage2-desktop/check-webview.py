#!/usr/bin/env python3
"""Open the original Welcome HTML, compare stock assets and browse a local HTTP site."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import argparse
import io
import runpy
import tempfile
import threading
from PIL import Image
from fixture_manifest import fixture_manifest

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']
X, Y = 132, 80
TOP, BOTTOM = Y+65, Y+519
keys = {':':'shift-semicolon','/':'slash','.':'dot',' ':'spc','-':'minus'}
FONT = (ROOT/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    adam_rgb = runpy.run_path(str(Path(__file__).with_name('check-kiv-png.py')))['adam_rgb']
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with Image.open(ROOT / 'user/webview/signs.png') as signs:
        width = signs.width
        pixels = list(map(bytes, signs.convert('RGB').get_flattened_data()))
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / 'signs.png'
        path.write_bytes(adam_rgb([pixels[i:i+width] for i in range(0, len(pixels), width)]))
        manifest['/RES/SYSTEM/SIGNS.PNG'] = path
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def ui(frame,x,y,value,ink='000000',bg='ffffff'):
    width = len(value)*24
    mask = h['runtime']['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
    at = 3*(1024*y+x)
    return all(frame[at+i*3072:at+i*3072+width] == mask[i*width:(i+1)*width] for i in range(16))


def check(art, wheel_only=False):
    desktop = h['Desktop'](art)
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
    wheel = h['runtime']['monitor']
    for _ in range(3):
        wheel(art,'mouse_move 0 0 -1')
    desktop.wait('wheel scrolls the document down',lambda f:not welcome(f))
    for _ in range(3):
        wheel(art,'mouse_move 0 0 1')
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
    desktop.key('ctrl-w')
    title('Welcome notes')

    class Peer(BaseHTTPRequestHandler):
        def do_GET(self):
            self.server.seen.append(self.path)
            if self.path == '/start':
                self.send_response(302)
                self.send_header('Location','/dir/page.htm')
                self.end_headers()
                return
            if self.path == '/dir/page.htm':
                body = b'<title>HTTP test</title><body bgcolor="#e0f0d0"><script>hidden</script><a href="../end">Next page</a><br><img src="sample.png" alt="Loading sample"><img src="bad.png" alt="Unavailable"></body>'
            elif self.path == '/dir/sample.png':
                self.send_response(302)
                self.send_header('Location','/images/pixels.png')
                self.end_headers()
                return
            elif self.path == '/images/pixels.png':
                out = io.BytesIO()
                Image.new('RGB',(61,33),(27,78,123)).save(out,format='PNG')
                body = out.getvalue()
            elif self.path == '/dir/bad.png':
                body = b'corrupt'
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
            desktop.wait('document address retained after image redirect',lambda f:ui(f,X+123,Y+14,'http://10.0.2.2:'+str(peer.server_port)+'/dir/page.htm'))
            desktop.click(X+24,TOP+14)
            title('Next page')
            assert peer.seen[:4] == ['/start','/dir/page.htm','/dir/sample.png','/images/pixels.png'] and peer.seen[-1]=='/end',peer.seen
            desktop.key('alt-left')
            title('HTTP test')
            desktop.key('alt-right')
            title('Next page')
            address('https://example.test')
            desktop.wait('explicit HTTPS status',lambda f:ui(f,X+6,BOTTOM+1,'HTTPS transport unavailable.','404040','eaeaea'))
        finally:
            peer.shutdown()
    print('PASS: original Welcome HTML, native headings and inline PNG, tabs, find, real HTTP redirects, relative link and history')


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

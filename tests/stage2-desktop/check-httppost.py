"""Verify the HTTP example with a loopback-only session and form peer."""
import argparse
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import runpy
import tempfile
import threading
from fixture_manifest import fixture_manifest

setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
root = setup['ROOT']


class Peer(BaseHTTPRequestHandler):
    def do_GET(self):
        self.server.seen.append(('GET', self.path))
        self.send_response(403 if self.path == '/denied' else 200)
        self.send_header('sEt-CoOkIe', 'test=alpha; Path=/; HttpOnly')
        self.send_header('Content-Length', '0')
        self.end_headers()

    def do_POST(self):
        data = self.rfile.read(int(self.headers.get('Content-Length', '0')))
        self.server.seen.append(('POST', self.path, self.headers.get('Cookie'),
                                 self.headers.get('Content-Type'), data))
        self.send_response(302)
        self.send_header('Location', '/paste/123' if self.path == '/form' else '/'+('a'*132)+'tail')
        self.send_header('Content-Length', '0')
        self.end_headers()


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN', '/PROGRAMS/HTTPPOST.BIN', '/LIB/HTTP.K64']
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names}, include_roms=False)[0])
    with HTTPServer(('127.0.0.1',0), Peer) as server:
        server.seen = []
        url = 'http://10.0.2.2:'+str(server.server_port)
        thread = threading.Thread(target=server.serve_forever,daemon=True)
        thread.start()
        try:
            hw = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
            art = work/'guest'
            serial = art/'serial.log'
            with hw['machine'](art, bin_dir, serial=f'file:{serial}', memory=256,
                               drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                               netdevs=('user,id=knet,ipv6=off',),
                               devices=('virtio-blk-pci,drive=desktop',
                                        'virtio-net-pci-non-transitional,netdev=knet')):
                ui = setup['DESKTOP']['Desktop'](art)
                ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
                def launch(path):
                    ui.click(32,754)
                    ui.click(100,699)
                    ui.wait('Run', lambda f: any(setup['MATCH'](f,x,y,'Open a program',
                        bytes.fromhex('ade8f4'),bytes.fromhex('182532')) for x,y in [(214,252),(342,372)]))
                    for ch in 'httppost '+url+path:
                        ui.key({' ':'spc',':':'shift-semicolon','/':'slash','.':'dot'}.get(ch,ch))
                    ui.key('ret')
                    ui.move(930,700)

                def match(text, x, y, ink, background, font_path):
                    font = (root/font_path).read_bytes()
                    fg, bg = bytes.fromhex(ink), bytes.fromhex(background)
                    rows = [b''.join(fg if font[ch*9+r] & (1<<bit) else bg
                                     for ch in text.encode('ascii') for bit in range(6)) for r in range(9)]
                    start = (y*1024+x)*3
                    return lambda frame: all(frame[pos:pos+len(row)] == row for i,row in enumerate(rows)
                                             for pos in [start+i*3072])

                for path, message in [('/form',url+'/paste/123'),('/denied','Paste failed!')]:
                    launch(path)
                    card = match(message,1000-6*max(25,len(message)),27,'d0d0d0','222222',
                                 'kernel/desktop/assets/classic-font.raw')
                    ui.wait('Notify '+message,card)
                    ui.click(990,24)
                    ui.wait('dismiss',lambda frame: not card(frame))

                launch('/long')
                target = url+'/'+('a'*132)+'tail'
                for page in (target[:82],target[82:],target[:82]):
                    ui.wait('long redirect page', match(page,62,148,'66ddaa','182532',
                                                       'user/charsets/fonts/cp866-6x9.raw'))
                    ui.key('spc')
                ui.key('esc')
        finally:
            server.shutdown()
            thread.join()
        def post(path):
            return ('POST',path,'test=alpha','application/x-www-form-urlencoded',
                    b'code=test+from+KolibriOS+2%0D%0A&language=text&webpage=')
        assert server.seen == [('GET','/form'),post('/form'),('GET','/denied'),
                               ('GET','/long'),post('/long')],server.seen
    print('PASS HTTP POST cookie, form, 302 notice, denied session and long URL paging')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-httppost.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

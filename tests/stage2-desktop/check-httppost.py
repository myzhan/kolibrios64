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
        self.send_response(200)
        self.send_header('sEt-CoOkIe', 'test=alpha; Path=/; HttpOnly')
        self.send_header('Content-Length', '0')
        self.end_headers()

    def do_POST(self):
        data = self.rfile.read(int(self.headers.get('Content-Length', '0')))
        self.server.seen.append(('POST', self.path, self.headers.get('Cookie'),
                                 self.headers.get('Content-Type'), data))
        self.send_response(302)
        self.send_header('Location', '/paste/123')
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
                ui.click(32,754)
                ui.click(100,699)
                ui.wait('Run', lambda f: any(setup['MATCH'](f,x,y,'Open a program',
                    bytes.fromhex('ade8f4'),bytes.fromhex('182532')) for x,y in [(214,252),(342,372)]))
                for ch in 'httppost '+url+'/form':
                    ui.key({' ':'spc',':':'shift-semicolon','/':'slash','.':'dot'}.get(ch,ch))
                ui.key('ret')
                ui.move(930,700)
                font = (root/'kernel/desktop/assets/classic-font.raw').read_bytes()
                expected = (url+'/paste/123').encode('ascii')
                fg, bg = bytes.fromhex('d0d0d0'), bytes.fromhex('222222')
                rows = [b''.join(fg if font[ch*9+y] & (1<<x) else bg
                                 for ch in expected for x in range(6)) for y in range(9)]

                def result(frame):
                    # Notify cards are right aligned with a 25 character minimum.
                    start = (27*1024+1000-6*max(25,len(expected)))*3
                    return all(frame[pos:pos+len(row)] == row for i,row in enumerate(rows)
                               for pos in [start+i*3072])

                ui.wait('POST redirect', result, timeout=35)
                ui.click(990,24)
        finally:
            server.shutdown()
            thread.join()
        assert server.seen == [('GET','/form'),('POST','/form','test=alpha',
            'application/x-www-form-urlencoded',b'code=test+from+KolibriOS+2%0D%0A&language=text&webpage=')],server.seen
    print('PASS HTTP POST session cookie, exact form and 302 result')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-httppost.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

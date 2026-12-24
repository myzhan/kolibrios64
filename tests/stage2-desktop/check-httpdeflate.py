"""Verify the HTTP example with a loopback-only deflate server."""
import argparse
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import random
import random
import runpy
import zlib
import tempfile
import threading
import zlib
from fixture_manifest import fixture_manifest

setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
root = setup['ROOT']

body = random.Random(64).randbytes(12345)*5


class Peer(BaseHTTPRequestHandler):
    def do_GET(self):
        self.server.seen.append((self.path,self.headers.get_all('Accept-Encoding')))
        self.send_response(200)
        data = body
        if self.path != '/plain':
            self.send_header('CoNtEnT-EnCoDiNg', 'DeFlAtE')
            data = zlib.compress(data)
            if self.path == '/bad':
                data = zlib.compress(body[::-1])
                data = data[:-1]+bytes([data[-1]^1])
        self.send_header('Content-Length',str(len(data)))
        self.end_headers()
        self.wfile.write(data)


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN', '/PROGRAMS/HTTPDEFLATE.BIN', '/PROGRAMS/HTTPDL.BIN', '/LIB/HTTP.K64']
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
                def launch(path, command='httpdeflate'):
                    ui.click(32,754)
                    ui.click(100,699)
                    ui.wait('Run', lambda f: any(setup['MATCH'](f,x,y,'Open a program',
                        bytes.fromhex('ade8f4'),bytes.fromhex('182532')) for x,y in [(214,252),(342,372)]))
                    for ch in command+' '+url+path:
                        ui.key({' ':'spc',':':'shift-semicolon','/':'slash','.':'dot'}.get(ch,ch))
                    ui.key('ret')
                    ui.move(930,700)

                fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))

                def saved(name):
                    try:
                        return fat['Fat32'](disk.read_bytes()).read(name)
                    except fat['Fat32Error']:
                        return None

                launch('/compressed /a.bin')
                ui.wait('multispan zlib decode',lambda _: saved('/A.BIN')==body,timeout=25)
                launch('/bad /a.bin')
                ui.wait('corrupt stream requested',lambda _: len(server.seen)>=2)
                launch('/plain /b.bin')
                ui.wait('uncompressed response',lambda _: saved('/B.BIN')==body,timeout=25)
                launch('/plain /c.bin','httpdl')
                ui.wait('plain GET example',lambda _: saved('/C.BIN')==body,timeout=25)
                assert saved('/A.BIN')==body

                setup['AC97SND']['run_command'](ui,'httpdeflate')
                def fields(frame):
                    return setup['DESKTOP']['pixels'](frame,[(64,396),(64,466)])
                focus, idle = (54,86,114), (38,59,76)
                ui.wait('URL input',lambda f: fields(f)==(focus,idle))
                for ch in url.removeprefix('http://')+'/window':
                    ui.key({':':'shift-semicolon','/':'slash','.':'dot'}.get(ch,ch))
                ui.key('tab')
                ui.wait('destination input',lambda f: fields(f)==(idle,focus))
                for _ in '/sys/.download':
                    ui.key('backspace')
                for key in ('slash','d','dot','b','i','n'):
                    ui.key(key)
                ui.click(294,426)
                ui.move(930,700)
                ui.wait('Download button',lambda _: saved('/D.BIN')==body,timeout=15)
                ui.key('esc')
                ui.wait('downloader closed',lambda f: fields(f)!=(idle,focus))
        finally:
            server.shutdown()
            thread.join()
        assert server.seen==[(path,['deflate']) for path in ('/compressed','/bad','/plain')]+[('/plain',None),('/window',['deflate'])],server.seen
    print('PASS HTTP deflate negotiation, multiple spans, invalid checksum rollback, plain GET and window save')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-httpdeflate.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())

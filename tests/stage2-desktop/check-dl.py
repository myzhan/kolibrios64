#!/usr/bin/env python3
"""Drive concurrent Download Manager windows, its silent CLI, and ZIP handoff."""
import argparse
import io
from contextlib import contextmanager
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import runpy
import threading
import time
import zipfile
from urllib.parse import quote

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
model = runpy.run_path(str(helpers['ROOT']/'tests/stage2-fs/fat32_model.py'))
keys = {':':'shift-semicolon', '/':'slash', '.':'dot', ' ':'spc',
        '-':'minus', '|':'shift-backslash'}
payload = bytes(range(256))*19
utf8_name = '报告 ' + 'я'*120 + '.txt'


def downloads_alias(volume):
    # Downloads is a single VFAT long-name slot followed by its short alias.
    # Other long directory names may have allocated K64~ aliases first.
    raw = volume._dir_bytes(volume.root_cluster)
    positions = (1,3,5,7,9,14,16,18,20,22,24,28,30)
    name = 'Downloads'.encode('utf-16le') + b'\0\0' + b'\xff\xff'*3
    for offset in range(32,len(raw),32):
        short = raw[offset:offset+32]
        if short[0] == 0:
            break
        if short[0] == 0xe5 or short[11] & 0x18 != 0x10:
            continue
        slot = raw[offset-32:offset]
        checksum = 0
        for b in short[:11]:
            checksum = (((checksum & 1)<<7) + (checksum>>1) + b) & 255
        if (slot[0] == 0x41 and slot[11:14] == bytes((15,0,checksum))
                and slot[26:28] == bytes(2) and b''.join(slot[i:i+2] for i in positions) == name):
            return short[:8].decode('ascii').rstrip()
    raise model['Fat32Error']('Downloads not found')


@contextmanager
def proxy_fixture(disk, manifest):
    # Bind before building the fixture so parallel jobs cannot reuse the port.
    class Relay(BaseHTTPRequestHandler):
        def do_GET(self):
            prefix = '/get?site=https://origin.test/'
            if self.path == prefix+'start':
                self.send_response(302)
                self.send_header('Location', 'files/relay.bin?a=1&b=+%20#local')
                self.end_headers()
            elif self.path == prefix+'files/relay.bin?a=1%26b=%2B%2520':
                body = b'proxied download'
                self.send_response(200)
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
            else:
                self.send_error(404)

        def log_message(self, *args):
            pass

    with ThreadingHTTPServer(('127.0.0.1', 0), Relay) as server:
        builder = runpy.run_path(str(helpers['ROOT']/'tools/build-fat32-image.py'))
        files = builder['load_manifest'](manifest)
        ini = disk.with_name('relay.ini')
        key = next((k for k in files if k.upper() == '/SETTINGS/APP.INI'), '/SETTINGS/APP.INI')
        ini.write_text(f'[WebView]\nproxy_address=http://10.0.2.2:{server.server_port}/get?site=\n')
        files[key] = ini
        for number in range(2,10):
            files[f'/Downloads/{number}_TITLE.BIN'] = ini
        disk.write_bytes(builder['build_image'](manifest=files)[0])
        worker = threading.Thread(target=server.serve_forever, daemon=True)
        worker.start()
        try:
            yield
        finally:
            server.shutdown()
            worker.join()


class Peer(BaseHTTPRequestHandler):
    def do_GET(self):
        self.server.requests.append(self.path)
        if self.path == '/start':
            self.send_response(302)
            self.send_header('Location', '/first')
            self.end_headers()
            return
        if self.path == '/speed':
            self.send_response(200)
            self.send_header('Transfer-Encoding', 'chunked')
            self.send_header('Content-Disposition', 'attachment; filename="speed.zip"')
            self.end_headers()
            for _ in range(8):
                self.wfile.write(b'1300\r\n'+payload+b'\r\n')
                self.wfile.flush()
                time.sleep(.025)
            self.wfile.write(b'0\r\n\r\n')
            return
        bodies = {'/first':payload, '/second':payload[::-1], '/zip':self.server.archive,
                  '/picture':self.server.archive,
                  '/utf':b'first utf', '/utfcopy':b'second utf', '/fallback':b'safe',
                  '/explicit':b'explicit', '/unsafe':b'clean', '/short':b'short'}
        data = bodies[self.path]
        self.send_response(200)
        self.send_header('Content-Length', str(len(data)+(1 if self.path == '/short' else 0)))
        name = {'/zip':'bundle.zip','/picture':'picture.zip','/unsafe':'../outside.bin'}.get(self.path, 'title.bin')
        disposition = f'attachment; filename="{name}"'
        if self.path in ('/utf','/utfcopy'):
            disposition += "; filename*=UTF-8''" + quote(utf8_name)
        elif self.path == '/fallback':
            disposition = "attachment; filename*=UTF-8''..%2Foutside.bin; filename=safe.txt"
        self.send_header('Content-Disposition', disposition)
        self.end_headers()
        if self.path == '/first':
            self.wfile.write(data[:32])
            self.wfile.flush()
            self.server.first_started.set()
            self.server.finish_first.wait(60)
            data = data[32:]
        self.wfile.write(data)

    def log_message(self, *args):
        pass


def check(art, disk):
    desktop = helpers['Desktop'](art)

    def type_text(value):
        for c in value:
            desktop.key(keys.get(c,c))

    def label(value, x=195, y=258, ink='000000', bg='eaeaea'):
        expected = helpers['runtime']['glyph_line'](value,bytes.fromhex(ink),bytes.fromhex(bg))
        size = len(value)*24
        start = 3*(y*1024+x)
        desktop.wait(value,lambda f:all(f[start+y*3072:start+y*3072+size] ==
                     expected[y*size:(y+1)*size] for y in range(16)))

    def progress(color, width=494):
        # Check both borders and every pixel in a center row of the bar.
        start = 3*(244*1024+195)
        border = bytes.fromhex('808080')
        row = border + bytes.fromhex(color)*width + bytes.fromhex('ffffff')*(494-width) + border
        desktop.wait('progress '+color, lambda f: f[start:start+len(row)] == row)

    def toggle_close(checked):
        desktop.click(202,364)
        desktop.move(810,500)
        # The interior of the checkbox is white except for a black "x".
        def state(frame):
            return any(bytes(3) in frame[at:at+36] for y in range(358,370)
                       for at in [3*(y*1024+196)])
        desktop.wait('autoclose '+str(checked),lambda f:state(f)==checked)

    def command(args):
        desktop.click(32,754)
        desktop.click(100,699)
        type_text('dl '+args)
        desktop.key('ret')

    def stored(path, contents):
        until = time.monotonic()+15
        while time.monotonic()<until:
            volume = model['Fat32'](disk.read_bytes(),long_names=not path.startswith('@'))
            try:
                actual = path.replace('@','/'+downloads_alias(volume)) if path.startswith('@') else path
                if volume.read(actual) == contents:
                    return
            except model['Fat32Error']:
                pass
            time.sleep(.1)
        folders = {e.name:[f.name for f in volume._scan(volume._dir_bytes(e.cluster))] for e in volume.root() if e.is_dir and e.name!='PROGRAMS'}
        raise ValueError(f'{path}: {folders}, requests {peer.requests}')

    desktop.click(32,754)
    desktop.click(100,544)
    desktop.click(300,648)
    desktop.click(500,674)
    desktop.move(810,500)
    label('Ready to download ^_^')
    progress('ffffff',0)
    with ThreadingHTTPServer(('127.0.0.1',0),Peer) as peer:
        buffer = io.BytesIO()
        with zipfile.ZipFile(buffer,'w',zipfile.ZIP_DEFLATED) as archive:
            archive.writestr('TEST.TXT',payload)
        peer.archive = buffer.getvalue()
        peer.requests = []
        peer.first_started = threading.Event()
        peer.finish_first = threading.Event()
        threading.Thread(target=peer.serve_forever,daemon=True).start()
        url = 'http://10.0.2.2:'+str(peer.server_port)
        try:
            type_text(url+'/start')
            for key in ('ctrl-a','ctrl-x','ctrl-v'):
                desktop.key(key)
            desktop.key('ret')
            assert peer.first_started.wait(10)
            progress('297ffd',32*494//len(payload))
            toggle_close(True)
            toggle_close(False)
            # Both transfers stage the same absent name; the second wins.
            command('-i '+url+'/second')
            stored('@/TITLE.BIN',payload[::-1])
            peer.finish_first.set()
            stored('@/1_TITLE.BIN',payload)
            label('Download completed succesfully.')
            progress('74da00')
            label('/Downloads/1_title.bin',303,331)

            # Saving under a user-selected name wins over Content-Disposition.
            desktop.key('n')
            label('Ready to download ^_^')
            type_text(url+'/explicit')
            desktop.key('f2')
            desktop.wait('Save file picker', lambda f:any(
                helpers['runtime']['caption_at'](f,'Save file',x,y)
                for x,y in ((200,204),(328,324),(328,320))))
            desktop.key('f4')
            type_text('my dl.txt')
            desktop.key('ret')
            label('/my dl.txt',303,331)
            desktop.key('f3')
            desktop.wait('Folder picker', lambda f:any(
                helpers['runtime']['caption_at'](f,'Choose folder',x,y)
                for x,y in ((200,204),(328,324),(328,320))))
            desktop.key('esc')
            label('/my dl.txt',303,331)
            desktop.key('ret')
            stored('/my dl.txt',b'explicit')
            label('Download completed succesfully.')
            desktop.click(440,297)
            desktop.move(810,500)
            desktop.wait('Show in Eolite',lambda f:helpers['runtime']['caption_at'](
                f,'Eolite File Manager 5.34',108,34))
            desktop.key('f1')
            label('/my dl.txt',119,255,'e9edf2','263b4c')
            desktop.key('esc')
            desktop.key('esc')
            label('Download completed succesfully.')
            desktop.key('ret')
            label('my dl.txt',158,150,'000000','ffffff')
            desktop.key('esc')
            label('Download completed succesfully.')
            command('-i '+url+'/explicit|/fixed.bin')
            stored('/FIXED.BIN',b'explicit')
            command('-i '+url+'/short|/fixed.bin')
            command('-i '+url+'/unsafe')
            stored('@/UNSAFE',b'clean')
            stored('/FIXED.BIN',b'explicit')
            volume = model['Fat32'](disk.read_bytes())
            assert all(e.name!='OUTSIDE.BIN' for e in volume.root())
            command('-i '+url+'/utf')
            stored('/Downloads/'+utf8_name,b'first utf')
            command('-i '+url+'/utfcopy')
            stored('/Downloads/1_'+utf8_name,b'second utf')
            stored('/Downloads/'+utf8_name,b'first utf')
            command('-i '+url+'/fallback')
            stored('@/SAFE.TXT',b'safe')
            assert 'OUTSIDE.BIN' not in {e.name.upper() for e in model['Fat32'](disk.read_bytes()).root()}
            if disk.with_name('relay.ini').exists():
                command('-i '+url+'/second')
                stored('/Downloads/10_TITLE.BIN',payload[::-1])
                stored('@/TITLE.BIN',payload[::-1])
                stored('@/1_TITLE.BIN',payload)
                command('-i https://origin.test/start')
                stored('@/RELAY.BIN',b'proxied download')
            command('-test '+url+'/speed')
            label('Received 38912 bytes (')
            desktop.key('ret')
            desktop.wait('speed retry', lambda _: peer.requests.count('/speed') == 2)
            label('Received 38912 bytes (')
            desktop.key('n')
            type_text(url+'/short')
            desktop.key('ret')
            label('Download interrupted, nothing saved.')
            progress('f55353')
            desktop.key('esc')
            volume = model['Fat32'](disk.read_bytes(), long_names=True)
            assert not any(e.name.lower() == 'speed.zip' for e in volume.readdir('/Downloads'))
            command('-es '+url+'/picture')
            stored('@/PICTURE.ZIP',peer.archive)
            command('-e '+url+'/zip')
            stored('@/BUNDLE.ZIP',peer.archive)
            stored('@/BUNDLE/TEST.TXT',payload)
            volume = model['Fat32'](disk.read_bytes(), long_names=True)
            assert not any(e.name.lower() == 'picture' for e in volume.readdir('/Downloads'))
        finally:
            peer.finish_first.set()
            peer.shutdown()
    print('PASS: Downloader menu, Save As, Eolite selection, associated Open, autoclose, redirect, attachment name, concurrent staged collision, silent explicit output, incomplete response rollback, chunked speed test, retry and ZIP extraction')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path)
    args = ap.parse_args()
    check(args.art,args.disk)

#!/usr/bin/env python3
"""Drive concurrent Download Manager windows, its silent CLI, and ZIP handoff."""
import argparse
import io
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import runpy
import threading
import time
import zipfile

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
model = runpy.run_path(str(helpers['ROOT']/'tests/stage2-fs/fat32_model.py'))
keys = {':':'shift-semicolon', '/':'slash', '.':'dot', ' ':'spc',
        '-':'minus', '|':'shift-backslash'}
payload = bytes(range(256))*19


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


class Peer(BaseHTTPRequestHandler):
    def do_GET(self):
        self.server.requests.append(self.path)
        if self.path == '/start':
            self.send_response(302)
            self.send_header('Location', '/first')
            self.end_headers()
            return
        bodies = {'/first':payload, '/second':payload[::-1], '/zip':self.server.archive,
                  '/explicit':b'explicit', '/unsafe':b'clean', '/short':b'short'}
        data = bodies[self.path]
        self.send_response(200)
        self.send_header('Content-Length', str(len(data)+(1 if self.path == '/short' else 0)))
        name = {'/zip':'bundle.zip','/unsafe':'../outside.bin'}.get(self.path, 'title.bin')
        self.send_header('Content-Disposition', f'attachment; filename="{name}"')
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

    def label(value):
        expected = helpers['runtime']['glyph_line'](value,bytes(3),bytes.fromhex('eaeaea'))
        size = len(value)*24
        start = 3*(258*1024+195)
        desktop.wait(value,lambda f:all(f[start+y*3072:start+y*3072+size] ==
                     expected[y*size:(y+1)*size] for y in range(16)))

    def command(args):
        desktop.click(32,754)
        desktop.click(100,699)
        type_text('dl '+args)
        desktop.key('ret')

    def stored(path, contents):
        until = time.monotonic()+15
        while time.monotonic()<until:
            volume = model['Fat32'](disk.read_bytes())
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
            desktop.key('ret')
            assert peer.first_started.wait(10)
            # Both transfers stage the same absent name; the second wins.
            command('-i '+url+'/second')
            stored('@/TITLE.BIN',payload[::-1])
            peer.finish_first.set()
            stored('@/1_TITLE.BIN',payload)
            label('Download completed succesfully.')
            command('-i '+url+'/explicit|/fixed.bin')
            stored('/FIXED.BIN',b'explicit')
            command('-i '+url+'/short|/fixed.bin')
            command('-i '+url+'/unsafe')
            stored('@/UNSAFE',b'clean')
            stored('/FIXED.BIN',b'explicit')
            volume = model['Fat32'](disk.read_bytes())
            assert all(e.name!='OUTSIDE.BIN' for e in volume.root())
            command('-e '+url+'/zip')
            stored('@/BUNDLE.ZIP',peer.archive)
            stored('@/BUNDLE/TEST.TXT',payload)
        finally:
            peer.finish_first.set()
            peer.shutdown()
    print('PASS: Downloader menu, redirect, attachment name, concurrent staged collision, silent explicit output, incomplete response rollback and ZIP extraction')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path)
    args = ap.parse_args()
    check(args.art,args.disk)

#!/usr/bin/env python3
"""Drive the stock HTTPGet menu against a host-loopback HTTP peer and read FAT32."""
import argparse
from pathlib import Path
import runpy
import socketserver
import threading
import time

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
Fat32 = runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
PAYLOAD = bytes(range(256))*49 + b'\0end\xff'
PPM = b'P6\n64 48\n255\n'+b'\xab\x19\x37'*(64*48)
CHUNKS = [b'\0odd\xff', PAYLOAD, b'last']
KEYS = {':':'shift-semicolon', '/':'slash', '.':'dot', '?':'shift-slash', '=':'equal'}


class Peer(socketserver.StreamRequestHandler):
    def handle(self):
        first = self.rfile.readline(4096).decode('ascii').strip()
        if not first:
            return
        method, target, version = first.split()
        headers = {}
        while line := self.rfile.readline(4096).strip():
            name, value = line.split(b':', 1)
            headers[name.lower()] = value.strip()
        self.server.requests.append((method, target, version, headers))
        if target in ('/store.bin?q=1', '/%D1%8F%20file.txt'):
            parts = [b'HTTP/1.1 100 Continue\r\n\r\nHTTP/1.1 200 OK\r\nContent-Len',
                     f'gth: {len(PAYLOAD)}\r\n\r'.encode(), b'\n'+PAYLOAD]
        elif target == '/chunk.bin':
            parts = [b'HTTP/1.1 200 OK\r\ntransfer-ENCODING: Chunked\r\n\r\n']
            for data in CHUNKS:
                parts.extend([f'{len(data):x};test=yes\r'.encode(), b'\n'+data, b'\r', b'\n'])
            parts.extend([b'0\r\nX-Test: 1\r', b'\n\r\n'])
        elif target == '/form' and method == 'POST':
            data=self.rfile.read(int(headers[b'content-length']))
            parts=[f'HTTP/1.1 200 OK\r\nContent-Length: {len(data)}\r\n\r\n'.encode()+data]
        elif target in getattr(self.server,'fixtures',{}):
            name,body=self.server.fixtures[target]
            parts=[b'HTTP/1.1 200 OK\r\nContent-Disposition: attachment; filename="'+name+b'"\r\n'
                   +f'Content-Length: {len(body)}\r\n\r\n'.encode()+body]
        elif target == '/named':
            parts=[b'HTTP/1.1 200 OK\r\nContent-Disposition: attachment; filename="chosen.bin"\r\n'
                   b'Content-Length: 4\r\n\r\nname']
        elif target == '/color.ppm':
            parts = [f'HTTP/1.1 200 OK\r\nContent-Length: {len(PPM)}\r\n\r\n'.encode()+PPM]
        elif target == '/cancel.bin':
            self.wfile.write(b'HTTP/1.1 200 OK\r\nContent-Length: 10000\r\n\r\n'+b'T'*4096)
            self.server.cancel_started.set()
            self.server.finish_cancel.wait(15)
            return
        elif target == '/dir/jump.bin':
            parts = [b'HTTP/1.1 302 Found\r\nLocation: ../raw.bin?one\r\nContent-Length: 4\r\n\r\nskip']
        elif target == '/raw.bin?one':
            parts = [b'HTTP/1.1 307 Temporary Redirect\r\nLocation: ?two\r\nContent-Length: 0\r\n\r\n']
        elif target == '/raw.bin?two':
            parts = [b'HTTP/1.1 308 Permanent Redirect\r\nLocation: /raw.bin\r\nContent-Length: 0\r\n\r\n']
        elif target == '/cycle.bin':
            parts = [b'HTTP/1.1 301 Moved Permanently\r\nLocation: /cycle.bin\r\nContent-Length: 0\r\n\r\n']
        elif target == '/raw.bin':
            parts = [b'HTTP/1.0 200 OK\r\n\r\n'+PAYLOAD[:37]]
        elif target == '/short.bin':
            parts = [b'HTTP/1.1 200 OK\r\nContent-Length: 1234\r\n\r\nincomplete']
        elif target == '/invalid.bin':
            parts = [b'HTTP/1.1 200 OK\r\nContent-Length: 100\r\nTransfer-Encoding: chunked\r\n\r\n']
        else:
            parts = [b'HTTP/1.1 404 Not Found\r\nContent-Length: 3\r\n\r\n404']
        for part in parts:
            self.wfile.write(part)
            time.sleep(.025)


def check(art, disk):
    d = h['Desktop'](art)
    d.click(32,754)
    d.click(100,544)
    d.click(300,648)
    d.click(500,648)
    d.move(810,500)

    def label(frame, x, y, text, bg='eaeaea'):
        glyphs = h['runtime']['glyph_line'](text, bytes(3), bytes.fromhex(bg))
        size = len(text)*24
        pos = (y*1024+x)*3
        return all(frame[pos+r*3072:pos+r*3072+size] == glyphs[r*size:(r+1)*size] for r in range(16))

    def type_text(text):
        for ch in text:
            if ch == 'я':
                for key in ('alt-2', 'z', 'alt-1'):
                    d.key(key)
            else:
                d.key('spc' if ch == ' ' else KEYS.get(ch,ch))

    def status(text):
        d.wait(text, lambda f:label(f,60,444,text), timeout=40)

    d.wait('HTTPGet from Network/Clients',lambda f:label(f,376,429,'Download','bdbdbd'))
    with socketserver.ThreadingTCPServer(('127.0.0.1',0), Peer) as server:
        server.requests = []
        server.cancel_started = threading.Event()
        server.finish_cancel = threading.Event()
        threading.Thread(target=server.serve_forever, daemon=True).start()
        authority = f'10.0.2.2:{server.server_address[1]}'
        try:
            for resource, expected, save_as in (
                ('/store.bin?q=1',PAYLOAD,None),
                ('/я file.txt',PAYLOAD,None),
                ('/chunk.bin', b''.join(CHUNKS),'/result.bin'),
                ('/raw.bin', PAYLOAD[:37],None),
                ('/dir/jump.bin', PAYLOAD[:37],'/jump.bin'),
                ('/cycle.bin',None,'/store.bin'),
                ('/short.bin',None,'/store.bin'),
                ('/invalid.bin',None,'/store.bin'),
                ('/missing.bin',None,'/store.bin'),
                ('/color.ppm',PPM,None)):
                type_text('http://'+authority+resource)
                d.key('ret')
                status('Save as (Enter to download)')
                if resource == '/raw.bin':
                    d.key('f3')
                    d.wait('folder chooser',lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
                    d.key('f4')
                    status('Save as (Enter to download)')
                if save_as:
                    type_text(save_as)
                if resource == '/chunk.bin':
                    for key in ('ctrl-a','ctrl-c','delete','ctrl-v'):
                        d.key(key)
                d.key('ret')
                status('HTTP error!' if expected is None else 'Download completed')
                result_path = save_as or resource.split('?')[0]
                if resource == '/я file.txt':
                    content = Fat32(disk.read_bytes(),long_names=True).read(result_path)
                else:
                    content = Fat32(disk.read_bytes()).read(result_path.upper())
                assert content == (PAYLOAD if expected is None else expected), result_path
                method, target, version, headers = server.requests[-1]
                expected_target = {'/dir/jump.bin':'/raw.bin', '/я file.txt':'/%D1%8F%20file.txt'}
                assert (method,target,version) == ('GET',expected_target.get(resource,resource),'HTTP/1.1')
                assert headers[b'host'] == authority.encode()
                assert headers[b'connection'].lower() == b'close'
            d.key('ret')
            d.wait('Open launches KIV with the downloaded PPM',
                   lambda f:f.count(bytes.fromhex('ab1937')*8)>64)
            d.key('esc')
            type_text('http://'+authority+'/cancel.bin')
            d.key('ret')
            status('Save as (Enter to download)')
            type_text('/store.bin')
            d.key('ret')
            assert server.cancel_started.wait(10)
            d.key('esc')
            server.finish_cancel.set()
            d.wait('cancelled download returns to the URL',lambda f:label(f,376,429,'Download','bdbdbd'))
            assert Fat32(disk.read_bytes()).read('/STORE.BIN') == PAYLOAD
        finally:
            server.finish_cancel.set()
            server.shutdown()
    d.key('esc')
    print('PASS: HTTPGet menu, TCP handshake, binary downloads spanning receive windows, chunked trailers, EOF, folder chooser, image association, errors, cancellation and atomic FAT32 preservation')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('disk',type=Path)
    args = ap.parse_args()
    check(args.art,args.disk)

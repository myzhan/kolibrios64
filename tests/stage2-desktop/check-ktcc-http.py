#!/usr/bin/env python3
"""Exercise guest KTCC clayer/http.h against a loopback-only HTTP server."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from io import BytesIO
import os
from pathlib import Path
import platform
import runpy
import shutil
import struct
import subprocess
import tempfile
import threading
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ARCHIVE = '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBHTTP.A'
UPLOAD = bytes((17*i+9) & 255 for i in range(196619))


def check_calls(trace, archive=None):
    # The guest HTTP.DEF describes the *transport*. KTCC's original
    # http.def describes the ten C functions in the static archive.
    rows = (HERE/'ktcc-http.def').read_text(encoding='ascii').splitlines()
    expected = set(rows[3:])
    assert rows[:3] == ['LIBRARY http.obj', '', 'EXPORTS prefix'] and len(expected) == 10
    if archive is not None:
        assert archive.startswith(b'!<arch>\n/ ')
        count = struct.unpack_from('>I', archive, 68)[0]
        symbols = archive[72+4*count:68+int(archive[56:66])].rstrip(b'\0').decode('ascii')
        assert set(symbols.split('\0')) == expected, symbols
    counts = {}
    for line in trace.decode('ascii').splitlines():
        tag, name, hits = line.split()
        assert tag == 'CALL' and name not in counts, line
        counts[name] = int(hits)
    assert counts.keys() == expected and min(counts.values()) >= 2, counts
    assert counts['http_send'] > 48 and counts['http_receive'] >= 20, counts
    print('PASS http.def 10/10 calls', counts)


class Peer(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'

    def setup(self):
        super().setup()
        self.requests = []
        self.server.connections.append(self.requests)

    def reply(self):
        n = int(self.headers.get('Content-Length', '0'))
        body = self.rfile.read(n)
        self.requests.append((self.path, self.headers.get_all('Connection')))
        if self.path.startswith('/ka/'):
            self.persistent(body)
            return
        if self.path == '/upload':
            assert body == UPLOAD and self.headers.get_all('Content-Length') == [str(len(UPLOAD))]
            body = b'bulk verified'
        if self.path == '/empty':
            assert self.headers.get_all('Content-Length') == ['0']
        self.server.seen.append((self.command, self.path, self.headers.get('X-KTCC'),
                                 self.headers.get('X-Test'), self.headers.get('Content-Type'),
                                 body))
        if self.path == '/get?q=1':
            data = (b'HTTP/1.1 103 Early Hints\r\nInterim: value\r\n\r\n'
                    b'HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\nX-Reply: first\r\n'
                    b'X-Note:\t  two words\r\nX-Reply: second\r\n\r\n'
                    b'3\r\nab\0\r\n4\r\ncdef\r\n0\r\nTrailer: ignore\r\n\r\n')
        elif self.path == '/head':
            data = b'HTTP/1.1 200 OK\r\nContent-Length: 128\r\n\r\n'
        elif self.path == '/post':
            data = b'HTTP/1.1 201 Created\r\nContent-Length: 6\r\n\r\nposted'
        elif self.path == '/upload':
            data = b'HTTP/1.1 201 Created\r\nContent-Length: 4\r\n\r\nbulk'
        elif self.path == '/probe':
            data = f'HTTP/1.1 200 OK\r\nContent-Length: {len(UPLOAD)}\r\n\r\n'.encode()
        elif self.path == '/empty':
            data = b'HTTP/1.1 204 No Content\r\n\r\n'
        elif self.path == '/stream':
            data = (b'HTTP/1.1 200 OK\r\nContent-Length: 7000\r\n\r\n' +
                    bytes((i*13) & 255 for i in range(7000)))
        else:
            data = b'HTTP/1.1 200 OK\r\nContent-Length: 1\r\nContent-Length: 7\r\n\r\n'
        self.wfile.write(data)

    def persistent(self, body):
        assert self.request_version == 'HTTP/1.1'
        assert self.headers['Host'] == f'10.0.2.2:{self.server.server_port}'
        if self.path == '/ka/chunks':
            self.wfile.write(b'HTTP/1.1 103 Interim\r\nConnection: close\r\n\r\n'
                             b'HTTP/1.1 200 A: custom\tstatus  \r\nX-Foo: a \t\r\n'
                             b'X-Foo:\tb\r\nConnection: keep-alive, x-close\r\n'
                             b'Transfer-Encoding: chunked\r\n\r\n'
                             b'1;foo=1\r\nx\r\n2\r\nyz\r\n0\r\nTail: end\r\n\r\n')
            return
        if self.path == '/ka/head':
            assert self.command == 'HEAD'
        if self.path == '/ka/post':
            assert self.command == 'POST' and body == b'x\0y'
        if self.path in ('/ka/eof', '/ka/short'):
            self.close_connection = True
        self.wfile.write({
            '/ka/head': b'HTTP/1.1 200 \r\nContent-Length: 70\r\n\r\n',
            '/ka/post': b'HTTP/1.1 201 Saved\r\nContent-Length: 2\r\n\r\nok',
            '/ka/empty': b'HTTP/1.1 204 No Content\r\n\r\n',
            '/ka/cached': b'HTTP/1.1 304 Not Modified\r\nContent-Length: 55\r\n\r\n',
            '/ka/stream': b'HTTP/1.1 200 OK\r\nContent-Length: 7000\r\n\r\n' + b'z'*7000,
            '/ka/close': (b'HTTP/1.1 200 OK\r\nConnection: keep-alive\r\n'
                          b'cOnNeCtIoN:\tFoo , cLoSe \t, keep-alive\r\nContent-Length: 0\r\n\r\n'),
            '/ka/old': b'HTTP/1.0 200 Old\r\nContent-Length: 0\r\n\r\n',
            '/ka/eof': b'HTTP/1.1 200 Until EOF\r\n\r\nend',
            '/ka/short': b'HTTP/1.1 200 OK\r\nContent-Length: 9\r\n\r\nshort',
            '/ka/conflict': (b'HTTP/1.1 200 OK\r\nContent-Length: 1\r\n'
                             b'Transfer-Encoding: chunked\r\n\r\n0\r\n\r\n'),
            '/ka/extra': b'HTTP/1.1 200 OK\r\nContent-Length: 1\r\n\r\nxy',
            '/ka/large': (b'HTTP/1.1 200 ' + b'r'*8179 + b'\r\nX: ' + b's'*8189 +
                          b'\r\nContent-Length: 0\r\n\r\n'),
        }[self.path])

    do_GET = do_HEAD = do_POST = reply


def check(work, bin_dir, local_http=None):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                      '/LIB/HTTP.K64', '/KOLIBRIOS/DEVELOP/TCC/LIB/HTTP.DEF')}
    manifest['/H.C'] = HERE / 'ktcc-http.c'
    if local_http:
        manifest['/LIB/HTTP.K64'] = local_http
        manifest['/HTTP.C'] = ROOT / 'user/ktcc/http.c'
        manifest['/AR.C'] = files['/KOLIBRIOS/DEVELOP/TCC/TINY_LIBMAKER.C']
    else:
        manifest[ARCHIVE] = files[ARCHIVE]
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with ThreadingHTTPServer(('127.0.0.1', 0), Peer) as server, \
            ThreadingHTTPServer(('127.0.0.1', 0), Peer) as other:
        server.seen = []
        threads = []
        for peer in (server, other):
            peer.connections = []
            thread = threading.Thread(target=peer.serve_forever, daemon=True)
            thread.start()
            threads.append(thread)
        try:
            art = work / 'guest'
            serial = art / 'serial.log'
            with hw['machine'](art, bin_dir, serial=f'file:{serial}', memory=256,
                               drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                               netdevs=('user,id=knet,ipv6=off',),
                               devices=('virtio-blk-pci,drive=desktop',
                                        'virtio-net-pci-non-transitional,netdev=knet')):
                ui, run, line, _ = ktcc['compiler_session'](art, disk)
                ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

                def execute(command, expected, status=0):
                    run(command)
                    if expected:
                        line(expected)
                    line(f'[Program exited] Status {status}')
                    ui.key('esc')

                ports = f'{server.server_port} {other.server_port}'
                execute('tcc -Werror /h.c -o /h.bin', 'TCC: /h.bin')
                execute(f'term --exec /h.bin {ports}', 'KTCC HTTP OK')
                # The external build must require libhttp.a, even though
                # the default header also works completely standalone.
                cmd = 'tcc -Werror -MD -DK64_HTTP_EXTERNAL /h.c -o /a.bin'
                execute(cmd, None, 1)
                if local_http:
                    execute('tcc -Werror -c /http.c', 'TCC: /http.o')
                    execute('tcc /ar.c -o /ar.bin', 'TCC: /ar.bin')
                    execute('term --exec /ar.bin rcs /libhttp.a /http.o', None)
                    cmd += ' -L/'
                execute(cmd + ' -lhttp', 'TCC: /a.bin')
                volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
                rule = volume.read('/A.D').upper().split()
                archive = b'/LIBHTTP.A' if local_http else ARCHIVE.encode()
                assert rule[0] == b'/A.BIN:' and archive in rule, rule
                execute(f'term --exec /a.bin {ports}', 'KTCC HTTP OK')
        finally:
            for peer, thread in zip((server, other), threads):
                peer.shutdown()
                thread.join()
        verify(server, other)
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    check_calls(volume.read('/INLINE.LOG'))
    check_calls(volume.read('/ARCHIVE.LOG'), volume.read(archive.decode()))
    print('PASS KTCC inline and -lhttp status lines, TCP reuse, framing, streams and URI helpers')


def verify(server, other, offline=False):
    expected = [
        ('GET', '/get?q=1', 'test', None, None, b''),
        ('HEAD', '/head', None, None, None, b''),
        ('POST', '/post', None, 'post', 'application/octet-stream', b'x\x00123'),
        ('GET', '/stream', None, None, None, b''),
        ('GET', '/stream', None, None, None, b''),
        ('GET', '/stream', None, None, None, b''),
        ('GET', '/broken', None, None, None, b''),
        ('POST', '/upload', None, 'bulk', 'application/octet-stream', b'bulk verified'),
        ('HEAD', '/probe', None, None, None, b''),
        ('POST', '/empty', None, None, 'application/octet-stream', b''),
    ]
    assert server.seen == expected * 2, server.seen

    def keep(*paths):
        return [('/ka/' + path, ['keep-alive']) for path in paths]
    sessions = [[(row[1], ['close'])] for row in expected if row[1] not in ('/upload', '/probe')]
    if offline:
        sessions.insert(-1, [])  # partial send aborted before a complete request
    sessions.insert(-1, [('/upload', ['keep-alive']), ('/probe', ['close'])])
    sessions += [keep('chunks', 'head', 'post', 'empty', 'cached', 'stream', 'close'),
                 keep('old'), keep('eof'), keep('short'), keep('conflict'), keep('extra'),
                 keep('large'), keep('empty'), keep('empty') + [('/ka/empty', ['close'])]]
    if offline:
        sessions += [keep('empty'), keep('empty')]
    assert server.connections == sessions * 2, server.connections
    assert other.connections == [keep('empty')] * 2, other.connections


def offline(work):
    """Replay the same peer without a network, including single-byte TCP reads."""
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2'))
    subprocess.run([fork / 'fasm2', HERE / 'http-host.asm', work / 'host.k64'], check=True)
    (work / 'clayer').mkdir()
    shutil.copyfile(ROOT / 'user/libhttp/http.h', work / 'clayer/k64_http.h')
    cc = [os.environ.get('CC', 'cc')]
    if platform.system() == 'Darwin':
        cc += ['-arch', 'x86_64']
    cc += ['-I.', '-idirafter', ROOT / 'user/ktcc/include', '-Wall', '-Werror', '-DHTTP_HOST_TEST',
           HERE / 'http-host.c', HERE / 'ktcc-http.c', '-o', 'client']
    servers = {p: SimpleNamespace(server_port=p, connections=[], seen=[]) for p in (8080, 8081)}
    for limit, extra in [(1, []), (4096, ['-DK64_HTTP_EXTERNAL', ROOT / 'user/ktcc/http.c'])]:
        subprocess.run(cc + extra, cwd=work, check=True)
        with subprocess.Popen(['./client', '8080', '8081'], cwd=work, stdin=subprocess.PIPE,
                              stdout=subprocess.PIPE, env=dict(os.environ, HTTP_READ_LIMIT=str(limit))) as proc:
            peer = None
            trace = bytearray()
            for line in proc.stdout:
                if line.startswith(b'C '):
                    assert peer is None
                    peer = Peer.__new__(Peer)
                    peer.server = servers[int(line[2:])]
                    peer.requests = []
                    peer.server.connections.append(peer.requests)
                elif line.startswith(b'S '):
                    peer.rfile = BytesIO(proc.stdout.read(int(line[2:])))
                    peer.wfile = BytesIO()
                    peer.handle_one_request()
                    assert not peer.rfile.read()
                    data = peer.wfile.getvalue()
                    proc.stdin.write(b'%d %d\n' % (len(data), peer.close_connection) + data)
                    proc.stdin.flush()
                elif line == b'D\n':
                    assert peer is not None
                    peer = None
                elif line.startswith(b'CALL '):
                    trace.extend(line)
                else:
                    assert line == b'KTCC HTTP OK\n' and peer is None, line
            assert proc.wait() == 0
            check_calls(trace)
    verify(*servers.values(), offline=True)
    print('PASS offline x86-64 HTTP module and C clients, 1-byte and 4096-byte reads')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--local-http', type=Path,
                        help='test this HTTP.K64 and build libhttp.a inside the guest')
    parser.add_argument('--offline', action='store_true', help='replay on an x86-64 host without sockets')
    args = parser.parse_args()
    folder = args.local_http.resolve().parent if args.local_http else Path('/tmp')
    if args.offline:
        folder = ROOT / 'build/eld/http'
        folder.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='k64-http.', dir=folder) as tmp:
        if args.offline:
            offline(Path(tmp))
        else:
            check(Path(tmp), args.bin_dir.resolve(), args.local_http)

#!/usr/bin/env python3
"""Exercise Pasta using a local HTTP fixture through QEMU user networking."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import runpy
import subprocess
import tempfile
import threading
import time
from types import SimpleNamespace
from urllib.parse import quote_from_bytes

from fixture_manifest import snapshot_manifest


desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']
builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
payload = ('UTF8 +&%?\r\nПривет'.encode() + b'+' * 32768)[:32768]
link = b'https://paste.example/test42'


class Peer(BaseHTTPRequestHandler):
    def do_POST(self):
        data = self.rfile.read(int(self.headers['Content-Length']))
        self.server.requests.append((self.path, self.headers['Content-Type'], data))
        if self.path == '/missing':
            self.wfile.write(b'HTTP/1.1 103 Early Hints\r\nLocation: https://wrong.example/\r\n\r\n')
        self.send_response({'/bad': 200, '/redirect': 307}.get(self.path, 201))
        if self.path != '/missing':
            self.send_header('Location', link.decode() if self.path == '/ok' else 'http://10.0.2.2/invalid')
        self.send_header('Content-Length', '4')
        self.end_headers()
        self.wfile.write(b'done')


def exercise(work, server):
    ui = desktop['Desktop'](work)
    ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (work / 'serial.log').read_text())

    def visible(label, y):
        pattern = runtime['glyph_line'](label, bytes(3), bytes.fromhex('eaeaea'))
        width = len(label) * 24
        pos = ((284 + y) * 1024 + 176) * 3
        return lambda rgb: all(rgb[pos + i * 3072:pos + i * 3072 + width] ==
                               pattern[i * width:(i + 1) * width] for i in range(16))

    def run(route, path='', expected='Paste link copied', cancel=False):
        endpoint = f'http://10.0.2.2:{server.server_port}/{route}'
        baseline = len(server.requests)
        ui.click(32, 754)
        ui.click(100, 699)
        keys = {'.': 'dot', '/': 'slash', ' ': 'spc', '-': 'minus', ':': 'shift-semicolon'}
        for c in ('pasta -u ' + endpoint + ' ' + path).rstrip():
            runtime['monitor'](work, f'sendkey {keys.get(c, c)} 24')
            time.sleep(.06)
        ui.key('ret')
        ui.move(820, 510)
        if expected.startswith('Need'):
            ui.wait('input rejected', visible(expected, 100))
        else:
            ui.wait('explicit publish', visible('Publish this text', 100))
            ui.wait('exact local endpoint', visible(endpoint, 77))
            assert len(server.requests) == baseline
            if not cancel:
                ui.click(580, 422)
                ui.move(820, 510)
                ui.wait(route, visible(expected, 100), timeout=40)
        ui.key('esc')
        ui.wait('Pasta closed', lambda rgb: not visible('Publish this text' if cancel else expected, 100)(rgb))
        assert len(server.requests) == baseline + (not cancel and not expected.startswith('Need'))

    run('ok', '/large.txt', expected='Need clipboard text')
    run('ok', '/paste.txt', cancel=True)
    run('ok', '/paste.txt')
    run('bad', expected='Expected HTTP 201')
    run('missing', expected='Expected HTTP 201')
    run('redirect', expected='Paste failed')
    run('ok')
    assert [entry[0] for entry in server.requests] == ['/ok', '/bad', '/missing', '/redirect', '/ok']
    for i, (_, mime, data) in enumerate(server.requests):
        assert mime == 'application/x-www-form-urlencoded'
        assert data == b'content=' + quote_from_bytes(link if i else payload, safe='').encode()


def check(work, bin_dir, source):
    mapping = builder['load_manifest'](snapshot_manifest(source, work / 'payloads', root))
    for name, content in (('paste.txt', payload), ('large.txt', payload + b'!')):
        (work / name).write_bytes(content)
        mapping['/' + name] = work / name
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=mapping)[0])
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=192, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', network=True)
    argv = launcher['qemu_argv'](opts, str(work), esp)
    with ThreadingHTTPServer(('127.0.0.1', 0), Peer) as server, (work / 'qemu.log').open('w') as log:
        server.requests = []
        threading.Thread(target=server.serve_forever, daemon=True).start()
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            exercise(work, server)
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
            server.shutdown()
    print('PASS Pasta explicit publish, 32 KiB UTF-8 file, clipboard, status, Location and redirect handling')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pasta-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())

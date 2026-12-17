#!/usr/bin/env python3
"""Replay an opt-in Synergy 1.x session on a disposable K64 desktop."""
import argparse
import os
from pathlib import Path
import runpy
import select
import socket
import struct
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import snapshot_manifest

here = Path(__file__).resolve().parent
helpers = runpy.run_path(str(here / 'demo-session.py'))
root = helpers['ROOT']
runtime = helpers['runtime']
launcher = runtime['runner']
builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))


def make_disk(work, source, port):
    app = root / 'user/synergyc'
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    manifest = builder['load_manifest'](snapshot_manifest(source, work / 'payloads', root))
    for name, path in [('SYNERGYC', app / 'synergyc.asm'), ('SYNTEST', here / 'synergy-input-probe.asm')]:
        out = work / (name + '.BIN')
        subprocess.run([host, "-iInclude 'fasm2.inc'", path, out],
                       env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
        manifest['/PROGRAMS/' + out.name] = out
    config = work / 'synergyc.ini'
    config.write_text(f'[local]\nname = k64-test\n[remote]\nip = 10.0.2.2\nport = {port}\n')
    manifest['/SYS/NETWORK/SYNERGYC.INI'] = config
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def packet(body):
    return struct.pack('!I', len(body)) + body


def receive(conn):
    def exact(n):
        data = bytearray()
        while len(data) < n:
            chunk = conn.recv(n - len(data))
            if not chunk:
                raise EOFError('guest closed Synergy stream early')
            data.extend(chunk)
        return bytes(data)
    size, = struct.unpack('!I', exact(4))
    assert 4 <= size <= 512
    return exact(size)


def check_peer(work, server):
    ui = helpers['Desktop'](work)
    serial = work / 'serial.log'
    ui.wait('desktop boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
    ui.click(32,754)
    ui.click(100,699)
    for key in 'syntest':
        ui.key(key)
    ui.key('ret')

    def expect(label, x, y, color):
        wanted = (tuple(color.to_bytes(3,'big')),)
        ui.wait(label, lambda f: helpers['pixels'](f, [(x,y)]) == wanted, timeout=12)

    expect('probe ready', 800, 160, 0x264fab)
    expect('client requires opt-in', 505, 386, 0x246d67)
    ui.key('ret')
    assert not select.select([server], [], [], .5)[0], 'connected before local button press'
    ui.click(577,397)
    server.settimeout(10)
    with server.accept()[0] as conn:
        conn.settimeout(8)
        greeting = b'Synergy\0\1\0\6'
        frame = packet(greeting)
        conn.sendall(frame[:2])
        time.sleep(.09)
        conn.sendall(frame[2:] + packet(b'QINF') + packet(b'CALV'))
        assert receive(conn) == greeting + struct.pack('!I',8) + b'k64-test'
        info = receive(conn)
        assert info[:4] == b'DINF' and struct.unpack_from('!HH',info,8) == (1024,768)
        assert receive(conn) == b'CALV' and receive(conn) == b'CNOP'
        # End a skipped clipboard frame at byte 16382, then split the
        # keepalive length prefix across both views of the receive ring.
        before = len(frame) + len(packet(b'QINF')) + len(packet(b'CALV'))
        pad = packet(b'DCLP' + bytes(16382 - before - 8))
        keepalive = packet(b'CALV')
        conn.sendall(pad + keepalive[:2])
        time.sleep(.1)
        conn.sendall(keepalive[2:])
        assert receive(conn) == b'CALV' and receive(conn) == b'CNOP'
        conn.sendall(packet(b'CINN' + struct.pack('!HHIH',825,184,1,0)))
        conn.sendall(packet(b'DMMV'+struct.pack('!HH',852,194)))
        assert receive(conn) == b'CNOP'
        conn.sendall(packet(b'DMDN\1') + packet(b'DMUP\1'))
        assert receive(conn)==b'CNOP' and receive(conn)==b'CNOP'
        expect('remote pointer clicked probe',800,160,0xef9b27)
        # Keep the key held across local Esc. The kernel must synthesize its
        # release without a matching network DKUP or a cooperative peer.
        conn.sendall(packet(b'DKDN' + struct.pack('!HHH',ord('a'),0,0x1e)))
        expect('remote key make',800,160,0x37da62)
        ui.key('esc')
        expect('local Esc released held key',800,160,0x24dce5)
        expect('client returned to idle',505,386,0x246d67)
        assert not conn.recv(1), 'TCP connection still active after Esc'
    assert not select.select([server], [], [], .4)[0], 'client reconnected without consent'


def check(work, bin_dir, source):
    with socket.socket() as server:
        server.bind(('127.0.0.1',0))
        server.listen(1)
        disk = make_disk(work,source,server.getsockname()[1])
        esp = launcher['make_esp'](str(work),str(bin_dir))
        opts = SimpleNamespace(qemu='qemu-system-x86_64',mem=192,cpu='qemu64,+popcnt',
                               disk=str(disk),desktop=True,display='none',network=True)
        argv = launcher['qemu_argv'](opts,str(work),esp)
        with (work/'qemu.log').open('w') as log:
            vm = subprocess.Popen(argv,cwd=work,stdout=log,stderr=subprocess.STDOUT)
            try:
                check_peer(work,server)
            except Exception:
                for name in ('qemu.log','serial.log'):
                    path = work/name
                    if path.exists():
                        print(path.read_text(errors='replace')[-1200:])
                raise
            finally:
                if vm.poll() is None:
                    vm.terminate()
                    vm.wait(timeout=10)
    print('PASS SynergyC local opt-in, fragmented hello, pointer, key and physical Esc release')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    parser.add_argument('--disk',type=Path,default=root/'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-synergy-',dir='/tmp') as directory:
        check(Path(directory),args.bin_dir.resolve(),args.disk.resolve())

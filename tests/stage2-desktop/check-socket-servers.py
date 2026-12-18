#!/usr/bin/env python3
"""Exercise the native TCP and UDP server demos from the desktop."""
import argparse
from pathlib import Path
import runpy
import shutil
import socket
import subprocess
import tempfile
from types import SimpleNamespace


desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']
HOST = '127.0.0.1'


def open_app(ui, name):
    ui.click(32, 754)
    ui.click(100, 699)
    for key in name:
        ui.key(key)
    ui.key('ret')
    ui.move(910, 140)


def console_line(text, row):
    literal = runtime['glyph_line'](text, bytes.fromhex('aaaaaa'), bytes(3))
    width = 8 * 3 * len(text)

    def matches(rgb):
        offset = (1024 * (248 + 16 * row) + 192) * 3
        return all(rgb[offset + i * 3072:offset + i * 3072 + width] ==
                   literal[i * width:(i + 1) * width] for i in range(16))

    return matches


def check(art, bin_dir, source):
    disk = art / 'disk.img'
    shutil.copyfile(source, disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', network=True)
    argv = launcher['qemu_argv'](args, str(art), esp)
    with socket.socket() as tcp_port, socket.socket(type=socket.SOCK_DGRAM) as udp_port:
        tcp_port.bind((HOST, 0))
        udp_port.bind((HOST, 0))
        tcp_addr, udp_addr = tcp_port.getsockname(), udp_port.getsockname()
    argv[argv.index('-netdev') + 1] += (
        f',hostfwd=tcp:{HOST}:{tcp_addr[1]}-:23,hostfwd=udp:{HOST}:{udp_addr[1]}-:23')
    with (art / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](art)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in
                    (art / 'serial.log').read_text())
            tcp_eof = console_line('Peer closed the connection.', 4)
            udp_ready = console_line('Listening for incoming UDP', 1)
            open_app(ui, 'tcpserv')
            ui.wait('TCP listener', console_line('Listening for incoming TCP', 1))
            with socket.create_connection(tcp_addr, timeout=10) as peer:
                with peer.makefile('rb') as reader:
                    greeting = reader.read(13)
                if greeting != b'Hello world!\0':
                    raise ValueError(f'TCP greeting was {greeting!r}')
                peer.sendall(b'First line\r\nSecond line\x1b')
                ui.wait('TCP CRLF', console_line('First line', 2))
                ui.wait('TCP input', console_line('Second line.', 3))
                peer.shutdown(socket.SHUT_WR)
                ui.wait('TCP EOF', tcp_eof)
            ui.key('ret')
            ui.wait('TCP window closed', lambda rgb: not tcp_eof(rgb))
            open_app(ui, 'udpserv')
            ui.wait('UDP listener', udp_ready)
            with socket.socket(type=socket.SOCK_DGRAM) as peer:
                peer.sendto(b'Datagram one', udp_addr)
                ui.wait('first datagram', console_line('Datagram one', 2))
                peer.sendto(b'Datagram two', udp_addr)
                ui.wait('second datagram', console_line('Datagram two', 3))
                # CR resets the column without scrolling away the listener.
                peer.sendto(b'\r' * 2048 + b'Across fragments', udp_addr)
                ui.wait('fragmented datagram', console_line('Across fragments', 4))
            ui.key('esc')
            ui.wait('UDP window closed', lambda rgb: not udp_ready(rgb))
            open_app(ui, 'udpserv')
            ui.wait('UDP port released', udp_ready)
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS TCP greeting, input and EOF, plus UDP reception and reopening')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-servers-') as work:
        check(Path(work), args.bin_dir.resolve(), args.disk.resolve())

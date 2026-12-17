#!/usr/bin/env python3
"""Verify the native WHOIS client with local Ethernet DNS and WHOIS peers."""
import argparse
from collections import deque
from pathlib import Path
import runpy
import struct
import tempfile
import time


here = Path(__file__).resolve().parent
network = runpy.run_path(str(here / 'check-network.py'))
desktop = runpy.run_path(str(here / 'demo-session.py'))
root = desktop['ROOT']
Fat32 = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']
guest_mac, peer_mac = network['DEFAULT_GUEST_MAC'], network['PEER_MAC']
guest_ip, peer_ip, dns_ip = (network[k] for k in ('GUEST_IP', 'PEER_IP', 'DNS_IP'))
checksum = network['checksum']
port = 43


def terminal_text(text):
    glyphs = desktop['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'),
                                              bytes.fromhex('10171f'))
    width = len(text) * 24

    def visible(rgb):
        for x, top in ((204, 234), (332, 354)):
            for row in range(17):
                start = ((top + row * 16) * 1024 + x) * 3
                if all(rgb[start + i * 3072:start + i * 3072 + width] ==
                       glyphs[i * width:(i + 1) * width] for i in range(16)):
                    return True
        return False

    return visible


def run_query(conn, art):
    send, frames = network['packet_link'](conn)
    ip_type = b'\x08\x00'
    arp_type = b'\x08\x06'
    queued = {6: deque(), 17: deque()}
    ui = desktop['Desktop'](art)
    keys = {'.': 'dot', ' ': 'spc', '-': 'minus', '"': 'shift-apostrophe'}

    def launch(command):
        ui.click(32, 754)
        ui.click(100, 699)
        for char in command:
            ui.key(keys.get(char, char))
        ui.key('ret')

    launch('whois www.fixture.test -f "who is.txt"')

    def deliver(protocol, payload, source):
        header = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(payload), 0, 0x4000,
                             64, protocol, 0, source, guest_ip)
        header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
        send(guest_mac + peer_mac + ip_type + header + payload)

    def packets(protocol):
        while queued[protocol]:
            yield queued[protocol].popleft()
        for frame in frames(8):
            if frame[12:14] == arp_type and frame[38:42] in (dns_ip, peer_ip):
                reply = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                send(guest_mac + peer_mac + arp_type + reply +
                     peer_mac + frame[38:42] + guest_mac + guest_ip)
            if frame[12:14] != ip_type or frame[23] not in queued:
                continue
            payload = frame[34:14 + int.from_bytes(frame[16:18], 'big')]
            if frame[23] == protocol:
                yield payload
            else:
                queued[frame[23]].append(payload)

    def answer_dns(host):
        question = b''.join(bytes([len(label)]) + label for label in host.split(b'.'))
        question += b'\0\0\x01\0\x01'
        for packet in packets(17):
            source, target = struct.unpack('!HH', packet[:4])
            if target != 53:
                continue
            if packet[20:] != question:
                raise ValueError(f'unexpected DNS question for {host!r}')
            reply = (packet[8:10] + struct.pack('!5H', 0x8180, 1, 1, 0, 0) + question +
                     b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 1, 4) + peer_ip)
            deliver(17, struct.pack('!4H', 53, source, len(reply) + 8, 0) + reply, dns_ip)
            return
        raise ValueError(f'DNS query missing for {host!r}')

    def read_tcp(predicate):
        for packet in packets(6):
            source, target, seq, ack, offset, flags = struct.unpack('!HHIIBB', packet[:14])
            if target == port and predicate(source, flags):
                return source, seq, ack, packet[(offset >> 4) * 4:]
        raise ValueError('WHOIS TCP segment timed out')

    def answer_whois(query, parts, ordinal):
        client, seq, _, _ = read_tcp(lambda _, flags: flags == 2)
        ours, theirs = seq + 1, 1000 + ordinal * 4096

        def segment(flags, data=b''):
            header = struct.pack('!HHIIBBHHH', port, client, theirs, ours, 0x50,
                                 flags, 2048, 0, 0)
            payload = header + data
            check = checksum(peer_ip + guest_ip + struct.pack('!BBH', 0, 6, len(payload)) + payload)
            deliver(6, payload[:16] + struct.pack('!H', check) + payload[18:], peer_ip)

        segment(0x12)
        theirs += 1
        request = b''
        while not request.endswith(b'\r\n'):
            _, seq, _, payload = read_tcp(lambda src, flags: src == client and flags & 8)
            if seq != ours or not payload:
                raise ValueError('unexpected WHOIS request sequence')
            ours += len(payload)
            request += payload
            segment(0x10)
        if request != query + b'\r\n':
            raise ValueError(f'unexpected WHOIS query {request!r}')
        for data in parts:
            segment(0x18, data)
            theirs += len(data)
        segment(0x11)
        theirs += 1
        _, seq, ack, _ = read_tcp(lambda src, flags: src == client and flags & 1)
        if ack != theirs:
            raise ValueError('WHOIS connection closed before all response bytes arrived')
        ours = seq + 1
        segment(0x10)

    steps = (
        (b'whois.iana.org', b'test', (b'about the TLD\r\nRe', b'fer: registry.test\r\n')),
        (b'registry.test', b'fixture.test', (b'Registrar WHOIS ', b'Server: registrar.test\r\n')),
        (b'registrar.test', b'fixture.test', (b'Domain: FIXTURE.TEST\r\n', b'Note: \x1bxyz\r\n')),
    )
    for i, (host, query, parts) in enumerate(steps):
        answer_dns(host)
        answer_whois(query, parts, i)
    expected = b''.join(b'\nResponse from ' + host + b':\n' + b''.join(parts)
                        for host, _, parts in steps)
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        volume = Fat32((art / 'disk.img').read_bytes(), long_names=True)
        entry = next((item for item in volume.root() if item.name.lower() == 'who is.txt'), None)
        if entry:
            if volume.read('/' + entry.name) != expected:
                raise ValueError('WHOIS report did not preserve the exact reply bytes')
            break
        time.sleep(.1)
    else:
        raise ValueError('WHOIS report was not committed')

    exited = terminal_text('[Program exited] Status 0')
    ui.wait('WHOIS report exit status', exited)
    ui.key('esc')
    ui.wait('WHOIS report terminal closed', lambda rgb: not exited(rgb))
    launch('whois example.test')
    answer_dns(b'whois.iana.org')
    answer_whois(b'test', (b'Terminal report: \x1bexample\r\n',), 3)
    ui.wait('WHOIS text output', terminal_text('Terminal report: .example'))
    ui.wait('WHOIS console exit status', exited)
    print('PASS WHOIS DNS, split referrals, quoted FAT32 output and terminal output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-whois-test-') as directory:
        art = Path(directory)
        disk = None
        if args.disk:
            disk = art / 'disk.img'
            disk.write_bytes(args.disk.read_bytes())
        network['check'](art, args.bin_dir.resolve(), existing_disk=disk, peer_check=run_query)

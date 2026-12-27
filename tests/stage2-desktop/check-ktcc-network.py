#!/usr/bin/env python3
"""Compile the KTCC TCP clients and serve DNS, HTTP and WHOIS over an isolated NIC."""
import argparse
from collections import deque
import gzip
import os
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
net = runpy.run_path(str(HERE / 'check-network.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
GUEST, PEER, DNS = (net[k] for k in ('GUEST_IP', 'PEER_IP', 'DNS_IP'))
MAC, NIC = net['PEER_MAC'], net['DEFAULT_GUEST_MAC']
checksum = net['checksum']


class Peer:
    """The VM's only Ethernet peer. No host DNS, IP forwarding or external server."""
    def __init__(self, link):
        self.send, self.frames = net['packet_link'](link)
        self.pending = {6: deque(), 17: deque()}
        self.sequence = 1000

    def deliver(self, proto, source, data):
        header = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(data), 1,
                             0x4000, 64, proto, 0, source, GUEST)
        header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
        self.send(NIC + MAC + net['IPV4'] + header + data)

    def receive(self, proto):
        while self.pending[proto]:
            yield self.pending[proto].popleft()
        for frame in self.frames(10):
            if frame[12:14] == net['ARP'] and frame[38:42] in (DNS, PEER):
                arp = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                self.send(NIC + MAC + net['ARP'] + arp + MAC + frame[38:42] + NIC + GUEST)
            if frame[12:14] != net['IPV4'] or frame[23] not in self.pending:
                continue
            ip = frame[14:34]
            kind = ip[9]
            target = DNS if kind == 17 else PEER
            assert ip[12:20] == GUEST + target and checksum(ip) == 0
            data = frame[34:14 + int.from_bytes(ip[2:4], 'big')]
            if kind == 6:
                assert not checksum(GUEST + PEER + struct.pack('!BBH', 0, 6, len(data)) + data)
            if kind == proto:
                yield data
            else:
                # A referral lookup may arrive before the previous stream closes.
                self.pending[kind].append(data)

    def dns(self, host, missing=False):
        question = b''.join(bytes([len(s)]) + s for s in host.split(b'.')) + b'\0\0\1\0\1'
        for udp in self.receive(17):
            source, target = struct.unpack_from('!HH', udp)
            assert target == 53 and udp[20:] == question, (target, udp[20:], question)
            dns = udp[8:10] + struct.pack('!5H', 0x8183 if missing else 0x8180,
                                         1, int(not missing), 0, 0) + question
            if not missing:
                dns += b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 1, 4) + PEER
            self.deliver(17, DNS, struct.pack('!4H', 53, source, len(dns) + 8, 0) + dns)
            return
        raise AssertionError(f'no DNS question for {host!r}')

    def exchange(self, port, expected, parts):
        def read(client, mask):
            for packet in self.receive(6):
                src, dst, seq, ack, offset, flags = struct.unpack_from('!HHIIBB', packet)
                if dst == port and (client is None or src == client) and flags & mask:
                    return src, seq, ack, packet[(offset >> 4) * 4:]
            raise AssertionError(f'no TCP segment to port {port} with flags {mask:#x}')

        client, seq, _, _ = read(None, 2)
        ack = (seq + 1) & 0xffffffff
        self.sequence += 65536

        def send(flags, data=b''):
            packet = struct.pack('!HHIIBBHHH', port, client, self.sequence, ack, 0x50,
                                 flags, 4096, 0, 0) + data
            check = checksum(PEER + GUEST + struct.pack('!BBH', 0, 6, len(packet)) + packet)
            self.deliver(6, PEER, packet[:16] + struct.pack('!H', check) + packet[18:])
            self.sequence += len(data) + int(bool(flags & 3))

        send(0x12)
        request = b''
        while len(request) < len(expected):
            _, seq, _, data = read(client, 8)
            assert seq == ack and data, (seq, ack, data)
            request += data
            assert expected.startswith(request), (request, expected)
            ack = (ack + len(data)) & 0xffffffff
            send(0x10)
        for part in parts:
            send(0x18, part)
        send(0x11)
        _, seq, received, extra = read(client, 1)
        assert seq == ack and received == self.sequence and not extra
        ack = (ack + 1) & 0xffffffff
        send(0x10)


def clients(link, art):
    peer = Peer(link)
    ui, run, line, _ = ktcc['compiler_session'](art)

    def finish(status, *messages):
        line(f'[Program exited] Status {status}')
        for message in messages:
            line(message)
        ui.key('esc')

    for stem in ('h', 'w'):
        run(f'tcc -Werror /{stem}.c -o /{stem}.bin -lnetwork')
        finish(0, f'TCC: /{stem}.bin')
    print('PASS guest KTCC compilation of http_tcp_demo.c and whois.c')

    def http(host, port, *parts):
        peer.dns(host)
        authority = host if port == 80 else host + b':' + str(port).encode()
        request = b'GET /en/ HTTP/1.1\r\nHost: ' + authority + b'\r\nConnection: close\r\n\r\n'
        peer.exchange(port, request, parts)

    run('term --exec /h.bin')
    http(b'kolibrios.org', 80, b'HTTP/1.1 200 O', b'K\r\nConnection: close\r\n\r\n',
         b'a' * 512, b'\r\nSecond read: \x1bcomplete\r\n')
    finish(0, 'Second read: .complete')
    run('term --exec /h.bin isolated.http.fixture.example.test 8080')
    http(b'isolated.http.fixture.example.test', 8080)
    finish(1, 'Empty response')
    run('term --exec /h.bin missing.test')
    peer.dns(b'missing.test', missing=True)
    finish(1, 'Host missing.test not found!')
    print('PASS HTTP default URL, split response, explicit port, EOF and NXDOMAIN')

    whois = 'term --exec /w.bin www.fixture.test -f /report.txt'
    run(whois)
    steps = (
        (b'whois.iana.org', b'test', (b'about this TLD\r\nRe', b'fer: registry.test\r\n')),
        (b'registry.test', b'fixture.test', (b'Registrar WHOIS ', b'Server: registrar.test\r\n')),
        (b'registrar.test', b'fixture.test', (b'Domain: FIXTURE.TEST\r\n', b'Data: ' + b'x' * 1000,
                                             b'y' * 900 + b'\r\nEnd of report: \x1bxyz\r\n')),
    )
    for host, query, parts in steps:
        peer.dns(host)
        peer.exchange(43, query + b'\r\n', parts)
    finish(0)

    def read_report():
        volume = ktcc['Fat32']((art / 'disk.img').read_bytes(), long_names=True)
        return volume.read('/REPORT.TXT')

    report = read_report()
    expected = bytearray()
    for i, (host, query, parts) in enumerate(steps):
        if i:
            label = b'TLD' if i == 1 else b'Registrar'
            expected += b'\n' + label + b' Whois server is : ' + host + b'\n'
        expected += b'\nResolving: ' + host + b' ...\nFound ip: 10.0.2.2 \n'
        expected += b'\nQuerying for: ' + query + b' ...\nDone\n'
        if not i:
            expected += b'\n\nResponse is:\n\n'
        expected += b''.join(parts)
    assert report == expected, report
    print('PASS WHOIS split referrals, three DNS queries and exact response bytes in FAT32 report')

    # Fail after staging the first reply. A partial second lookup must
    # leave the first complete report readable under the original name.
    run(whois)
    peer.dns(b'whois.iana.org')
    peer.exchange(43, b'test\r\n', (b'Refer: broken.test\r\n',))
    peer.dns(b'broken.test', missing=True)
    finish(1, 'Whois query failed')
    assert read_report() == report
    run('term --exec /w.bin fixture.test')
    peer.dns(b'whois.iana.org')
    peer.exchange(43, b'test\r\n', (b'Terminal report: \x1bxyz\r\n',))
    finish(0, 'Terminal report: .xyz')
    print('PASS WHOIS failed referral preserves old report, console filters control bytes')

    run('tcc -Werror /m.c -o /m.bin -lmbedtls -lnetwork')
    finish(0, 'TCC: /m.bin')
    run('term --exec /m.bin')
    peer.dns(b'transport.test')
    peer.exchange(4422,b'request',(b'split ',b'answer'))
    peer.dns(b'missing.transport.test',missing=True)
    finish(0,'Transport OK')
    print('PASS Mbed TLS socket API, TCP split receive, EOF, double close and NXDOMAIN')


def check(art, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                      '/LIB/NETWORK.K64', '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBNETWORK.A')}
    lib='/KOLIBRIOS/DEVELOP/TCC/LIB/LIBMBEDTLS.A'
    manifest[lib]=files[lib]
    manifest['/M.C']=HERE/'ktcc-mbedtls-net.c'
    manifest['/H.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/HTTP_TCP_DEMO.C']
    manifest['/W.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/WHOIS.C']
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    def exercise(link, session):
        try:
            clients(link, session)
        except Exception:
            # Socket timeouts bypass Desktop.wait's normal failure capture.
            if dest := os.environ.get('K64_TEST_FAILURE_DIR'):
                evidence = Path(dest)
                evidence.mkdir(parents=True, exist_ok=True)
                try:
                    frame = net['runtime']['logical_capture'](session, 'failed.ppm')
                    (evidence / 'screen.ppm.gz').write_bytes(gzip.compress(frame))
                except (OSError, ValueError):
                    pass
            raise
    net['check'](art, bin_dir, existing_disk=disk, peer_check=exercise)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-net.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())

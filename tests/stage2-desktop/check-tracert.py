#!/usr/bin/env python3
"""Exercise native Tracert against a controlled Ethernet and ICMP peer."""
import argparse
from pathlib import Path
import runpy
import shutil
import struct
import tempfile


here = Path(__file__).resolve().parent
network = runpy.run_path(str(here / 'check-network.py'))
desktop = runpy.run_path(str(here / 'demo-session.py'))
root = desktop['ROOT']
checksum = network['checksum']
guest_mac, peer_mac = network['DEFAULT_GUEST_MAC'], network['PEER_MAC']
guest_ip, gateway, dns = (network[key] for key in ('GUEST_IP', 'PEER_IP', 'DNS_IP'))
target = bytes((10, 0, 3, 99))
arp, ipv4 = b'\x08\x06', b'\x08\x00'
question = b'\x07fixture\x04test\0\0\x01\0\x01'


def visible(label, columns=(0,)):
    glyphs = desktop['runtime']['glyph_line'](label, bytes.fromhex('e9edf2'),
                                              bytes.fromhex('10171f'))
    width = len(label) * 24

    def matches(rgb):
        for x, top in ((204, 234), (332, 354)):
            for row in range(17):
                for col in columns:
                    start = ((top + row*16)*1024 + x + col*8)*3
                    if all(rgb[start + i*3072:start + i*3072 + width] ==
                           glyphs[i*width:(i + 1)*width] for i in range(16)):
                        return True
        return False

    return matches


def check_peer(conn, art):
    send, frames = network['packet_link'](conn)
    ui = desktop['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 699)
    keys = {' ': 'spc', '.': 'dot'}
    for key in 'tracert fixture.test':
        ui.key(keys.get(key, key))
    ui.key('ret')

    def deliver(proto, payload, source):
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(payload), 1, 0, 64,
                         proto, 0, source, guest_ip)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send(guest_mac + peer_mac + ipv4 + ip + payload)

    def error(probe, kind, code, source):
        report = bytes((kind, code)) + b'\0'*6 + probe[:28]
        report = report[:2] + struct.pack('!H', checksum(report)) + report[4:]
        deliver(1, report, source)

    expected_ttl = 1
    answered_ptrs = 0
    for frame in frames(14):
        if frame[12:14] == arp and frame[38:42] in (gateway, dns):
            header = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
            send(guest_mac + peer_mac + arp + header + peer_mac + frame[38:42] +
                 guest_mac + guest_ip)
            continue
        if frame[12:14] != ipv4 or frame[23] != 17:
            continue
        ip = frame[14:14 + int.from_bytes(frame[16:18], 'big')]
        udp = ip[20:]
        src, dest = struct.unpack('!HH', udp[:4])
        if dest == 53:
            asked = udp[20:]
            if ip[16:20] != dns:
                raise ValueError('unexpected DNS query for Tracert')
            if asked == question and expected_ttl == 1:
                kind, data = 1, target
            elif asked == b'\x012\x012\x010\x0210\x07in-addr\x04arpa\0\0\x0c\0\x01':
                kind, data = 12, b'\x06router\x07fixture\0'
                answered_ptrs |= 1
            elif asked == b'\x0299\x013\x010\x0210\x07in-addr\x04arpa\0\0\x0c\0\x01':
                kind, data = 12, b'\x06target\x07fixture\0'
                answered_ptrs |= 2
            else:
                raise ValueError(f'unexpected DNS question {asked!r}')
            reply = (udp[8:10] + struct.pack('!5H', 0x8180, 1, 1, 0, 0) + asked +
                     b'\xc0\x0c' + struct.pack('!HHIH', kind, 1, 1, len(data)) + data)
            deliver(17, struct.pack('!4H', 53, src, len(reply) + 8, 0) + reply, dns)
            if answered_ptrs == 3:
                break
            continue
        if dest != 33434:
            continue
        pseudo = guest_ip + target + struct.pack('!BBH', 0, 17, len(udp))
        if (ip[8] != expected_ttl or ip[12:20] != guest_ip + target or
                checksum(ip[:20]) or checksum(pseudo + udp) or udp[8:] != b'K64TR'):
            raise ValueError(f'invalid UDP traceroute probe at TTL {expected_ttl}')
        if expected_ttl == 1:
            bogus = ip[:4] + bytes((ip[4] ^ 1,)) + ip[5:]
            error(bogus, 11, 0, bytes((10, 0, 2, 88)))
            error(ip, 11, 0, gateway)
        elif expected_ttl == 3:
            error(ip, 3, 3, target)
        expected_ttl += 1
    else:
        raise ValueError(f'UDP traceroute probe {expected_ttl} did not arrive')

    ui.wait('first hop', visible('[10.0.2.2]  router.fixture', range(9, 17)))
    ui.wait('silent hop', visible('2  *  Timeout'))
    ui.wait('destination', visible('[10.0.3.99]  target.fixture', range(9, 17)))
    ui.wait('successful exit after destination', visible('[Program exited] Status 0'))
    print('PASS Tracert DNS, increasing TTL, quote validation, timeout and destination')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tracert-test-', dir='/tmp') as directory:
        art = Path(directory)
        disk = art / 'disk.img'
        shutil.copyfile(args.disk, disk)
        network['check'](art, args.bin_dir.resolve(), existing_disk=disk, peer_check=check_peer)

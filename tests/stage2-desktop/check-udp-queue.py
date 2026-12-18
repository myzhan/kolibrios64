#!/usr/bin/env python3
"""Verify two UDP endpoints, ordered burst reception, overflow and wrap."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-network.py'))
ROOT = net['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def large_datagrams(send, frames):
    remote, guest = net['PEER_IP'], net['GUEST_IP']
    mac, nic = net['PEER_MAC'], net['GUEST_MAC']
    checksum = net['checksum']

    def roundtrip(packet, protocol, expected):
        length = len(packet) - 34
        for start in reversed(range(0, length, 1480)):
            stop = start + 1480 if start + 1480 < length else None
            send(net['ip_fragment'](packet, 400, start, stop))
            time.sleep(.015)
        data = bytearray()
        ident = None
        for frame in frames(15):
            if frame[12:14] != net['IPV4'] or frame[23] != protocol:
                continue
            total, current, field = struct.unpack_from('!HHH', frame, 16)
            if ident is None:
                ident = current
            assert frame[:12] == mac + nic and frame[26:34] == guest + remote
            assert 20 < total <= 1500 and total + 14 <= len(frame)
            assert checksum(frame[14:34]) == 0 and ident == current
            if protocol == 17:
                assert frame[22] == 37, 'UDP fragment lost socket TTL'
            assert field & 0xc000 == 0 and (field & 8191) * 8 == len(data)
            data.extend(frame[34:14 + total])
            if not field & 0x2000:
                assert bytes(data) == expected, (len(data), len(expected))
                return
            assert len(data) % 8 == 0
        raise ValueError(f'incomplete protocol {protocol} reply after {len(data)} bytes')

    payload = bytes(i * 17 % 251 for i in range(65507))
    def datagram(src, dst, source, target):
        length = 8 + len(payload)
        body = struct.pack('!HHHH', source, target, length, 0) + payload
        check = checksum(src + dst + struct.pack('!BBH', 0, 17, length) + body)
        return body[:6] + struct.pack('!H', check or 65535) + payload

    hdr = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 65535, 400, 0, 64, 17, 0, remote, guest)
    packet = nic + mac + net['IPV4'] + hdr + datagram(remote, guest, 41001, 54321)
    roundtrip(packet, 17, datagram(guest, remote, 54321, 41001))
    request = net['echo_request'](400, payload[:8193])
    reply = bytes(4) + request[38:]
    roundtrip(request, 1, bytes(2) + struct.pack('!H', checksum(reply)) + reply[4:])
    print('PASS: 65507-byte UDP round trip, peek, short buffer, oversize rejection and fragmented ICMP')


def bursts(peer, art):
    send, frames = net['packet_link'](peer)
    remote, guest = net['PEER_IP'], net['GUEST_IP']
    mac, nic = net['PEER_MAC'], net['GUEST_MAC']

    def packet(value, dest=54321, *, source=remote, target=guest, link=nic):
        udp = struct.pack('!HHHH', 42000+value, dest, 12, 0) + struct.pack('<I', value)
        hdr = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 32, value, 0, 64, 17, 0, source, target)
        hdr = hdr[:10] + struct.pack('!H', net['checksum'](hdr)) + hdr[12:]
        wire = link + mac + net['IPV4'] + hdr + udp
        if value == 24:
            wire = net['ip_options'](wire, bytes.fromhex('94040000'))
        send(wire)

    Desktop(art).key('meta_l-r')
    announced = False
    expected = 22
    broadcast = b'\xff' * 6
    for frame in frames(15):
        if frame[12:14] == net['ARP']:
            if frame[38:42] == guest:
                assert not announced and frame[:12] == broadcast + nic
                assert frame[20:32] == b'\x00\x01' + nic + guest
                announced = True
                continue
            assert frame[38:42] == remote, 'unexpected ARP for a local or broadcast destination'
        if frame[12:14] == net['IPV4'] and frame[23] == 17 and frame[36:38] == struct.pack('!H', 54321):
            assert expected in (22, 23, 24)
            address, link = {
                22: (broadcast[:4], broadcast),
                23: (guest[:3] + b'\xff', broadcast),
                24: (bytes((239, 171, 52, 86)), bytes.fromhex('01005e2b3456')),
            }[expected]
            assert frame[:12] == link + nic and frame[26:34] == guest + address
            assert frame[22] == {22:128, 23:37, 24:1}[expected]
            if expected == 24:
                packet(93, target=address, link=bytes.fromhex('01005e2b3457'))
                packet(94, target=guest, link=link)
                packet(95, source=address, target=address, link=link)
            assert net['checksum'](frame[14:34]) == 0
            assert net['checksum'](frame[26:34] + struct.pack('!BBH', 0, 17, 12) + frame[34:46]) == 0
            assert frame[42:46] == struct.pack('<I', expected)
            packet(90, source=bytes((127, 0, 0, 1)))
            packet(91, source=guest)
            packet(92, target=bytes((10, 0, 3, 255)), link=broadcast)
            packet(expected, target=address, link=link)
            expected = expected+1 if expected<24 else 0
            continue
        if frame[12:14] == net['ARP'] and frame[38:42] == remote:
            send(nic + mac + net['ARP'] + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                 + mac + remote + nic + guest)
            continue
        if frame[12:14] != net['IPV4'] or frame[23] != 17 or frame[34:38] != struct.pack('!HH',54321,41000):
            continue
        stage, = struct.unpack_from('<I', frame, 42)
        assert stage == expected, (stage, expected)
        if stage == 99:
            assert announced, "guest ARP announcement missing"
            large_datagrams(send, frames)
            print('PASS UDP local routes, limited and directed broadcasts, link multicast with IPv4 options, source filtering, 10 packets, overflow, wrap, short buffer and sender metadata')
            return
        if stage == 0:
            for value in range(10):
                packet(value)
            packet(999)  # full queue drops the newest packet
            expected = 6
        else:
            for value in range(10,16):
                packet(value)
            expected = 99
        packet(777, 54322)
    raise ValueError(f'no UDP signal for stage {expected}')


def loopback(art, bin_dir, assembler, fork, builder, *, dhcp):
    hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
    model = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
    probe = art / 'loop.bin'
    mode = 'dhcp' if dhcp else 'disabled'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iEXPECTED_INTERFACES = {2 if dhcp else 1}',
                    HERE / 'loopback-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    disk = art / 'loop.img'
    settings = art / 'network.ini'
    settings.write_bytes(f'[ip1]\r\nip_type={mode}\r\n'.encode())
    files = {'/PROGRAMS/RUN.BIN': probe, '/SETTINGS/NETWORK.INI': settings}
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    guest = art / mode
    devices = ['virtio-blk-pci,drive=desktop']
    backends = []
    if dhcp:
        # An isolated hub keeps carrier up without an answering DHCP server.
        backends.append('hubport,id=isolated,hubid=0')
        devices.append('virtio-net-pci,disable-modern=on,netdev=isolated')
    serial = guest / 'serial.log'
    with hw['machine'](guest, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=devices, netdevs=backends):
        hw['wait_frame'](guest, 'boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        deadline = time.monotonic() + 20
        while time.monotonic() < deadline:
            try:
                result = model['Fat32'](disk.read_bytes()).read('/LOOP.TXT')
            except model['Fat32Error']:
                time.sleep(.2)
                continue
            if result == b'+':
                print(f'PASS: {mode}, interface counters, loopback Ping, connected UDP filtering, socket readiness, TCP accept, duplex data, EOF and closed-port reset')
                return
            if result:
                raise ValueError(f'{mode} loopback probe failed at stage {result!r}')
        raise ValueError('loopback probe did not finish')


def input_model(art, bin_dir, disk):
    hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
    model = (HERE / 'network-input-model.inc').read_text()
    fixture = hw['fixture_kernel'](art / 'input-model', bin_dir, [
        ('net/tcp-input.inc', 'tcp_input_enqueue:', model + '\ntcp_input_enqueue:'),
        ('desktop/desktop.inc', '        call    tcp_input_drain',
         '        call    network_input_probe\n        call    tcp_input_drain'),
    ])
    guest = art / 'input'
    serial = guest / 'serial.log'
    with hw['machine'](guest, fixture, serial=f'file:{serial}',
                       drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=('virtio-blk-pci,drive=desktop,disable-modern=on',)):
        hw['wait_frame'](guest, 'net-input', lambda _: serial.exists() and
                         'K64-NET-INPUT-' in serial.read_text())
        if 'K64-NET-INPUT-OK' not in serial.read_text():
            raise ValueError('TCP timer, queue or ARP table invariant failed')
    print('PASS: TCP RTT, backoff, persist, congestion window, fast recovery, queue saturation, FIFO wrap, page cleanup, ARP eviction and expiry')


def check(art, bin_dir, nics=('virtio-net-pci',)):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'udp-queue-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    for dhcp in (False, True):
        loopback(art, bin_dir, assembler, fork, builder, dhcp=dhcp)
    disk = art / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    for nic in dict.fromkeys(nics):
        print(f'UDP peer on {nic}')
        net['check'](art / nic, bin_dir, nic=nic, existing_disk=disk, peer_check=bursts)
    input_model(art, bin_dir, disk)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--nic', action='append', help='repeat to share the other probes',
                        choices=('virtio-net-pci', 'e1000', 'rtl8139', 'pcnet', 'ne2k_pci', 'tulip', 'e1000e'))
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-udp-queue-',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.nic or ['virtio-net-pci'])

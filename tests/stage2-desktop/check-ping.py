#!/usr/bin/env python3
"""Check the native Ping console client through Run, Terminal and a QEMU NIC."""
import argparse
import os
import subprocess
import time
from pathlib import Path
import runpy
import shutil
import struct
import tempfile

trace = runpy.run_path(str(Path(__file__).with_name('check-tracert.py')))
network = trace['network']
checksum = network['checksum']
guest_mac, peer_mac = network['DEFAULT_GUEST_MAC'], network['PEER_MAC']
guest, gateway, dns = (network[key] for key in ('GUEST_IP', 'PEER_IP', 'DNS_IP'))
target = trace['target']
arp, ipv4 = network['ARP'], network['IPV4']


def check_peer(conn, art):
    ui = trace['desktop']['Desktop'](art)
    send, frames = network['packet_link'](conn)

    def command_line(command):
        for ch in command:
            ui.key({' ': 'spc', '.': 'dot', '-': 'minus', '/': 'slash'}.get(ch, ch))
        ui.key('ret')

    def launch(command):
        ui.click(32, 754)
        ui.click(100, 699)
        command_line(command)

    def expect(text, columns=(0,)):
        ui.wait(text, trace['visible'](text, columns), timeout=12)

    def packet(proto, data, source, ttl=52):
        header = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20+len(data), 1, 0, ttl,
                             proto, 0, source, guest)
        header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
        return guest_mac + peer_mac + ipv4 + header + data

    def icmp(body, source, ident=0, ttl=52):
        data = body[:2] + struct.pack('!H', checksum(body)) + body[4:]
        frame = packet(1, data, source, ttl)
        if len(data) > 1480:
            send(network['ip_fragment'](frame, ident, 1480))
            send(network['ip_fragment'](frame, ident, 0, 1480))
        else:
            send(frame)

    launch('ping fixture.test -n 5 -i 7 -l 1501 -w 200')
    seen = set()
    message = bytearray()
    for frame in frames(22):
        if frame[12:14] == arp and frame[38:42] in (gateway, dns):
            header = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
            send(guest_mac + peer_mac + arp + header + peer_mac + frame[38:42] +
                 guest_mac + guest)
            continue
        if frame[12:14] != ipv4:
            continue
        ip = frame[14:14 + int.from_bytes(frame[16:18], 'big')]
        if ip[9] == 17 and ip[16:20] == dns:
            udp = ip[20:]
            assert udp[20:] == trace['question']
            reply = (udp[8:10] + struct.pack('!5H', 0x8180, 1, 1, 0, 0) + udp[20:] +
                     b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 1, 4) + target)
            send(packet(17, struct.pack('!HH', 53, int.from_bytes(udp[:2], 'big')) +
                        struct.pack('!HH', len(reply)+8, 0) + reply, dns))
            continue
        if ip[9] != 1:
            continue
        assert frame[:12] == peer_mac + guest_mac and ip[12:20] == guest + target
        assert ip[8] == 7 and not checksum(ip[:20])
        ident, field = struct.unpack_from('!HH', ip, 4)
        if not message:
            assert field == 0x2000 and len(ip) == 1500 and ident not in seen
            first = ip[:28]
        else:
            assert field == 185 and ip[4:6] == first[4:6]
        message.extend(ip[20:])
        if field & 0x2000:
            continue
        seen.add(ident)
        assert message[:2] == bytes((8, 0)) and not checksum(bytes(message))
        assert message[8:] == (b'abcdefghijklmnopqrstuvwxyz012345'*47)[:1501]
        if len(seen) == 1:
            echo = bytes(4) + message[4:]
            # Valid checksum but altered data must not complete the request.
            icmp(echo[:-1] + b'!', target, 101, ttl=19)
            icmp(echo, target, 102)
        elif len(seen) == 2:
            icmp(bytes((3, 1)) + bytes(6) + first[:-1] + bytes((first[-1] ^ 1,)), gateway)
            icmp(bytes((11, 0)) + bytes(6) + first, gateway)
        elif len(seen) == 3:
            icmp(bytes((3, 1)) + bytes(6) + first, gateway)
        elif len(seen) == 4:
            # The ARP cache is warm. A timestamp taken from the *next*
            # ARP retry would underflow, shifting TTL out of its columns.
            icmp(bytes(4) + message[4:], target, 103, ttl=51)
        else:
            break
        message.clear()
    else:
        raise ValueError(f'only {len(seen)} Ping probes arrived')
    expect('Answer from 10.0.3.99  bytes=1501')
    expect('TTL=52', range(42, 52))
    expect('TTL=51', range(42, 52))
    expect('From 10.0.2.2  TTL exceeded')
    expect('From 10.0.2.2  Destination unreachable, code 1')
    expect('Timeout')
    expect('5 packets sent, 2 packets received')
    expect('[Program exited] Status 0')
    ui.key('esc')
    launch('ping -t -l 65500 127.0.0.2')
    expect('Answer from 127.0.0.2  bytes=65500')
    ui.key('ctrl-c')
    expect('Statistics')
    expect('[Program exited] Status 0')
    ui.key('esc')
    ui.click(854, 160)
    ui.click(854, 160)
    expect('0:/> ')
    command_line('run -c /programs/ping.bin -t -w 9000 10.0.2.99')
    expect('Pinging 10.0.2.99 with 32 data bytes')
    ui.key('ctrl-c')
    expect('1 packets sent, 0 packets received')
    # An interrupted request must release the probe for the next process.
    command_line('run -c /programs/ping.bin -n 1 127.0.0.1')
    expect('Answer from 127.0.0.1  bytes=32')
    expect('1 packets sent, 1 packets received')
    print('PASS Ping DNS, options, fragmentation, ICMP errors, data checks, timeout, loopback and Ctrl+C')


def concurrent(art, bin_dir):
    here = Path(__file__).resolve().parent
    root = trace['root']
    model = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    art.mkdir(parents=True, exist_ok=True)
    probe = art / 'run.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", here / 'concurrent-ping.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])

    def result():
        try:
            return model['Fat32'](disk.read_bytes()).read('/PROBE.TXT')
        except model['Fat32Error']:
            return None

    def peer(conn, work):
        send, frames = network['packet_link'](conn)
        trace['desktop']['Desktop'](work).key('meta_l-r')
        requests = {}
        ids = set()
        for frame in frames(10):
            if frame[12:14] == arp and frame[38:42] == gateway:
                header = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                send(guest_mac + peer_mac + arp + header + peer_mac + gateway + guest_mac + guest)
                continue
            if frame[12:14] != ipv4 or frame[30:34] != gateway:
                continue
            ip = frame[14:14 + int.from_bytes(frame[16:18], 'big')]
            assert not checksum(ip[:20])
            if ip[9] == 17:
                assert ip[8] == 3 and ip[28:] == b'K64TR'
                role, serial = 'T', ip[4:6]
            elif ip[9] == 1:
                assert not checksum(ip[20:]) and ip[20] == 8
                role = 'P' if ip[28:] == b'K64PING!' else chr(ip[8])
                serial = ip[26:28]
            else:
                continue
            assert role in 'ATBPD' and role not in requests and serial not in ids
            requests[role] = ip
            ids.add(serial)
            if len(requests) == 5:
                break
        else:
            raise ValueError(f'concurrent probes {list(requests)}, guest result {result()!r}')

        # Same target and payload for A and B. Reply out of order and
        # duplicate B while D waits for its own independent deadline.
        for role in 'BBTPA':
            ip = requests[role]
            if role == 'T':
                src = bytes((10, 0, 2, 88))
                body = bytes((11,)) + bytes(7) + ip[:28]
            else:
                src = gateway
                body = bytes(4) + ip[24:]
            body = body[:2] + struct.pack('!H', checksum(body)) + body[4:]
            head = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20+len(body), 1, 0,
                               ord(role)-10, 1, 0, src, guest)
            head = head[:10] + struct.pack('!H', checksum(head)) + head[12:]
            send(guest_mac + peer_mac + ipv4 + head + body)
        deadline = time.monotonic() + 12
        while time.monotonic() < deadline:
            data = result()
            if data:
                if data != b'+':
                    raise ValueError(f'concurrent Ping failed at {data!r}')
                return
            time.sleep(.15)
        raise ValueError('concurrent probes failed to finish')

    network['check'](art, bin_dir, existing_disk=disk, peer_check=peer)
    print('PASS concurrent Ping, Tracert, duplicate replies, process exit and timeout')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=trace['root']/'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ping-', dir='/tmp') as tmp:
        art = Path(tmp)
        disk = art/'disk.img'
        shutil.copyfile(args.disk, disk)
        network['check'](art, args.bin_dir.resolve(), existing_disk=disk, peer_check=check_peer)
        concurrent(art / 'parallel', args.bin_dir.resolve())

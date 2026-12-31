#!/usr/bin/env python3
"""Exercise Ethernet, ARP and IPv4 echo on an isolated QEMU link."""

import argparse
import os
from pathlib import Path
import runpy
import shutil
import socket
import struct
import subprocess
import tempfile
import time
from types import SimpleNamespace

REPO = Path(__file__).resolve().parents[2]
launcher = runpy.run_path(str(REPO / 'tools/run-qemu-debug.py'))
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
DEFAULT_GUEST_MAC = bytes.fromhex('525400123456')
LEGACY_ECM_MAC = bytes.fromhex('400102030405')
QEMU_8_ECM_MAC = b'\x40' + DEFAULT_GUEST_MAC[1:]
REPLACEMENT_ECM_MAC = bytes.fromhex('525400123457')
GUEST_MAC = DEFAULT_GUEST_MAC
PEER_MAC = bytes.fromhex('525400aabb01')
GUEST_IP = bytes((10, 0, 2, 15))
PEER_IP = bytes((10, 0, 2, 2))
DNS_IP = bytes((10, 0, 2, 3))
ARP = b'\x08\x06'
IPV4 = b'\x08\x00'


def checksum(data):
    if len(data) & 1:
        data += b'\x00'
    total = sum(struct.unpack(f'!{len(data) // 2}H', data))
    while total >> 16:
        total = (total & 0xffff) + (total >> 16)
    return (~total) & 0xffff


def arp_request(target=GUEST_IP):
    return (b'\xff' * 6 + PEER_MAC + ARP + struct.pack('!HHBBH', 1, 0x800, 6, 4, 1)
            + PEER_MAC + PEER_IP + b'\x00' * 6 + target)


def echo_request(sequence, payload, flags=0, corrupt=False):
    message = struct.pack('!BBHHH', 8, 0, 0, 0x2345, sequence) + payload
    check = checksum(message) ^ int(corrupt)
    message = message[:2] + struct.pack('!H', check) + message[4:]
    header = (struct.pack('!BBHHHBBH', 0x45, 0, 20 + len(message), 0x3456,
                          flags, 64, 1, 0) + PEER_IP + GUEST_IP)
    header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
    return GUEST_MAC + PEER_MAC + IPV4 + header + message


NIC_NAMES = {'tulip': 'DEC 21143 Tulip', 'virtio-net-pci': 'VirtIO Ethernet', 'rtl8139': 'Realtek RTL8139C+', 'pcnet': 'AMD PCnet-PCI',
             'ne2k_pci': 'Realtek RTL8029', 'e1000': 'Intel 8254x Ethernet',
             'e1000-82544gc': 'Intel 8254x Ethernet', 'e1000-82545em': 'Intel 8254x Ethernet'}

NIC_NAMES['virtio-net-pci-non-transitional'] = 'VirtIO Ethernet'
NIC_NAMES['e1000e'] = 'Intel 82574L Ethernet'
NIC_NAMES['igb'] = 'Intel 82576 Ethernet'
NIC_NAMES['usb-net'] = 'USB RNDIS'
NIC_NAMES['usb-ecm'] = 'USB CDC-ECM'
USB_NICS = ('usb-net', 'usb-ecm')
NIC_NAMES.update(dict.fromkeys(('i82550', 'i82551', 'i82557a', 'i82557b', 'i82557c',
                                'i82558a', 'i82558b', 'i82559a', 'i82559b', 'i82559c',
                                'i82559er', 'i82562', 'i82801'), 'Intel PRO/100'))


def packet_link(peer):
    buffer = bytearray()

    def send(frame):
        peer.sendall(struct.pack('!I', len(frame)) + frame)

    def frames(seconds):
        deadline = time.monotonic() + seconds
        while time.monotonic() < deadline:
            while len(buffer) >= 4:
                size = struct.unpack_from('!I', buffer)[0]
                if size > 65536:
                    raise ValueError('QEMU socket frame exceeded its length limit')
                if len(buffer) < size + 4:
                    break
                packet = bytes(buffer[4:size + 4])
                del buffer[:size + 4]
                yield packet
            peer.settimeout(min(0.20, max(0.01, deadline - time.monotonic())))
            try:
                chunk = peer.recv(65536)
            except socket.timeout:
                continue
            if not chunk:
                raise ValueError('QEMU closed the NIC link')
            buffer.extend(chunk)

    return send, frames


def ip_options(packet, options, *, corrupt=False):
    assert len(options) % 4 == 0 and len(options) <= 40
    header = bytearray(packet[14:34] + options)
    header[0] = 0x45 + len(options) // 4
    struct.pack_into('!H', header, 2, len(packet) - 14 + len(options))
    header[10:12] = bytes(2)
    struct.pack_into('!H', header, 10, checksum(header) ^ int(corrupt))
    return packet[:14] + header + packet[34:]


def ip_fragment(packet, ident, start, stop=None, *, flags=0, corrupt=False):
    part = packet[34 + start:None if stop is None else 34 + stop]
    header = bytearray(packet[14:34])
    field = start // 8 | (0x2000 if stop is not None else 0) | flags
    struct.pack_into('!HHH', header, 2, 20 + len(part), ident, field)
    header[10:12] = bytes(2)
    struct.pack_into('!H', header, 10, checksum(header) ^ int(corrupt))
    return packet[:14] + header + part


def check_fragments(send, frames):
    def fragment(seq, start, stop=None, **options):
        send(ip_fragment(echo_request(seq, payload), seq, start, stop, **options))

    def expect(sequences, seconds):
        pending = set(sequences)
        for packet in frames(seconds):
            if len(packet) < 42 or packet[12:14] != IPV4 or packet[23] != 1:
                continue
            total, ident, field = struct.unpack_from('!HHH', packet, 16)
            body = packet[34:14+total]
            if (ident not in pending or field or total != 28 + len(payload)
                    or packet[:12] != PEER_MAC + GUEST_MAC or packet[26:34] != GUEST_IP + PEER_IP
                    or checksum(packet[14:34]) or checksum(body) or body[:2] != bytes(2)
                    or body[4:] != struct.pack('!HH', 0x2345, ident) + payload):
                raise ValueError(f'bad or unexpected reassembled reply {ident}')
            pending.remove(ident)
        if pending:
            raise ValueError(f'missing reassembled replies {pending}')

    payload = bytes(range(25))  # 33 bytes with ICMP header, one-byte tail
    def option_frame(seq, options, start=0, stop=None, **kw):
        packet = ip_fragment(echo_request(seq, payload), seq, start, stop)
        return ip_options(packet, bytes.fromhex(options), **kw)

    send(option_frame(110, '01 01 00 00'))
    expect([110], 1)
    send(option_frame(111, '94 04 00 00', 16))
    send(option_frame(111, '94 04 00 00 01 01 00 00', 0, 16))
    expect([111], 1)
    send(option_frame(112, '01 ' * 40))
    expect([112], 1)
    send(option_frame(113, '01 01 01 94'))  # truncated length
    send(option_frame(114, '44 00 00 00'))  # zero length
    send(option_frame(115, '94 08 00 00'))  # beyond IHL
    send(option_frame(116, '00 01 00 00'))  # nonzero padding
    send(option_frame(117, '01 01 00 00', corrupt=True))
    send(option_frame(118, '83 07 04 01 02 03 04 00'))
    send(option_frame(119, '89 07 04 01 02 03 04 00'))
    fragment(120, 0, 16)
    send(option_frame(120, '07 03 04 00', 16))  # no copy bit on later fragment
    send(option_frame(121, '94 02 00 00'))
    send(option_frame(122, '01 ' * 40)[:50])  # truncated IP header
    expect([], 1)
    print('PASS: IPv4 variable IHL, full-header checksum, copied options and malformed TLVs')
    # With a 60-byte first header, a last fragment at payload offset
    # 65504 cannot fit. The entire set must be freed in either order.
    for seq in (123, 124):
        first = option_frame(seq, '01 ' * 40, 0, 16)
        tail = ip_fragment(echo_request(seq, bytes(65500)), seq, 65504)
        for part in ((first, tail) if seq == 123 else (tail, first)):
            send(part)
        fragment(seq, 0, 16)
        fragment(seq, 16)
        expect([seq], 1)
    fragment(100, 0, 16)
    fragment(101, 32)
    fragment(100, 32)
    fragment(101, 16, 32)
    fragment(101, 0, 16)
    expect([101], 1)
    fragment(100, 16, 32)
    expect([100], 1)
    fragment(102, 0, 16)
    fragment(102, 8, 24)         # overlap must invalidate the set
    fragment(102, 16)
    fragment(103, 0, 16, flags=0x4000)
    fragment(103, 16)
    fragment(104, 0, 16, corrupt=True)
    fragment(104, 16)
    fragment(105, 0, 15)         # non-final fragment requires eight-byte alignment
    fragment(105, 16)
    fragment(108, 0, 16)
    fragment(108, 16, flags=0x8000)
    fragment(106, 0, 16)
    expect([], 17)               # 15 seconds from first arrival
    fragment(106, 16)
    expect([], 1)
    fragment(106, 0, 16)
    expect([106], 1)
    payload = bytes(range(256)) * 5 + bytes(192)
    fragment(107, 0, 800)
    fragment(107, 800)
    expect([107], 1)
    print('PASS: IPv4 reassembly, holes, overlap, bad headers, expiration and MTU boundary')


def check_link(peer, art, dns, tftp, config, tcp=False, nic='virtio-net-pci', listen=False,
               sntp=False, dhcp=False, *, link_toggle=False, msi_disk=None):
    global GUEST_MAC
    send, frames = packet_link(peer)

    def arp_reply(mac):
        return (PEER_MAC + mac + ARP + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                + mac + GUEST_IP + PEER_MAC + PEER_IP)

    wanted = arp_reply(GUEST_MAC)
    begin = time.monotonic() + 10
    while time.monotonic() < begin:
        send(arp_request(bytes((10, 0, 2, 99))))
        send(arp_request())
        answers = [packet for packet in frames(0.4) if len(packet) >= 42 and packet[12:14] == ARP]
        # QEMU 8 replaces the first MAC byte in its ECM string descriptor.
        # Some earlier releases use a fixed descriptor instead.
        if nic == 'usb-ecm' and answers:
            for mac in (LEGACY_ECM_MAC, QEMU_8_ECM_MAC):
                if answers[0][:42] == arp_reply(mac):
                    GUEST_MAC = mac
                    wanted = arp_reply(mac)
                    break
        for packet in answers:
            if packet[:42] != wanted:
                raise ValueError(f'incorrect ARP reply: {packet[:42].hex()}, expected {wanted.hex()}')
        if answers:
            break
    else:
        raise ValueError('no ARP reply from the selected NIC')
    print(f'PASS: {nic} receives and transmits ARP')

    send(echo_request(1, b'bad-checksum', corrupt=True))
    send(echo_request(2, b'fragment', flags=0x2000))
    payload = b'odd-payload'
    send(echo_request(3, payload, flags=0x4000))
    found = False
    for packet in frames(2):
        if len(packet) < 42 or packet[12:14] != IPV4:
            continue
        length = struct.unpack_from('!H', packet, 16)[0]
        if length > len(packet) - 14 or length < 28:
            raise ValueError('invalid length on an IPv4 reply')
        header, message = packet[14:34], packet[34:14 + length]
        if packet[:12] != PEER_MAC + GUEST_MAC or header[12:20] != GUEST_IP + PEER_IP:
            raise ValueError('IPv4 reply has incorrect endpoints')
        if checksum(header) or checksum(message):
            raise ValueError('IPv4 reply has an incorrect checksum')
        if message[:2] != b'\x00\x00' or message[4:8] != struct.pack('!HH', 0x2345, 3):
            raise ValueError('guest replied to corrupted or fragmented input')
        if message[8:] != payload:
            raise ValueError('ICMP reply payload differs')
        found = True
    if not found:
        raise ValueError('no valid IPv4 echo reply')
    print('PASS: IPv4 and odd-length ICMP checksums, echo payload, incomplete fragment and checksum rejection')

    # Exercise ring boundary crossings, odd-length PIO and all four RTL8139 TX slots.
    for seq in range(4, 72 if nic in USB_NICS else 36):
        size = 1459 + seq % 8
        if seq == 4 and nic in USB_NICS:
            # End the ECM Ethernet frame or the RNDIS message on a USB packet
            # boundary, exercising the required ZLP or in-message padding.
            size = 22 if nic == 'usb-ecm' else 42
        data = bytes((i + seq) % 256 for i in range(size))
        send(echo_request(seq, data))
        for packet in frames(2):
            if (packet[:14] == PEER_MAC + GUEST_MAC + IPV4 and packet[34:36] == b'\0\0'
                    and packet[38:42] == struct.pack('!HH', 0x2345, seq)):
                if packet[42:42+len(data)] != data or checksum(packet[34:42+len(data)]):
                    raise ValueError(f'{nic} corrupted echo {seq}')
                break
        else:
            raise ValueError(f'{nic} lost echo {seq}')
    print(f'PASS: {nic} sustained bidirectional near-MTU frames')

    if nic == 'virtio-net-pci' and config:
        check_fragments(send, frames)
    if dhcp:
        check_dhcp = runpy.run_path(str(Path(__file__).with_name('dhcp-peer.py')))['check']
        check_dhcp(art, send, frames, checksum, GUEST_MAC, PEER_MAC)
        return
    if sntp:
        check_sntp = runpy.run_path(str(Path(__file__).with_name('sntp-peer.py')))['check']
        check_sntp(art, send, frames, checksum, GUEST_MAC, PEER_MAC, GUEST_IP, PEER_IP, DNS_IP)
        return
    if listen:
        check_server = runpy.run_path(str(Path(__file__).with_name('tcp-listen-peer.py')))['check']
        check_server(art, send, frames, checksum, GUEST_MAC, PEER_MAC, GUEST_IP, PEER_IP)
        return
    if tcp:
        check_tcp = runpy.run_path(str(Path(__file__).with_name('tcp-peer.py')))['check']
        check_tcp(art, send, frames, checksum, GUEST_MAC, PEER_MAC, GUEST_IP, PEER_IP, DNS_IP, ip_fragment)
        if not (dns or tftp or config):
            return
    check_apps(art, send, frames, dns, tftp, config, nic, prior_tcp=tcp, link_toggle=link_toggle, msi_disk=msi_disk)
    if nic in USB_NICS:
        monitor = runtime['monitor']
        serial = art / 'serial.log'
        before = serial.read_text().count('K64-USB-SLOT-RELEASED')
        monitor(art, 'device_del usbnic')
        deadline = time.monotonic() + 10
        while serial.read_text().count('K64-USB-SLOT-RELEASED') <= before:
            if time.monotonic() >= deadline:
                raise ValueError('USB network slot was not retired')
            time.sleep(.05)
        send(arp_request())
        if any(packet[:42] == wanted for packet in frames(.4)):
            raise ValueError('removed USB adapter still answered ARP')
        reply = monitor(art, 'device_add usb-net,id=usbnic2,netdev=knet,bus=usbnext.0,port=1,mac=52:54:00:12:34:57')
        if 'error' in reply.lower():
            raise ValueError(reply)
        replacement_mac = {
            LEGACY_ECM_MAC: LEGACY_ECM_MAC,
            QEMU_8_ECM_MAC: QEMU_8_ECM_MAC[:1] + REPLACEMENT_ECM_MAC[1:],
        }.get(GUEST_MAC, REPLACEMENT_ECM_MAC)
        wanted = arp_reply(replacement_mac)
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            send(arp_request())
            if any(packet[:42] == wanted for packet in frames(.4)):
                print(f'PASS: {NIC_NAMES[nic]} stops on removal and resumes after replacement')
                break
        else:
            raise ValueError('replacement USB adapter did not answer ARP')
        if nic == 'usb-net':
            check_usb_standby(art, send, frames, wanted, arp_reply)


def check_usb_standby(art, send, frames, wanted, arp_reply):
    # Both RNDIS devices have the same driver kind and root port number.
    # An idle adapter must not unbind the live one when unplugged.
    serial = art / 'serial.log'

    def monitor(command):
        reply = runtime['monitor'](art, command)
        if 'error' in reply.lower():
            raise ValueError(reply)

    def change(command, marker):
        before = serial.read_text().count(marker)
        monitor(command)
        deadline = time.monotonic() + 10
        while serial.read_text().count(marker) <= before:
            if time.monotonic() >= deadline:
                raise ValueError(f'no {marker} after {command}')
            time.sleep(.05)

    def answer(tx, rx, expected):
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            tx(arp_request())
            if any(packet[:42] == expected for packet in rx(.4)):
                return
        raise ValueError('selected RNDIS controller did not answer ARP')

    with socket.socket() as listener:
        listener.bind(('127.0.0.1', 0))
        listener.listen(1)
        listener.settimeout(8)
        addr, port = listener.getsockname()
        monitor(f'netdev_add socket,id=standby,connect={addr}:{port}')
        peer, _ = listener.accept()
        with peer:
            standby_tx, standby_rx = packet_link(peer)
            attach = ('device_add usb-net,id=spare,netdev=standby,bus=usbnet.0,'
                      'port=1,mac=52:54:00:12:34:58')
            change(attach, 'K64-USB-DEVICE')
            change('device_del spare', 'K64-USB-SLOT-RELEASED')
            answer(send, frames, wanted)
            change(attach, 'K64-USB-DEVICE')
            change('device_del usbnic2', 'K64-USB-SLOT-RELEASED')
            answer(standby_tx, standby_rx, arp_reply(bytes.fromhex('525400123458')))
    print('PASS: inactive RNDIS removal preserves traffic and standby takes over on active unplug')


def verify_msi_report(rows, nic='e1000e'):
    if nic == 'igb':
        adapters = {line[:7] for line in rows if '  8086:10C9  CMD ' in line}
        if not any(line[:7] in adapters and ' MSI-X ' in line and ' RX TX' in line for line in rows):
            raise ValueError('82576 did not report both RX and TX MSI-X deliveries')
        return
    adapters = {line[:7] for line in rows if '  8086:10D3  CMD ' in line}
    if not adapters or not any(line[:7] in adapters and ' MSI vectors 1/' in line
                               and line.endswith(' seen') for line in rows):
        raise ValueError('82574L did not report an MSI delivery after ARP and ICMP')


def check_apps(art, send, frames, dns, tftp, config, nic, *, prior_tcp=False, link_toggle=False, msi_disk=None):
    monitor = runtime['monitor']
    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.05)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.18)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def expect(name, x, y, value, ink='ade8f4', background='182532', timeout=15):
        goal = runtime['glyph_line'](value, bytes.fromhex(ink), bytes.fromhex(background))
        until = time.monotonic() + timeout
        while time.monotonic() < until:
            image = runtime['logical_capture'](art, 'network-current.ppm')
            if runtime['crop'](image, x, y, len(value) * 8, 16) == goal:
                return
            time.sleep(0.12)
        raise ValueError(f'missing {value!r} in {name}')

    if msi_disk is not None:
        click(32, 754)
        click(100, 699)
        expect('run', 214, 252, 'Open a program')
        keys(*'pcidev', 'ret')
        expect('pci', 336, 356, 'PCI Device Enumerator', '172737', 'ffffff')
        keys('f3', 'f2')
        expect('msi', 336, 644, 'Saved /PCIRES.TXT', '172737', 'ffffff')
        fat = runpy.run_path(str(Path(__file__).with_name('check-native.py')))['Fat32']
        rows = fat(msi_disk.read_bytes()).read('/PCIRES.TXT').decode('ascii').splitlines()
        verify_msi_report(rows, nic)
        keys('esc')
        print(f'PASS: {nic} message interrupts reached the BSP during Ethernet traffic')

    click(32, 754)
    click(100, 544)
    click(300, 648)
    click(500, 518)
    expect('ping', 216, 240, 'Ping')
    keys('ret')

    answered = False
    for packet in frames(2):
        if len(packet) >= 42 and packet[12:14] == ARP and packet[38:42] == PEER_IP:
            send(GUEST_MAC + PEER_MAC + ARP + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                 + PEER_MAC + PEER_IP + GUEST_MAC + GUEST_IP)
        elif len(packet) >= 50 and packet[12:14] == IPV4 and packet[34] == 8:
            length = struct.unpack_from('!H', packet, 16)[0]
            ip = packet[14:34]
            icmp = packet[34:14 + length]
            if packet[:12] != PEER_MAC + GUEST_MAC or ip[12:20] != GUEST_IP + PEER_IP:
                raise ValueError('outbound ping has incorrect endpoints')
            if checksum(ip) or checksum(icmp) or icmp[8:] != b'K64PING!':
                raise ValueError('outbound ping has an incorrect checksum or payload')
            reply = b'\x00' * 4 + icmp[4:]
            reply = reply[:2] + struct.pack('!H', checksum(reply)) + reply[4:]
            ip_reply = ip[:10] + b'\x00\x00' + PEER_IP + GUEST_IP
            ip_reply = ip_reply[:10] + struct.pack('!H', checksum(ip_reply)) + ip_reply[12:]
            send(GUEST_MAC + PEER_MAC + IPV4 + ip_reply + reply)
            answered = True
            break
    if not answered:
        raise ValueError('guest Ping sent no IPv4 echo')
    expect('ping-reply', 216, 345, 'Echo reply:')
    keys('delete', '1', '0', 'dot', '0', 'dot', '2', 'dot', '9', '9', 'ret')
    expect('ping-timeout', 216, 345, 'Request timed out.')
    keys('esc')

    click(32, 754)
    click(100, 544)
    click(300, 726)
    expect('netstat', 216, 240, 'Network status')
    expect('netstat-device', 216, 271, NIC_NAMES[nic], 'e9edf2')
    expect('netstat-mac', 397, 308, GUEST_MAC.hex(':').upper(), 'e9edf2')
    expect('netstat-ipv4', 397, 336, '10.0.2.15', 'e9edf2')
    if nic == 'virtio-net-pci':
        keys('pgup')
        expect('loopback-device', 216, 271, 'Loopback', 'e9edf2')
        expect('loopback-address', 397, 336, '127.0.0.1', 'e9edf2')
        keys('tab')
        expect('loopback-mask', 397, 372, '255.0.0.0', 'e9edf2')
        expect('loopback-mtu', 397, 456, '65535', 'e9edf2')
        click(610, 314)
        expect('adapter-mtu', 397, 456, '1500', 'e9edf2')
        expect('ip-counts', 578, 456, 'IPv4 RX', 'acbccd')
        keys('tab')
        if prior_tcp:  # HTTP resolved DNS before the peer
            keys('down')
        expect('arp-peer', 216, 462, '10.0.2.2', 'e9edf2')
        expect('arp-mac', 360, 462, PEER_MAC.hex(':').upper(), 'e9edf2')
        expect('arp-ready', 536, 462, 'Resolved', 'e9edf2')
        expect('arp-target', 216, 484, '10.0.2.99', 'e9edf2')
        expect('arp-pending', 536, 484, 'Pending', 'e9edf2')
        if config:
            expect('arp-expired', 397, 308, '2' if prior_tcp else '1', 'e9edf2', timeout=25)
            expect('arp-still-valid', 536, 462, 'Resolved', 'e9edf2')
        keys('pgdn')
        expect('arp-count-local', 397, 308, '0', 'e9edf2')
        expect('arp-loopback', 397, 372, '0', 'e9edf2')
        click(720, 390)
        expect('icmp-loopback', 397, 400, '0', 'e9edf2')
        keys('tab', 'tab')
        expect('tcp-queued', 216, 484, 'Packets queued', 'acbccd')
        expect('tcp-local', 397, 456, '0', 'e9edf2')
        keys('pgdn')
        # A short header and a bad TCP checksum must both reach the
        # input queue and be accounted for only on the physical NIC.
        for segment in (bytes(12), bytes(12) + b'\x50' + bytes(7)):
            header = (struct.pack('!BBHHHBBH', 0x45, 0, 20 + len(segment), 0x3456,
                                  0, 64, 6, 0) + PEER_IP + GUEST_IP)
            header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
            send(GUEST_MAC + PEER_MAC + IPV4 + header + segment)
        expect('tcp-dropped', 397, 456, '3' if prior_tcp else '2', 'e9edf2')
        expect('tcp-drained', 397, 484, '0', 'e9edf2')
        keys('pgdn', 'tab')
        expect('loopback-bytes', 216, 428, 'Received bytes', 'acbccd')
        keys('pgdn')
        expect('netstat-return', 216, 271, NIC_NAMES[nic], 'e9edf2')
        expect('download-label', 216, 482, 'Download (kB/s)', 'acbccd')
        expect('upload-label', 578, 482, 'Upload (kB/s)', 'acbccd')
        digits = {runtime['glyph_line'](c, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
                  for c in '123456789'}
        # Drive both directions until one full rate sample is visible.
        until = time.monotonic() + 8
        seq = 800
        while time.monotonic() < until:
            for _ in range(4):
                send(echo_request(seq, bytes(1400)))
                seq += 1
            list(frames(.12))
            screen = runtime['logical_capture'](art, 'network-rates.ppm')
            if all(runtime['crop'](screen, x, 482, 8, 16) in digits for x in (397, 700)):
                break
        else:
            raise ValueError('missing live RX/TX rates')
        keys('pgup')
        expect('local-idle', 397, 482, '0', 'e9edf2')
        keys('pgdn')
        expect('down-idle', 397, 482, '0', 'e9edf2')
        expect('up-idle', 700, 482, '0', 'e9edf2')
        keys('tab')
        expect('configure-button', 226, 482, 'Configure', 'e9edf2', '263b4c')
        click(250, 492)
        expect('configure-app', 344, 360, 'Network devices')
        keys('esc')
        expect('configure-return', 397, 456, '1500', 'e9edf2')
        click(620, 360)  # Physical
    if link_toggle:
        runtime['monitor'](art, 'set_link knet off')
        expect('carrier-loss', 397, 271, 'Link down', 'acbccd')
        runtime['monitor'](art, 'set_link knet on')
        expect('carrier-return', 397, 271, '         ', 'acbccd')
    keys('esc')
    print('PASS: menu Ping crafts echo traffic, reports reply and timeout, and Network status lists the NIC')
    if not (dns or tftp or config):
        return

    click(32, 754)
    click(100, 544)
    click(300, 648)
    click(500, 596)
    expect('dns', 216, 240, 'DNS lookup')

    def dns_query(labels, resolver=DNS_IP, next_hop=DNS_IP):
        keys(*labels[0], 'dot', *labels[1], 'ret')
        for packet in frames(2):
            if len(packet) >= 42 and packet[12:14] == ARP and packet[38:42] == next_hop:
                send(GUEST_MAC + PEER_MAC + ARP + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                     + PEER_MAC + next_hop + GUEST_MAC + GUEST_IP)
            elif len(packet) >= 54 and packet[12:14] == IPV4 and packet[23] == 17:
                ip = packet[14:34]
                src, dst, length, _ = struct.unpack_from('!HHHH', packet, 34)
                udp = packet[34:34 + length]
                question = b''.join(bytes((len(label),)) + label.encode() for label in labels)
                question += b'\x00\x00\x01\x00\x01'
                if dst != 53 or src < 49152 or ip[12:20] != GUEST_IP + resolver:
                    raise ValueError('DNS query has incorrect endpoints')
                if checksum(ip) or checksum(ip[12:20] + struct.pack('!BBH', 0, 17, length) + udp):
                    raise ValueError('DNS query has an incorrect checksum')
                if udp[10:20] != b'\x01\x00\x00\x01' + b'\x00' * 6 or udp[20:] != question:
                    raise ValueError('incorrect DNS question')
                return src, udp[8:10], question
        raise ValueError('guest sent no DNS query')

    def send_dns(port, payload, corrupt=False, resolver=DNS_IP, *, split=False):
        length = 8 + len(payload)
        header = (struct.pack('!BBHHHBBH', 0x45, 0, 20 + length, 0, 0, 64, 17, 0) + resolver + GUEST_IP)
        header = header[:10] + struct.pack('!H', checksum(header)) + header[12:]
        udp = struct.pack('!HHHH', 53, port, length, 0) + payload
        check = checksum(resolver + GUEST_IP + struct.pack('!BBH', 0, 17, length) + udp) or 0xffff
        check ^= int(corrupt)
        udp = udp[:6] + struct.pack('!H', check) + udp[8:]
        packet = GUEST_MAC + PEER_MAC + IPV4 + header + udp
        if split:
            send(ip_fragment(packet, 101, 16))
            send(ip_fragment(packet, 101, 0, 16))
        else:
            send(packet)

    port, transaction, question = dns_query(('example', 'test'))
    header = transaction + struct.pack('!HHHHH', 0x8180, 1, 2, 0, 0)
    answer = b''.join(b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 60, 4) + ip
                      for ip in (bytes((192, 0, 2, 4)), bytes((198, 51, 100, 8))))
    # A valid negative answer from the wrong resolver must not end the query.
    send_dns(port, transaction + struct.pack('!HHHHH', 0x8183, 1, 0, 0, 0) + question,
             resolver=PEER_IP)
    send_dns(port, header + question + answer, corrupt=True)
    time.sleep(0.15)
    send_dns(port, header + question + answer[:-1])
    time.sleep(0.15)
    send_dns(port, header + question + answer, split=nic == 'virtio-net-pci' and config)
    expect('dns-first-address', 220, 381, '192.0.2.4', 'e9edf2')
    expect('dns-second-address', 220, 403, '198.51.100.8', 'e9edf2')
    keys('delete')
    port, transaction, question = dns_query(('missing', 'test'))
    send_dns(port, transaction + struct.pack('!HHHHH', 0x8183, 1, 0, 0, 0) + question)
    expect('dns-nxdomain', 216, 354, 'Host name not found.')
    keys('esc')
    print('PASS: UDP pseudo-header checksums, DNS compressed records, malformed reply rejection and NXDOMAIN')
    if not (tftp or config):
        return

    click(32, 754)
    click(100, 544)
    click(300, 648)
    click(500, 492)
    expect('tftp', 216, 240, 'TFTP')
    keys('tab', *'fixture', 'dot', *'bin', 'ret')

    def tftp_packet(destination, matches):
        for packet in frames(4):
            if len(packet) >= 42 and packet[12:14] == ARP and packet[38:42] == PEER_IP:
                if not link_toggle:
                    raise ValueError('UDP did not reuse the Ping peer ARP mapping')
                send(GUEST_MAC + PEER_MAC + ARP + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                     + PEER_MAC + PEER_IP + GUEST_MAC + GUEST_IP)
                continue
            if len(packet) < 42 or packet[12:14] != IPV4 or packet[23] != 17:
                continue
            ip = packet[14:34]
            source_port, port, length, _ = struct.unpack_from('!HHHH', packet, 34)
            udp = packet[34:34 + length]
            if port != destination or not matches(udp[8:]):
                continue
            if ip[12:20] != GUEST_IP + PEER_IP or checksum(ip):
                raise ValueError('incorrect TFTP IPv4 frame')
            if checksum(ip[12:20] + struct.pack('!BBH', 0, 17, length) + udp):
                raise ValueError('incorrect TFTP UDP checksum')
            return source_port, udp[8:]
        raise ValueError(f'expected TFTP packet to port {destination} was not sent')

    def tftp_reply(source, port, opcode, block, data=b''):
        payload = struct.pack('!HH', opcode, block) + data
        length = 8 + len(payload)
        ip = (struct.pack('!BBHHHBBH', 0x45, 0, 20 + length, 0, 0, 64, 17, 0) + PEER_IP + GUEST_IP)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        udp = struct.pack('!HHHH', source, port, length, 0) + payload
        check = checksum(PEER_IP + GUEST_IP + struct.pack('!BBH', 0, 17, length) + udp) or 0xffff
        send(GUEST_MAC + PEER_MAC + IPV4 + ip + udp[:6] + struct.pack('!H', check) + udp[8:])

    def request(opcode):
        wanted = struct.pack('!H', opcode) + b'fixture.bin\x00octet\x00'
        return tftp_packet(69, lambda data: data == wanted)[0]

    def ack(destination, block):
        tftp_packet(destination, lambda data: data == struct.pack('!HH', 4, block))

    first = bytes(range(256)) * 2
    last = b'final data block'
    client = request(1)
    tftp_reply(41001, client, 3, 1, first)
    ack(41001, 1)
    tftp_reply(41001, client, 3, 1, first)
    ack(41001, 1)
    tftp_reply(41001, client, 3, 2, last)
    ack(41001, 2)
    expect('tftp-downloaded', 216, 433, 'Transfer complete.')

    keys('f5', 'ret')
    client = request(2)
    tftp_reply(41002, client, 4, 0)

    def upload_block(number, expected):
        def matches(data):
            if not data.startswith(struct.pack('!HH', 3, number)):
                return False
            if data[4:] != expected:
                raise ValueError(f'upload block {number} differs from the local file')
            return True
        tftp_packet(41002, matches)

    upload_block(1, first)
    upload_block(1, first)  # suppress the first reply to exercise retransmission
    tftp_reply(41002, client, 4, 1)
    upload_block(2, last)
    tftp_reply(41002, client, 4, 2)
    expect('tftp-uploaded', 216, 433, 'Transfer complete.')

    keys('f5', 'ret')
    client = request(1)
    tftp_reply(41003, client, 3, 1, b'Z' * 512)
    ack(41003, 1)
    keys('esc')
    expect('tftp-aborted', 216, 433, 'Transfer cancelled.')
    fat = runpy.run_path(str(REPO / 'tests/stage2-fs/fat32_model.py'))['Fat32']
    volume = fat((art / 'disk.img').read_bytes())
    if volume.read('/TRANSFER.BIN') != first + last:
        raise ValueError('a duplicate block or cancelled transfer changed the FAT32 file')
    runpy.run_path(str(REPO / 'tests/stage2-desktop/check-tftpc.py'))['check_netascii'](
        keys, expect, tftp_packet, tftp_reply, ack, art / 'disk.img', fat)
    keys('esc')
    print('PASS: TFTP download and upload, negotiated transfer port, retries, duplicate blocks and rollback')
    if not config:
        return

    click(32, 754)
    click(100, 544)
    click(300, 700)
    expect('netcfg', 216, 240, 'Network devices')
    keys('tab', 'delete', *'255', 'dot', '0', 'dot', *'255', 'dot', '0', 'f2')
    expect('netcfg-invalid', 216, 502, 'Invalid address, mask, gateway or DNS.')
    keys('f3')
    click(440, 410)
    keys('delete', *'192', 'dot', '0', 'dot', '2', 'dot', *'53', 'f2')
    expect('netcfg-saved', 216, 502, 'Static settings applied.')
    keys('esc')

    click(32, 754)
    click(100, 544)
    click(300, 648)
    click(500, 596)
    expect('netcfg-resolver', 314, 262, '192.0.2.53', 'e9edf2')
    remote_dns = bytes((192, 0, 2, 53))
    port, transaction, question = dns_query(('routed', 'test'), remote_dns, PEER_IP)
    send_dns(port, transaction + struct.pack('!HHHHH', 0x8180, 1, 1, 0, 0) + question
             + b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 60, 4) + bytes((203, 0, 113, 5)),
             resolver=remote_dns)
    expect('netcfg-routed-dns', 220, 381, '203.0.113.5', 'e9edf2')
    keys('esc')
    print('PASS: network settings reject a noncontiguous mask, and DNS uses the new resolver through the gateway')


def ecm_fixture_esp(art, bin_dir):
    # QEMU advertises RNDIS first. Exercise its second configuration with
    # the same image and a kernel that skips RNDIS discovery.
    fork = Path(os.environ.get('FASM2_DIR', REPO.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    with tempfile.TemporaryDirectory(prefix='k64-ecm-') as work:
        fixture = Path(work)
        shutil.copyfile(bin_dir / 'BOOTX64.EFI', fixture / 'BOOTX64.EFI')
        subprocess.run([host, "-iInclude 'fasm2.inc'", '-iK64_TEST_USB_ECM = 1',
                        REPO / 'kernel/kernel64.asm', fixture / 'KERNEL64.BIN'],
                       cwd=REPO, env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
        return launcher['make_esp'](str(art), str(fixture))


def check_ncm_fixture():
    fork = Path(os.environ.get('FASM2_DIR', REPO.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    with tempfile.TemporaryDirectory(prefix='k64-ncm-') as work:
        esp = Path(work)
        boot = esp / 'EFI' / 'BOOT'
        boot.mkdir(parents=True)
        subprocess.run([host, "-iInclude 'fasm2.inc'", Path(__file__).with_name('cdc-ncm-fixture.asm'),
                        boot / 'BOOTX64.EFI'], env={**os.environ, 'INCLUDE': str(fork / 'include')},
                       check=True)
        result = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                                 '-bios', REPO / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{esp}',
                                 '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                                 '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                                timeout=30)
        if result.returncode != 67:
            raise ValueError(f'CDC-NCM fixture exited with status {result.returncode}')
    print('PASS CDC-NCM NTB16 and chained RX, carrier changes after notification recovery, RNDIS keepalive and removal during EP0 reset')


def static_desktop(disk, source=None, *, listen=False):
    """Isolated packet peers have no DHCP service. Keep their fixed IP local."""
    from fixture_manifest import fixture_manifest, snapshot_manifest
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    if source is None:
        manifest = fixture_manifest(builder, REPO / 'user/desktop-manifest.json')
    else:
        manifest = builder['load_manifest'](snapshot_manifest(source, disk.parent / 'files', REPO))
    manifest['/SETTINGS/NETWORK.INI'] = Path(__file__).with_name('network-static.ini')
    if listen:
        manifest['/PROGRAMS/TCPSERVE.BIN'] = REPO / 'build/native-test/tcpserve.bin'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, bin_dir, dns=False, tftp=False, config=False, tcp=False, nic='virtio-net-pci',
          listen=False, sntp=False, dhcp=False, *, existing_disk=None, peer_check=None, require_msi=False):
    global GUEST_MAC
    GUEST_MAC = DEFAULT_GUEST_MAC
    art.mkdir(parents=True, exist_ok=True)
    disk = existing_disk if existing_disk is not None else art / 'disk.img'
    if existing_disk is None:
        static_desktop(disk, listen=listen)
    esp = ecm_fixture_esp(art, bin_dir) if nic == 'usb-ecm' else launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    with socket.socket() as host, (art / 'qemu.log').open('w') as log:
        host.bind(('127.0.0.1', 0))
        host.listen(1)
        host.settimeout(25)
        addr, port = host.getsockname()
        argv = launcher['qemu_argv'](args, str(art), esp, input_devices=nic not in USB_NICS)
        index = argv.index('-nic')
        del argv[index:index + 2]
        device = nic + (',disable-modern=on' if nic == 'virtio-net-pci' else '')
        argv.extend(['-netdev', f'socket,id=knet,connect={addr}:{port}'])
        if nic in USB_NICS:
            argv.extend(['-device', 'qemu-xhci,id=usbnet', '-device', 'qemu-xhci,id=usbnext',
                         '-device', 'usb-net,id=usbnic,netdev=knet,bus=usbnet.0,port=1,mac=52:54:00:12:34:56'])
            for hid in launcher['usb_input_devices']('usbnet', first_port=3):
                argv.extend(['-device', hid])
        else:
            argv.extend(['-device', device + ',netdev=knet,mac=52:54:00:12:34:56,romfile='])
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            peer, _ = host.accept()
            with peer:
                serial = art / 'serial.log'
                deadline = time.monotonic() + 30
                while time.monotonic() < deadline:
                    if serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text():
                        break
                    time.sleep(0.1)
                else:
                    raise ValueError('desktop did not boot')
                if peer_check is not None:
                    peer_check(peer, art)
                else:
                    check_link(peer, art, dns, tftp, config, tcp, nic, listen, sntp, dhcp,
                               msi_disk=disk if require_msi else None)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', nargs='?', type=Path)
    parser.add_argument('--bin-dir', type=Path)
    parser.add_argument('--ncm-fixture', action='store_true', help='exercise CDC-NCM control and NTB16 in a fixture')
    parser.add_argument('--require-msi', action='store_true', help='verify 82574L MSI or 82576 MSI-X delivery in the PCI report')
    parser.add_argument('--nic', choices=NIC_NAMES, default='virtio-net-pci')
    parser.add_argument('--dns', action='store_true', help='also test UDP and DNS lookup')
    parser.add_argument('--tftp', action='store_true', help='also test DNS and TFTP transfers')
    parser.add_argument('--config', action='store_true', help='also test DNS, TFTP and static network settings')
    parser.add_argument('--tcp', action='store_true', help='exercise HTTP over a controlled IPv4/TCP peer')
    parser.add_argument('--listen', action='store_true', help='exercise the native TCP listener')
    parser.add_argument('--sntp', action='store_true', help='exercise the SNTP client and RTC adjustment')
    parser.add_argument('--dhcp', action='store_true', help='exercise DHCP acquisition in Network devices')
    args = parser.parse_args()
    standalone = sum((args.listen, args.sntp, args.dhcp))
    if args.require_msi and (args.nic not in ('e1000e','igb') or standalone or args.tcp or args.ncm_fixture):
        parser.error('--require-msi needs --nic e1000e or igb and the desktop network checks')
    if standalone > 1 or (standalone and (args.tcp or args.dns or args.tftp or args.config)):
        parser.error('--listen, --sntp and --dhcp each use a separate VM')
    if not args.ncm_fixture and (args.art_dir is None or args.bin_dir is None):
        parser.error('art_dir and --bin-dir are required for network peer checks')
    try:
        if args.ncm_fixture:
            check_ncm_fixture()
        else:
            check(args.art_dir.resolve(), args.bin_dir.resolve(), args.dns, args.tftp, args.config, args.tcp,
                  args.nic, args.listen, args.sntp, args.dhcp, require_msi=args.require_msi)
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')

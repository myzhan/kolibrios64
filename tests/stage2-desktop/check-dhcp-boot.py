#!/usr/bin/env python3
"""Save original-format IPv4 settings in the desktop and verify cold boots."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
network = runpy.run_path(str(HERE / 'check-network.py'))
dhcp = runpy.run_path(str(HERE / 'dhcp-peer.py'))
root = network['REPO']
desktop = dhcp['desktop']
runtime = dhcp['runtime']
builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
Fat32 = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']
SETTINGS = '/SETTINGS/NETWORK.INI'
INITIAL = (b'; preserve this comment\r\n[ip?]\r\nip_type=disabled\r\n[ip1]\r\nip_type=static\r\n'
           b'ip=10.0.2.15\r\nsubnet=255.255.255.0\r\ngateway=10.0.2.2\r\n'
           b'dns_type=static\r\ndns=10.0.2.3\r\n[proxy]\r\nport=8080\r\n')


def open_settings(art):
    ui = desktop['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 544)
    ui.click(300, 700)
    ui.move(850, 575)
    return ui


def expect(ui, value, *, x=216, y=502, color='ade8f4', back='182532'):
    expected = runtime['glyph_line'](value, bytes.fromhex(color), bytes.fromhex(back))
    stride = len(value) * 8 * 3
    start = 3 * (1024 * y + x)
    ui.wait(value, lambda frame: all(frame[start + row * 3072:start + row * 3072 + stride] ==
                                    expected[row * stride:(row + 1) * stride] for row in range(16)))


def expect_address(ui, address):
    expect(ui, address, x=378, y=309, color='e9edf2', back='365672')


def no_discover(frames):
    assert not any(p[12:14] == b'\x08\x00' and len(p) >= 42 and p[23] == 17
                   and p[34:38] == b'\0\x44\0\x43' for p in frames(1.1))


def check_link_local(folder, send, frames):
    guest = network['GUEST_MAC']
    peer = network['PEER_MAC']
    broadcast = b'\xff' * 6
    zero = bytes(4)
    arp = b'\x08\x06'

    def address_events(seconds):
        for frame in frames(seconds):
            if (len(frame) >= 42 and frame[6:12] == guest and frame[12:14] == arp
                    and frame[20:22] == b'\0\1' and frame[38:40] == b'\xa9\xfe'):
                assert frame[:6] == broadcast and frame[22:28] == guest and frame[32:38] == bytes(6)
                target = frame[38:42]
                assert 1 <= target[2] <= 254
                yield frame[28:32], target

    def next_event():
        event = next(address_events(13), None)
        if event is None:
            raise ValueError('No link-local ARP probe or announcement')
        return event

    def peer_arp(sender, target):
        return broadcast + peer + arp + struct.pack('!HHBBH', 1, 0x800, 6, 4, 1) + peer + sender + bytes(6) + target

    def claim(first_probe):
        sender, addr = first_probe
        assert sender == zero
        assert next_event() == (zero, addr)
        assert next_event() == (zero, addr)
        assert next_event() == (addr, addr)
        assert next_event() == (addr, addr)
        return addr

    request, _ = dhcp['exchange'](send, frames, network['checksum'], guest, peer)
    request(1)
    sender, first = next_event()
    assert sender == zero
    # A second host probing the same address must force another choice.
    send(peer_arp(zero, first))
    addr = claim(next_event())
    assert addr != first

    # After assignment, the guest answers ARP and IPv4 ICMP on the link.
    peer_ip = bytes((169, 254, 1, 1))
    if addr == peer_ip:
        peer_ip = bytes((169, 254, 1, 2))
    send(peer_arp(peer_ip, addr))
    arp_reply = peer + guest + arp + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2) + guest + addr + peer + peer_ip
    assert any(frame.startswith(arp_reply) for frame in frames(2))
    message = struct.pack('!BBHHH', 8, 0, 0, 0x1234, 1) + b'link local'
    checksum = network['checksum']
    message = message[:2] + struct.pack('!H', checksum(message)) + message[4:]
    ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(message), 0, 0, 64, 1, 0, peer_ip, addr)
    ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
    send(guest + peer + b'\x08\x00' + ip + message)
    assert any(frame[:14] == peer + guest + b'\x08\x00' and frame[26:34] == addr + peer_ip
               and frame[34:36] == bytes(2) and checksum(frame[34:34 + len(message)]) == 0
               for frame in frames(2))

    # An address conflict after assignment must retire the current address.
    send(peer_arp(addr, addr))
    replacement = claim(next_event())
    assert replacement != addr
    send(peer_arp(peer_ip, addr))
    assert not any(frame.startswith(arp_reply) for frame in frames(.5))

    ui = open_settings(folder)
    expect_address(ui, '.'.join(map(str, replacement)))
    expect(ui, 'IPv4 link-local address assigned.')
    expect(ui, '255.255.0.0', x=378, y=341, color='e9edf2', back='263b4c')
    for y in (373, 405):
        expect(ui, '0.0.0.0', x=378, y=y, color='e9edf2', back='263b4c')
    ui.key('f2')
    expect(ui, 'Static settings applied.')
    send(peer_arp(replacement, replacement))
    assert not list(address_events(1.2))
    expect_address(ui, '.'.join(map(str, replacement)))
    print('PASS: Auto fallback, ARP probes and announcements, conflicts, IPv4 echo and manual takeover')


def boot_test(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    disk = art / 'startup.img'
    source = art / 'network.ini'
    source.write_bytes(INITIAL)
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    default_network = manifest[SETTINGS]
    manifest[SETTINGS] = str(source)
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def boot(name, test):
        network['check'](art / name, bin_dir, existing_disk=disk,
                         peer_check=lambda peer, folder: test(folder, *network['packet_link'](peer)))

    def read_ini(mode):
        contents = Fat32(disk.read_bytes()).read(SETTINGS)
        assert b'[ip1]\r\nip_type=' + mode + b'\r\n' in contents
        assert b'; preserve this comment\r\n' in contents and b'[proxy]\r\nport=8080' in contents
        return contents

    def select_dhcp(folder, send, frames):
        ui = open_settings(folder)
        expect_address(ui, '10.0.2.15')
        no_discover(frames)
        ui.key('f6')
        ui.key('f5')
        expect(ui, 'Startup network settings saved.')
        no_discover(frames)

    def obtain_lease(send, frames):
        request, reply = dhcp['exchange'](send, frames, network['checksum'],
                                          network['GUEST_MAC'], network['PEER_MAC'])
        xid = request(1)
        reply(2, xid)
        assert request(3) == xid
        reply(5, xid, unicast=True)

    def from_dhcp(folder, send, frames):
        obtain_lease(send, frames)
        ui = open_settings(folder)
        expect_address(ui, '10.23.7.16')
        expect(ui, '10.0.2.3', x=378, y=405, color='e9edf2', back='263b4c')
        for _ in range(3):
            ui.key('f6')
        # Save a custom static setting without changing the live DHCP lease.
        for key in ('delete', '1', '0', 'dot', '2', '3', 'dot', '7', 'dot', '4', '4', 'f5'):
            ui.key(key)
        expect(ui, 'Startup network settings saved.')

    def from_static(folder, send, frames):
        no_discover(frames)
        ui = open_settings(folder)
        expect_address(ui, '10.23.7.44')
        for _ in range(3):
            ui.key('f6')
        ui.key('f5')
        expect(ui, 'Startup network settings saved.')

    def from_disabled(folder, send, frames):
        no_discover(frames)
        ui = open_settings(folder)
        expect_address(ui, '0.0.0.0')
        ui.key('f4')
        obtain_lease(send, frames)
        expect_address(ui, '10.23.7.16')
        for _ in range(3):
            ui.key('f6')
        ui.key('f5')
        expect(ui, 'Startup network settings saved.')

    def from_auto_with_dhcp(folder, send, frames):
        obtain_lease(send, frames)
        ui = open_settings(folder)
        expect_address(ui, '10.23.7.16')
        expect(ui, '10.0.2.3', x=378, y=405, color='e9edf2', back='263b4c')
        assert not any(frame[12:14] == b'\x08\x06' and frame[38:40] == b'\xa9\xfe'
                       for frame in frames(1.1))

    def late_server(folder, send, frames):
        request, reply = dhcp['exchange'](send, frames, network['checksum'],
                                          network['GUEST_MAC'], network['PEER_MAC'])
        # Ignore the entire first transaction. The guest must neither
        # claim 10.0.2.15 nor need a click to start a new transaction.
        first = request(1)
        send(network['arp_request']())
        assert not any(f[12:14] == network['ARP'] and f[20:22] == b'\0\2'
                       and f[28:32] == network['GUEST_IP'] for f in frames(.4))
        assert request(1) == first and request(1) == first
        second = request(1)
        assert second != first
        reply(2, second)
        assert request(3) == second
        reply(6, second)
        # Reconnect during the rejection backoff. No service is running.
        runtime['monitor'](folder, 'set_link knet off')
        no_discover(frames)
        runtime['monitor'](folder, 'set_link knet on')
        third = request(1)
        assert third not in (first, second)
        reply(2, third)
        assert request(3) == third
        reply(5, third, unicast=True)
        ui = open_settings(folder)
        expect_address(ui, '10.23.7.16')
        expect(ui, '10.23.7.53', x=378, y=405, color='e9edf2', back='263b4c')
        ui.key('f2')
        expect(ui, 'Static settings applied.')
        runtime['monitor'](folder, 'set_link knet off')
        no_discover(frames)
        runtime['monitor'](folder, 'set_link knet on')
        no_discover(frames)
        print('PASS default desktop DHCP-only boot, delayed server, NAK, carrier recovery, DNS and static takeover')

    boot('write-dhcp', select_dhcp)
    read_ini(b'dhcp')
    boot('cold-dhcp', from_dhcp)
    assert b'ip=10.23.7.44\r\n' in read_ini(b'static')
    boot('cold-static', from_static)
    read_ini(b'disabled')
    boot('cold-disabled', from_disabled)
    read_ini(b'auto')
    boot('auto-dhcp', from_auto_with_dhcp)
    boot('auto-ll', check_link_local)
    manifest[SETTINGS] = default_network
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    network['check'](art / 'nec8-dhcp', bin_dir, nic='e1000e', existing_disk=disk,
                     peer_check=lambda peer, folder: late_server(folder, *network['packet_link'](peer)))
    print('PASS: cold DHCP, saved static IPv4, disabled IPv4, DNS override and INI preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dhcp-') as work:
        boot_test(Path(work), args.bin_dir.resolve())

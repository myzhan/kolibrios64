"""Exercise native DHCP acquisition over QEMU's isolated Ethernet socket."""
from pathlib import Path
import runpy
import struct

HERE = Path(__file__).resolve().parent
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
BROADCAST = b'\xff' * 4
UNCONFIGURED = b'\0' * 4
OFFERED = bytes((10, 23, 7, 16))
SERVER = bytes((10, 23, 7, 1))
MASK = bytes((255, 255, 255, 0))
DNS = bytes((10, 23, 7, 53))
COOKIE = bytes.fromhex('63825363')


def options(packet):
    assert packet[236:240] == COOKIE
    result = {}
    offset = 240
    while packet[offset] != 255:
        kind = packet[offset]
        offset += 1
        if kind:
            size = packet[offset]
            offset += 1
            assert kind not in result
            result[kind] = packet[offset:offset + size]
            offset += size
    return result


def exchange(send, frames, checksum, guest_mac, peer_mac):
    def request(kind):
        for frame in frames(8):
            if frame[12:14] != b'\x08\x00' or frame[23] != 17:
                continue
            src, dst, length, check = struct.unpack_from('!4H', frame, 34)
            if (src, dst) != (68, 67):
                continue
            assert frame[:12] == b'\xff' * 6 + guest_mac
            assert frame[26:34] == UNCONFIGURED + BROADCAST
            assert checksum(frame[14:34]) == 0
            datagram = frame[34:34 + length]
            assert check and checksum(UNCONFIGURED + BROADCAST + struct.pack('!BBH', 0, 17, length) + datagram) == 0
            packet = datagram[8:]
            assert packet[:4] == b'\x01\x01\x06\0' and packet[28:34] == guest_mac
            assert packet[10:12] == b'\x80\0'
            parsed = options(packet)
            if parsed[53] == bytes([kind]):
                assert parsed[55] == bytes((1, 3, 6, 51))
                if kind == 3:
                    assert parsed[50] == OFFERED and parsed[54] == SERVER
                return packet[4:8]
        raise ValueError(f'DHCP client sent no message type {kind}')

    def reply(kind, xid, *, unicast=False, bad_mac=False, malformed=False,
              server=SERVER, lease=3600, timers=None, include_config=True, address=OFFERED):
        body = bytearray(240)
        body[:4] = b'\x02\x01\x06\0'
        body[4:8] = xid
        if kind != 6:
            body[16:20] = address
        body[28:34] = peer_mac if bad_mac else guest_mac
        body[236:240] = COOKIE
        body.extend(bytes((53, 1, kind, 54, 4)) + server)
        if malformed:
            body.extend(b'\x01\x04\xff')
        else:
            if kind != 6:
                if include_config:
                    body.extend(bytes((1, 4)) + MASK + bytes((3, 4)) + server + bytes((6, 4)) + DNS)
                body.extend(bytes((51, 4)) + struct.pack('!I', lease))
                if timers:
                    body.extend(struct.pack('!BBIBBI', 58, 4, timers[0], 59, 4, timers[1]))
            body.append(255)
        dest = OFFERED if unicast else BROADCAST
        datagram = struct.pack('!4H', 67, 68, len(body) + 8, 0) + body
        check = checksum(server + dest + struct.pack('!BBH', 0, 17, len(datagram)) + datagram)
        datagram = datagram[:6] + struct.pack('!H', check or 0xffff) + datagram[8:]
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, len(datagram) + 20, 0, 0, 64, 17, 0, server, dest)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send((guest_mac if unicast else b'\xff' * 6) + peer_mac + b'\x08\x00' + ip + datagram)

    return request, reply


def check_lease_maintenance(art, send, frames, checksum, guest_mac, peer_mac):
    ui = desktop['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 544)
    ui.click(300, 700)
    ui.key('f4')

    def wait_packet(predicate, description):
        for frame in frames(10):
            if predicate(frame):
                return frame
        raise ValueError(f'no DHCP {description}')

    def arp(operation, sender_mac, sender_ip, target_mac, target_ip):
        return (target_mac + sender_mac + b'\x08\x06'
                + struct.pack('!HHBBH', 1, 0x800, 6, 4, operation)
                + sender_mac + sender_ip + (target_mac if operation == 2 else bytes(6)) + target_ip)

    def renew_to(server):
        expected = arp(1, guest_mac, OFFERED, b'\xff' * 6, server)
        wait_packet(lambda frame: frame.startswith(expected), f'ARP for {list(server)}')
        send(arp(2, peer_mac, server, guest_mac, OFFERED))
        return lease_request(server)

    def lease_request(dest):
        def matches(frame):
            return (len(frame) >= 283 and frame[12:14] == b'\x08\x00' and frame[23] == 17
                    and frame[34:38] == b'\0\x44\0\x43' and frame[26:34] == OFFERED + dest)

        frame = wait_packet(matches, f'request to {list(dest)}')
        assert frame[:6] == (b'\xff' * 6 if dest == BROADCAST else peer_mac)
        assert frame[6:12] == guest_mac and checksum(frame[14:34]) == 0
        length = struct.unpack_from('!H', frame, 38)[0]
        assert checksum(OFFERED + dest + struct.pack('!BBH', 0, 17, length) + frame[34:34 + length]) == 0
        bootp = frame[42:34 + length]
        assert bootp[10:16] == b'\0\0' + OFFERED and bootp[28:34] == guest_mac
        parsed = options(bootp)
        assert parsed[53] == b'\x03' and 50 not in parsed and 54 not in parsed
        return bootp[4:8]

    def claim(lease, timers):
        xid = request(1)
        reply(2, xid)
        assert request(3) == xid
        reply(5, xid, unicast=True, lease=lease, timers=timers)
        return xid

    request, reply = exchange(send, frames, checksum, guest_mac, peer_mac)
    original = claim(12, (1, 6))
    renewal = renew_to(SERVER)
    assert renewal != original
    reply(5, renewal, unicast=True, lease=9, timers=(1, 5),
          include_config=False, address=UNCONFIGURED)
    renewal = renew_to(SERVER)
    assert lease_request(BROADCAST) == renewal
    replacement = bytes((10, 23, 7, 2))
    reply(5, renewal, unicast=True, server=replacement, lease=7, timers=(1, 4), include_config=False)
    latest = renew_to(replacement)
    assert latest != renewal and lease_request(BROADCAST) == latest
    next_discover = request(1)
    assert next_discover != latest              # no ACK before expiry, start again
    send(arp(1, peer_mac, SERVER, b'\xff' * 6, OFFERED))
    retired = arp(2, guest_mac, OFFERED, peer_mac, SERVER)
    assert not any(frame.startswith(retired) for frame in frames(.6))
    reply(2, next_discover)
    assert request(3) == next_discover
    reply(5, next_discover, unicast=True, lease=12, timers=(1, 6))
    rejected = renew_to(SERVER)
    reply(6, rejected)
    assert request(1) != rejected
    print('PASS DHCP T1 unicast, T2 broadcast, new server, expiration, address withdrawal and renewal NAK')


def check(art, send, frames, checksum, guest_mac, peer_mac):
    ui = desktop['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 544)
    ui.click(300, 700)
    ui.move(850, 575)

    def expect(x, y, value, fill='182532', color='ade8f4'):
        expected = runtime['glyph_line'](value, bytes.fromhex(color), bytes.fromhex(fill))
        width = len(value) * 8 * 3
        start = 3 * (1024 * y + x)

        def drawn(frame):
            return all(frame[start + row * 3072:start + row * 3072 + width] ==
                       expected[row * width:(row + 1) * width] for row in range(16))
        ui.wait(value, drawn, timeout=12)

    request, reply = exchange(send, frames, checksum, guest_mac, peer_mac)
    expect(507, 452, 'DHCP (F4)', '365672', 'e9edf2')
    ui.key('f4')
    xid = request(1)
    reply(2, xid)
    assert request(3) == xid
    reply(6, xid)
    expect(216, 502, 'DHCP rejected. Keeping current settings.')
    expect(378, 309, '10.0.2.15', '365672', 'e9edf2')

    ui.key('f4')
    retry = request(1)
    assert retry != xid
    reply(2, xid)                      # stale transaction
    reply(2, retry, bad_mac=True)
    reply(2, retry, malformed=True)
    for packet in frames(.3):
        if len(packet) >= 282 and packet[12:14] == b'\x08\x00' and packet[23] == 17:
            assert not (packet[34:38] == b'\x00\x44\x00\x43' and options(packet[42:])[53] == b'\x03')
    reply(2, retry)
    assert request(3) == retry
    reply(5, retry, unicast=True)
    expect(216, 502, 'DHCP settings applied.')
    expect(378, 309, '10.23.7.16', '365672', 'e9edf2')
    expect(378, 341, '255.255.255.0', '263b4c', 'e9edf2')
    expect(378, 373, '10.23.7.1', '263b4c', 'e9edf2')
    expect(378, 405, '10.23.7.53', '263b4c', 'e9edf2')

    # The leased address is already in the packet path, including ICMP.
    for sequence, dest in enumerate((bytes((10, 0, 2, 15)), OFFERED), 1):
        echo = struct.pack('!BBHHH', 8, 0, 0, 0xd4c0, sequence) + b'DHCP'
        echo = echo[:2] + struct.pack('!H', checksum(echo)) + echo[4:]
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, len(echo) + 20, 0, 0, 64, 1, 0, SERVER, dest)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send(guest_mac + peer_mac + b'\x08\x00' + ip + echo)
    answers = [p for p in frames(.6) if len(p) >= 46 and p[12:14] == b'\x08\x00'
               and p[23] == 1 and p[34] == 0 and p[38:40] == b'\xd4\xc0']
    assert len(answers) == 1
    assert answers[0][26:34] == OFFERED + SERVER
    assert answers[0][40:46] == b'\x00\x02DHCP' and checksum(answers[0][34:46]) == 0

    ui.key('f4')
    unfinished = request(1)
    assert request(1) == unfinished
    assert request(1) == unfinished
    expect(216, 502, 'DHCP timed out. Keeping current settings.')
    expect(378, 309, '10.23.7.16', '365672', 'e9edf2')
    print('PASS DHCP discover/offer/request/ACK, bad replies, NAK, retry timeout and traffic at the leased address')

"""Check the native SNTP application against a deterministic IPv4 peer."""
from datetime import datetime, timezone
from pathlib import Path
import runpy
import struct
import time

HERE = Path(__file__).resolve().parent
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
NTP_UNIX_OFFSET = 2208988800


def check(art, send, frames, checksum, guest_mac, peer_mac, guest_ip, peer_ip, dns_ip):
    ui = desktop['Desktop'](art)

    def launch(args):
        ui.click(32, 754)
        ui.click(100, 699)
        aliases = {' ': 'spc', '.': 'dot', '-': 'minus', ':': 'shift-semicolon'}
        for char in 'sntp ' + args:
            ui.key(aliases.get(char, char))
        ui.key('ret')

    def expect(row, value):
        expected = runtime['glyph_line'](value, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
        width = len(value) * 8 * 3
        start = 3 * (1024 * (229 + row) + 257)

        def rendered(frame):
            return all(frame[start + y * 3072:start + y * 3072 + width] ==
                       expected[y * width:(y + 1) * width] for y in range(16))

        ui.wait(value, rendered, timeout=12)

    def requests(server, port):
        for frame in frames(8):
            if frame[12:14] == b'\x08\x06' and frame[38:42] in (peer_ip, dns_ip):
                target = frame[38:42]
                send(guest_mac + peer_mac + b'\x08\x06' + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                     + peer_mac + target + guest_mac + guest_ip)
                continue
            if frame[12:14] != b'\x08\x00' or frame[23] != 17:
                continue
            if frame[26:34] != guest_ip + server:
                continue
            src, dst, length, check = struct.unpack_from('!HHHH', frame, 34)
            if dst == port:
                data = frame[34:34 + length]
                assert check and not checksum(guest_ip + server + struct.pack('!BBH', 0, 17, length) + data)
                yield src, data[8:]

    def emit(server, port, dest, body):
        udp = struct.pack('!HHHH', port, dest, 8 + len(body), 0) + body
        check = checksum(server + guest_ip + struct.pack('!BBH', 0, 17, len(udp)) + udp)
        udp = udp[:6] + struct.pack('!H', check or 0xffff) + udp[8:]
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(udp), 0x5410, 0, 64, 17, 0,
                         server, guest_ip)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send(guest_mac + peer_mac + b'\x08\x00' + ip + udp)

    def ntp_reply(date, stratum=2, bad_echo=False, wrong_port=False, fraction=0x12345678):
        client, query = next(requests(peer_ip, 123))
        assert len(query) == 48 and query[0] == 0x23 and any(query[40:])
        response = bytearray(48)
        response[0:2] = bytes((0x24, stratum))
        response[24:32] = query[40:48]
        secs = (int(date.timestamp()) + NTP_UNIX_OFFSET) & 0xffffffff
        struct.pack_into('!II', response, 40, secs, fraction)
        struct.pack_into('!II', response, 32, secs, fraction)
        if bad_echo:
            response[31] ^= 1
            emit(peer_ip, 123, client, response)
            response[31] ^= 1
            time.sleep(.15)
        if wrong_port:
            # A kiss-of-death from either impostor must not terminate this request.
            rejected = bytearray(response)
            rejected[1] = 0
            emit(peer_ip, 124, client, rejected)
            emit(dns_ip, 123, client, rejected)
            time.sleep(.15)
        emit(peer_ip, 123, client, response)

    launch('time.test -tz 5:30 -s')
    client, query = next(requests(dns_ip, 53))
    assert query[12:] == b'\x04time\x04test\0\0\x01\0\x01'
    emit(dns_ip, 53, client, query[:2] + struct.pack('!5H', 0x8180, 1, 1, 0, 0)
         + query[12:] + b'\xc0\x0c' + struct.pack('!HHIH', 1, 1, 60, 4) + peer_ip)
    ntp_reply(datetime(2036, 2, 28, 20, 45, 10, tzinfo=timezone.utc), bad_echo=True, wrong_port=True)
    expect(48, '2036-02-29 02:15:10.071 GMT+05:30')
    expect(78, '2036-02-29 02:15:')
    ui.key('esc')

    launch('10.0.2.2')
    ntp_reply(datetime(2036, 4, 1, 12, 40, 10, tzinfo=timezone.utc))
    expect(48, '2036-04-01 12:40:10.071 GMT')
    ui.key('esc')

    launch('10.0.2.2 -ss')
    ntp_reply(datetime(2036, 4, 1, 19, 42, 15, tzinfo=timezone.utc))
    expect(48, '2036-04-01 19:42:15')
    expect(78, '2036-02-29 02:42:')
    ui.key('esc')

    launch('10.0.2.2 -st')
    ntp_reply(datetime(2036, 4, 1, 22, 7, 10, tzinfo=timezone.utc))
    expect(78, '2036-02-29 22:07:')
    ui.key('esc')

    # Server display retains the fractional sample. Whole-second RTC
    # rounding must carry through midnight with a negative minute bias.
    launch('10.0.2.2 -tz -0:30 -s')
    ntp_reply(datetime(2036, 3, 1, 0, 29, 59, tzinfo=timezone.utc), fraction=0xf0000000)
    expect(48, '2036-02-29 23:59:59.937 GMT-00:30')
    expect(78, '2036-03-01 00:00:')
    ui.key('esc')

    launch('10.0.2.2')
    ntp_reply(datetime(2036, 4, 1, 22, 7, 10, tzinfo=timezone.utc), stratum=0)
    expect(18, 'No usable reply from the SNTP server.')
    print('PASS SNTP DNS, mismatched stamp and source rejection, NTP era rollover, timezone and all RTC sync modes')

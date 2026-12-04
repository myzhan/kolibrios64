"""Ethernet peer for the native inbound TCP probe."""
from pathlib import Path
import runpy
import struct

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
PORT = 9090
CLIENT = 32100
MASK = (1 << 32) - 1


def check(art, send, frames, checksum, guest_mac, peer_mac, guest_ip, peer_ip):
    ui = desktop['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 699)
    for key in 'tcpserve':
        ui.key(key)
    ui.key('ret')

    def expect_text(label):
        expected = runtime['glyph_line'](label, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        row_len = len(label) * 8 * 3

        def present(image):
            start = 3 * (368 * 1024 + 332)
            return all(image[start + row * 3072:start + row * 3072 + row_len]
                       == expected[row * row_len:(row + 1) * row_len] for row in range(16))
        ui.wait('listen-' + label.split()[0], present)

    def segment(seq, ack, flags, data=b'', source=CLIENT, corrupt=False):
        tcp = struct.pack('!HHIIBBHHH', source, PORT, seq & MASK, ack & MASK,
                          0x50, flags, 4096, 0, 0) + data
        check = checksum(peer_ip + guest_ip + struct.pack('!BBH', 0, 6, len(tcp)) + tcp)
        tcp = tcp[:16] + struct.pack('!H', check ^ corrupt) + tcp[18:]
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(tcp), 1, 0x4000,
                         64, 6, 0, peer_ip, guest_ip)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send(guest_mac + peer_mac + b'\x08\x00' + ip + tcp)

    def tcp_frames(seconds):
        for packet in frames(seconds):
            if packet[12:14] != b'\x08\x00' or packet[23] != 6:
                continue
            ip, tcp = packet[14:34], packet[34:14 + int.from_bytes(packet[16:18], 'big')]
            assert not checksum(ip)
            assert packet[:12] == peer_mac + guest_mac and ip[12:20] == guest_ip + peer_ip
            assert not checksum(guest_ip + peer_ip + struct.pack('!BBH', 0, 6, len(tcp)) + tcp)
            src, dst, seq, ack, offset, flags, _, _, _ = struct.unpack('!HHIIBBHHH', tcp[:20])
            assert src == PORT
            yield dst, seq, ack, flags, tcp[(offset >> 4) * 4:]

    def expect(match):
        for tcp in tcp_frames(8):
            if match(tcp):
                return tcp
        raise AssertionError('timed out waiting for inbound TCP response')

    expect_text('Listening on 9090')
    seq = 0xfffffffd
    segment(seq, 0, 2, corrupt=True)
    assert not list(tcp_frames(.35)), 'invalid SYN checksum was accepted'
    segment(seq, 0, 2)
    syn = expect(lambda t: t[0] == CLIENT and t[3] == 0x12)
    assert syn[2] == seq + 1
    segment(seq, 0, 2, source=CLIENT + 1)
    assert all(t[0] == CLIENT for t in tcp_frames(.35)), 'listener exceeded backlog'
    segment(seq, 0, 2)
    assert expect(lambda t: t[0] == CLIENT and t[3] == 0x12) == syn
    server_seq = (syn[1] + 1) & MASK
    seq += 1
    segment(seq, server_seq + 1, 0x10)
    segment(seq, server_seq, 0x18, b'hello')  # ACK and data in one packet
    expect_text('Accepted and closed listener')
    response = expect(lambda t: t[0] == CLIENT and bool(t[4]))
    assert response[1] == server_seq and response[2] == (seq + 5) & MASK
    assert response[4] == b'world'
    seq += 5
    server_seq += 5
    segment(seq, server_seq, 0x11)
    fin = expect(lambda t: t[0] == CLIENT and t[3] == 0x11)
    assert fin[1] == server_seq & MASK and fin[2] == (seq + 1) & MASK
    segment(seq + 1, server_seq + 1, 0x10)
    expect_text('TCP server passed')
    segment(200, 0, 2, source=CLIENT + 1)
    assert all(t[0] != CLIENT + 1 for t in tcp_frames(.35)), 'closed listener accepted SYN'
    print('PASS TCP listener, backlog, SYN retransmission, accept data, listener close and FIN')

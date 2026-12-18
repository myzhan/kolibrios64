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

    port = PORT
    last_ts = 0

    def segment(seq, ack, flags, data=b'', source=CLIENT, corrupt=False, options=b'', window=4096):
        if port == 9091 and source == CLIENT:
            options += struct.pack('!4BII', 1, 1, 8, 10, 123 if flags & 2 else 124,
                                   0 if flags & 2 else last_ts)
        tcp = struct.pack('!HHIIBBHHH', source, port, seq & MASK, ack & MASK,
                          (5 + len(options)//4) << 4, flags, window, 0, 0) + options + data
        check = checksum(peer_ip + guest_ip + struct.pack('!BBH', 0, 6, len(tcp)) + tcp)
        tcp = tcp[:16] + struct.pack('!H', check ^ corrupt) + tcp[18:]
        ip = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 20 + len(tcp), 1, 0x4000,
                         64, 6, 0, peer_ip, guest_ip)
        ip = ip[:10] + struct.pack('!H', checksum(ip)) + ip[12:]
        send(guest_mac + peer_mac + b'\x08\x00' + ip + tcp)

    def tcp_frames(seconds):
        nonlocal last_ts
        for packet in frames(seconds):
            if packet[12:14] != b'\x08\x00' or packet[23] != 6:
                continue
            ip, tcp = packet[14:34], packet[34:14 + int.from_bytes(packet[16:18], 'big')]
            assert not checksum(ip)
            assert packet[:12] == peer_mac + guest_mac and ip[12:20] == guest_ip + peer_ip
            assert not checksum(guest_ip + peer_ip + struct.pack('!BBH', 0, 6, len(tcp)) + tcp)
            src, dst, seq, ack, offset, flags, window, _, _ = struct.unpack('!HHIIBBHHH', tcp[:20])
            if flags & 2:
                assert ip[8] == (42 if port == 9090 else 128), 'SYN-ACK TTL'
            if src == 9090 and dst == CLIENT and not flags & 4:
                assert ip[8] == 42, 'accepted stream lost listener TTL'
            timestamps = port == 9091 and dst == CLIENT
            if timestamps:
                start = 28 if flags & 2 else 20
                assert tcp[start:start+4] == bytes([1, 1, 8, 10])
                last_ts, echo = struct.unpack_from('!II', tcp, start+4)
                assert echo == (123 if flags & 2 else 124)
            if flags & 2:
                assert window == 8192
                if port == 9091:
                    assert offset == (0xa0 if timestamps else 0x70) and tcp[24:28] == bytes([1, 3, 3, 2])
                else:
                    assert offset == 0x60
                assert tcp[20:24] == struct.pack('!BBH', 2, 4, 1460)
            else:
                assert offset == (0x80 if timestamps else 0x50)
                if port == 9090:
                    assert window <= 8192
            assert src == port
            yield dst, seq, ack, flags, tcp[(offset >> 4) * 4:], window

    def expect(match):
        for tcp in tcp_frames(8):
            if match(tcp):
                return tcp
        raise AssertionError('timed out waiting for inbound TCP response')

    expect_text('Listening on 9090')
    seq = 0xfffffffd
    segment(seq, 0, 2, corrupt=True)
    assert not list(tcp_frames(.35)), 'invalid SYN checksum was accepted'
    segment(seq, 0, 2, options=bytes([3, 2, 1, 0]))
    assert not list(tcp_frames(.35)), 'malformed window option accepted'
    segment(seq, 0, 2, options=bytes([1, 1, 8, 10]))
    assert not list(tcp_frames(.35)), 'truncated timestamp accepted'
    segment(seq, 0, 2, options=struct.pack('!BBIIBBII', 8, 10, 1, 0, 8, 10, 2, 0))
    assert not list(tcp_frames(.35)), 'duplicate timestamps accepted'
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
    # Only TIME_WAIT retains the old tuple. New peers get a reset,
    # with ACK derived from SYN + payload or SEQ taken from an ACK.
    segment(MASK-1, 0, 2, b'xyz', source=CLIENT + 1)
    reset = expect(lambda t: t[0] == CLIENT + 1)
    assert reset[1:] == (0, 2, 0x14, b'', 0), reset
    segment(300, 0x89abcdef, 0x10, source=CLIENT + 1)
    reset = expect(lambda t: t[0] == CLIENT + 1)
    assert reset[1:] == (0x89abcdef, 0, 4, b'', 0), reset
    segment(400, 501, 0x14, source=CLIENT + 1)
    segment(402, 0, 2, source=CLIENT + 1, corrupt=True)
    assert all(t[0] != CLIENT + 1 for t in tcp_frames(.35)), 'reset loop or invalid checksum'
    port = 9091
    pending = {}
    initial = 0x7ffff000  # future RX spans the signed sequence boundary
    for i in range(20):
        source = CLIENT + i
        segment(initial+i, 0, 2, source=source, options=struct.pack('!BBH', 2, 4, 9000) + bytes([1, 3, 3, 255]))
        syn = expect(lambda t: t[0] == source and t[3] == 0x12)
        assert syn[2] == initial+1+i
        pending[source] = (syn[1]+1) & MASK
    segment(2020, 0, 2, source=CLIENT+20)
    assert all(t[0] != CLIENT+20 for t in tcp_frames(.35)), 'backlog exceeded 20'
    seq, server_seq = initial+1, pending[CLIENT]
    segment(seq, server_seq, 0x10, window=1)  # excessive shift capped at 14
    capacity = 128 * 1024
    outgoing = (bytes(range(251)) * 523)[:capacity] + b'\xa5'
    start_seq = server_seq

    def flight(offset, end):
        # No ACKs inside this batch. Check every segment, including pages
        # split across two DMA frames and the wrapped write at the end.
        while offset < end:
            part = expect(lambda t: t[0] == CLIENT and bool(t[4]) and
                          ((t[1]-start_seq) & MASK) >= offset)
            assert part[1] == (start_seq + offset) & MASK
            if offset == 0:
                assert len(part[4]) == 1448 and part[5] == 32768
            assert 0 < len(part[4]) <= min(1448, end-offset)
            assert part[4] == outgoing[offset:offset+len(part[4])]
            offset += len(part[4])
        return part

    flight(0, 16384)
    assert not any(t[4] and ((t[1]-start_seq)&MASK) >= 16384 for t in tcp_frames(.2))
    # Keep the server blocked on its second send while we fill the entire
    # scaled window. The last packet straddles its right edge.
    body = bytes(range(256)) * 563
    # Allocate the highest RX page first and cross bitmap boundaries.
    # An out-of-window FIN must not close the stream. No queued data
    # can contribute to STREAM_PEEK or advance the cumulative ACK yet.
    segment(seq+capacity, server_seq, 0x11, window=1)
    expect(lambda t: t[0] == CLIENT and t[2] == seq and not t[4])
    future = {32400, 64800, 97200, 130800}
    for offset in sorted(future, reverse=True):
        segment(seq+offset, server_seq, 0x18, body[offset:offset+1200], window=1)
        ack = expect(lambda t: t[0] == CLIENT and t[2] == seq and not t[4])
        assert ack[5] == capacity >> 2
    for offset in range(0, capacity, 1200):
        if offset in future:
            continue
        # Older sequences cannot reopen the sender's 16 KiB window.
        segment(seq, server_seq, 0x18, body[offset:offset+1200], window=2 if not offset else 1)
        accepted = min(2400 if offset+1200 in future else 1200, capacity-offset)
        seq += accepted
        ack = expect(lambda t: t[0] == CLIENT and t[2] == seq)
        assert ack[5] == (capacity-offset-accepted) >> 2
        if not offset:
            assert not any(t[4] and ((t[1]-start_seq)&MASK) >= 16384
                           for t in tcp_frames(.2)), 'stale SND.WL1 widened the window'
    # Slide by one scaled window per cumulative ACK. A slow guest can
    # have timed out while the receive ring filled, so ACK smaller bursts
    # as well once we have proved the initial multi-segment flight.
    offset = 16384
    while offset < len(outgoing):
        server_seq = (start_seq + offset) & MASK
        segment(seq, server_seq, 0x10, window=1)
        gate = expect(lambda t: t[0] == CLIENT and bool(t[4]) and
                      ((t[1]-start_seq) & MASK) >= offset)
        assert gate[1] == server_seq
        assert 0 < len(gate[4]) <= 1448
        assert gate[4] == outgoing[offset:offset+len(gate[4])]
        offset += len(gate[4])
    server_seq = (start_seq + offset) & MASK
    segment(seq, server_seq, 0x10)
    if gate[5] < 300:
        expect(lambda t: t[0] == CLIENT and t[2] == seq and t[5] >= 300)
    for offset in range(capacity, 144000, 1200):
        data = body[offset:min(offset+1200, 144000)]
        segment(seq, server_seq, 0x18, data)
        seq += len(data)
        expect(lambda t: t[0] == CLIENT and t[2] == seq and t[3] == 0x10)
    segment(seq, server_seq, 0x11)
    fin = expect(lambda t: t[0] == CLIENT and t[3] == 0x11)
    assert fin[2] == seq+1
    segment(seq+1, server_seq+1, 0x10)
    expect_text('TCP ring passed')
    print('PASS listener backlog 1/20, closed-port resets, SYN retry, timestamps and fallback, accept, pending cleanup, 128 KiB send ring, cumulative ACKs, sparse TCP reassembly, stale window rejection, 144000-byte receive ring and FIN')

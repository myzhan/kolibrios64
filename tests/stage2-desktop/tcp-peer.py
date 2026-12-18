"""Controlled Ethernet peer for the native HTTP client and active-open TCP."""
from pathlib import Path
import runpy
import struct

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
MASK = 0xffffffff
BODY = bytes(range(255)) * 25 + b'end'


def check(art, send, frames, checksum, guest_mac, peer_mac, guest_ip, peer_ip, dns_ip, ip_fragment):
    d = h['Desktop'](art)
    d.click(32,754)
    d.click(100,544)
    d.click(300,648)
    d.click(500,648)
    for c in 'http://fixture.test/wire.bin':
        d.key({':':'shift-semicolon','/':'slash','.':'dot'}.get(c,c))
    d.key('ret')
    d.key('ret')
    client = None
    clock = 0xfffffff0
    last_ts = 0

    def deliver(proto, data, src=peer_ip):
        header = struct.pack('!BBHHHBBH4s4s',0x45,0,20+len(data),1,0x4000,64,proto,0,src,guest_ip)
        header = header[:10] + struct.pack('!H',checksum(header)) + header[12:]
        packet = guest_mac + peer_mac + b'\x08\x00' + header + data
        if len(data) <= 1480:
            send(packet)
            return
        # The last segment spans a receive page and carries FIN. Deliver
        # its IP tail first so neither FIN nor payload is visible early.
        for start in reversed(range(0, len(data), 1480)):
            stop = start + 1480 if start + 1480 < len(data) else None
            send(ip_fragment(packet, 701, start, stop))

    def next_tcp(predicate):
        nonlocal client, last_ts
        for packet in frames(8):
            if packet[12:14] == b'\x08\x06':
                target = packet[38:42]
                if target in (dns_ip,peer_ip):
                    send(guest_mac + peer_mac + b'\x08\x06' + struct.pack('!HHBBH',1,0x800,6,4,2)
                         +peer_mac+target+guest_mac+guest_ip)
                continue
            if packet[12:14] != b'\x08\x00':
                continue
            ip = packet[14:34]
            payload = packet[34:14+int.from_bytes(ip[2:4],'big')]
            if ip[9] == 17 and ip[16:20] == dns_ip:
                port = int.from_bytes(payload[:2],'big')
                question = payload[20:]
                assert question == b'\x07fixture\x04test\0\0\x01\0\x01'
                reply = payload[8:10]+struct.pack('!5H',0x8180,1,1,0,0)+question
                reply += b'\xc0\x0c'+struct.pack('!HHIH',1,1,4,4)+peer_ip
                datagram = struct.pack('!4H',53,port,8+len(reply),0)+reply
                deliver(17,datagram,dns_ip)
                continue
            if ip[9] != 6:
                continue
            assert packet[:12] == peer_mac+guest_mac and ip[12:20] == guest_ip+peer_ip
            assert not checksum(ip)
            assert not checksum(guest_ip+peer_ip+struct.pack('!BBH',0,6,len(payload))+payload)
            source, dest, seq, ack, offset, flags, window, _, _ = struct.unpack('!HHIIBBHHH',payload[:20])
            if flags & 2:
                assert window == 8192 and offset == 0xa0
                assert payload[24:28] == bytes([1, 3, 3, 2])
                assert payload[20:24] == struct.pack('!BBH', 2, 4, 1460)
            else:
                assert offset == 0x80
            start = 28 if flags & 2 else 20
            assert payload[start:start+4] == bytes([1, 1, 8, 10])
            last_ts, echo = struct.unpack_from('!II', payload, start+4)
            if flags & 2:
                assert echo == 0
            data = payload[(offset>>4)*4:]
            assert dest == 80
            if client is None:
                client = source
            assert source == client
            if predicate(seq,ack,flags,data):
                return seq,ack,flags,data,window,echo
        raise AssertionError('timed out waiting for TCP segment')

    def segment(seq, ack, flags, data=b'', options=b'', corrupt=False, window=1024, timestamp=True):
        if timestamp:
            options += struct.pack('!4BII', 1, 1, 8, 10, clock, last_ts)
        assert len(options)%4 == 0
        header = struct.pack('!HHIIBBHHH',80,client,seq&MASK,ack&MASK,
                             (5+len(options)//4)<<4,flags,window,0,0)
        data = header + options + data
        check = checksum(peer_ip+guest_ip+struct.pack('!BBH',0,6,len(data))+data) ^ int(corrupt)
        deliver(6,data[:16]+struct.pack('!H',check)+data[18:])

    first = next_tcp(lambda s,a,f,b:f == 2)
    syn_ts = last_ts
    assert next_tcp(lambda s,a,f,b:f == 2)[:4] == first[:4]
    assert (last_ts - syn_ts) & MASK >= 300, 'early SYN retransmission'
    ours = first[0]+1
    theirs = 0xfffffff0
    segment(theirs,ours,0x12,options=struct.pack('!BBH',2,4,47)+bytes([1,3,3,5]),window=0)
    theirs += 1
    probe = next_tcp(lambda s,a,f,b:bool(b))
    assert probe[4:] == (32768, clock)
    assert probe[3] == b'G' and probe[0] == (ours&MASK)
    persist_ts = last_ts
    assert next_tcp(lambda s,a,f,b:bool(b))[:4] == probe[:4]
    assert (last_ts - persist_ts) & MASK >= 512, 'early zero-window probe'
    ours += 1
    segment(theirs,ours,0x10,window=2)  # scaled to 64 bytes, 47-byte peer MSS less 12 option bytes
    # Drop the first full request segment, then acknowledge only its first 16 bytes.
    first = next_tcp(lambda s,a,f,b: bool(b))
    assert first[0] == (ours&MASK) and first[1] == (theirs&MASK) and len(first[3]) == 35
    data_ts = last_ts
    # Both segments must leave before the first ACK. The second is
    # limited by the scaled window and is not retransmitted on timeout.
    second = next_tcp(lambda s,a,f,b:bool(b))
    assert second[0] == ((ours+35)&MASK) and len(second[3]) == 29
    assert next_tcp(lambda s,a,f,b: bool(b))[:4] == first[:4]
    assert (last_ts - data_ts) & MASK >= 300, 'ambiguous RTT sample after retry'
    request = b'G'+first[3]+second[3]
    ours += 16
    segment(theirs,ours,0x10)
    # Two duplicate ACKs followed by a window change must not fast-retry.
    sent = last_ts
    for window in (1024, 1024, 1025, 1025, 1025):
        segment(theirs, ours, 0x10, window=window)
    assert not any(p[12:14] == b'\x08\x00' and p[23] == 6 and len(p) > 66
                   for p in frames(.25)), 'premature fast retransmit'
    segment(theirs, ours, 0x10, window=1025)
    retry = next_tcp(lambda s,a,f,b:bool(b))
    assert retry[0] == (ours&MASK) and retry[3] == request[17:52]
    assert (last_ts - sent) & MASK < 300, 'fast retransmit waited for timeout'
    # A cumulative ACK can cover previously transmitted bytes beyond
    # the end of the retried segment. Do not wind SND.NXT backwards.
    ours += 48
    segment(theirs, ours, 0x10)
    assert request == b'GET /wire.bin HTTP/1.1\r\nHost: fixture.test\r\nConnection: close\r\n\r\n'
    reply = b'HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n'+BODY
    # The first gap crosses sequence zero. Keep the first bytes on
    # conflicting overlaps and publish nothing before the gap closes.
    for offset, data in ((128,reply[128:256]), (128,b'X'*128),
                         (240,b'Y'*16+reply[256:417])):
        segment(theirs+offset,ours,0x18,data)
        next_tcp(lambda s,a,f,b:a == (theirs&MASK) and f == 0x10)
    segment(theirs,ours,0x18,b'Bad',corrupt=True)
    # Negotiated timestamps are mandatory even when the sequence is correct.
    segment(theirs,ours,0x18,b'Bad',timestamp=False)
    clock = 0  # wrap TSval and the sequence number in the same segment
    segment(theirs,ours,0x18,reply[:128])
    assert next_tcp(lambda s,a,f,b:a == ((theirs+417)&MASK))[5] == 0
    clock = MASK
    segment(theirs+417,ours,0x18,b'Bad')
    assert next_tcp(lambda s,a,f,b:a == ((theirs+417)&MASK))[5] == 0
    clock = 1
    segment(theirs,ours,0x18,reply[:417])  # same bytes must be acknowledged only once
    next_tcp(lambda s,a,f,b:a == ((theirs+417)&MASK))
    # The out-of-order tail itself arrives as reversed IPv4 fragments.
    # Its FIN must remain pending until the missing middle arrives.
    segment(theirs+1070,ours,0x19,reply[1070:])
    assert next_tcp(lambda s,a,f,b:a == ((theirs+417)&MASK) and f == 0x10)[5] == 1
    segment(theirs+400,ours,0x18,reply[400:1070] + b'Z'*97)
    fin = next_tcp(lambda s,a,f,b:f == 0x11)
    assert fin[0] == (ours&MASK) and fin[1] == ((theirs+len(reply)+1)&MASK)
    segment(theirs+len(reply)+1,ours+1,0x10)
    fat = runpy.run_path(str(h['ROOT']/'tests/stage2-fs/fat32_model.py'))['Fat32']
    assert fat((art/'disk.img').read_bytes()).read('/WIRE.BIN') == BODY
    d.key('esc')
    print('PASS: HTTP hostname, timed and fast retransmission, peer MSS, negotiated window scaling, timestamps and PAWS, zero-window persist, partial ACK, wraparound, overlap, first-arrival TCP reassembly, checksum, deferred fragmented FIN and exact FAT32 bytes')

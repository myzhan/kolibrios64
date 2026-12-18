#!/usr/bin/env python3
"""Run the native PPPoE console against an isolated QEMU access concentrator."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
network = runpy.run_path(str(HERE/'check-network.py'))
console = runpy.run_path(str(HERE/'check-socket-servers.py'))
guest, ac = network['GUEST_MAC'], network['PEER_MAC']
other = ac[:-1] + b'\x02'


def tag(kind, data=b''):
    return struct.pack('!HH', kind, len(data)) + data


def frame(code, session, body=b'', source=ac):
    eth = 0x8863 if code else 0x8864
    return (guest + source + struct.pack('!HBBHH', eth, 0x11, code, session, len(body)) + body).ljust(60,b'\0')


def check(peer, art):
    ui = console['desktop']['Desktop'](art)
    send, frames = network['packet_link'](peer)

    def expect(code, sid):
        for packet in frames(8):
            if packet[12:14] not in (b'\x88\x63',b'\x88\x64'):
                continue
            destination = b'\xff'*6 if code == 9 else ac
            assert packet[:12] == destination + guest, packet.hex()
            eth, version, got, session, size = struct.unpack_from('!HBBHH',packet,12)
            assert (eth,version,got,session)==(0x8863 if code else 0x8864,17,code,sid),packet.hex()
            assert 20+size <= len(packet) and not any(packet[20+size:]),packet.hex()
            return packet[20:20+size]
        raise AssertionError(f'missing PPPoE code {code} session {sid}')

    def line(text, row):
        ui.wait(text,console['console_line'](text,row))

    def connect(previous=None):
        console['open_app'](ui,'pppoe')
        padi = expect(9,0)
        assert padi[:8]==tag(0x101)+b'\x01\x03\x00\x08' and len(padi)==16
        uniq = padi[4:]
        assert uniq != previous
        service = tag(0x101,b'broadband')
        cookie = tag(0x104,b'opaque\0')
        relay = tag(0x110,b'line1')
        offer = service + tag(0x102,b'AC') + uniq + cookie + relay
        # Bad tags, stale Host-Uniq and a truncated payload must not select the peer.
        send(frame(7,0,service+uniq+b'\x01\x04\xff\xff',other))
        send(frame(7,0,service+(previous or tag(0x103,b'badvalue')),other))
        send(frame(7,0,offer,other)[:27])
        send(frame(7,0,offer))
        assert expect(0x19,0)==service+uniq+cookie+relay
        send(frame(0x65,12,service+uniq,other))
        send(frame(0x65,0,service+uniq))
        send(frame(0x65,1234,service+uniq))
        line('starting PPPoE session',4)
        return uniq

    uniq = connect()
    echo = bytes.fromhex('c021 0942 000b 12345678')+b'abc'
    send(frame(0,1234,echo,other))
    send(frame(0,2222,echo))
    send(frame(0,1234,echo[:4]+b'\xff\xff'+echo[6:]))
    send(frame(0,1234,echo+b'ignored'))
    assert expect(0,1234)==bytes.fromhex('c021 0a42 000b 00000000')+b'abc'
    line('Got LCP packet',5)
    for i,(proto,name) in enumerate(((0xc029,'CBCP'),(0xc023,'PAP'),(0xc223,'CHAP'),
                                     (0x8021,'IPCP'),(0x80fd,'CCP')),6):
        send(frame(0,1234,struct.pack('!HBBH',proto,1,7,4)))
        line(('Got ' if i==6 else 'got ')+name+' packet',i)
    send(frame(0xa7,1234,source=other))
    send(frame(0xa7,1234))
    line('Got PADT',11)
    ui.key('esc')
    connect(uniq)
    ui.key('esc')
    assert expect(0xa7,1234)==b''
    print('PASS PPPoE discovery, peer and SID checks, LCP echo, control events, remote and local PADT')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pppoe-') as tmp:
        network['check'](Path(tmp),args.bin_dir.resolve(),peer_check=check)

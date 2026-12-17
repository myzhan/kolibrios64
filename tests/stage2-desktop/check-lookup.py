#!/usr/bin/env python3
"""Verify NETWORK.K64 on a private Ethernet link with a synthetic DNS peer."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
whois = runpy.run_path(str(here / 'check-whois.py'))
network = whois['network']
root = network['REPO']
terminal_text = whois['terminal_text']


def run_query(conn, art):
    ui = whois['desktop']['Desktop'](art)
    send, frames = network['packet_link'](conn)
    guest, mac = network['GUEST_IP'], network['DEFAULT_GUEST_MAC']
    dns, peer = network['DNS_IP'], network['PEER_MAC']

    def command(text):
        ui.click(32, 754)
        ui.click(100, 699)
        for ch in 'lookup ' + text:
            ui.key({' ': 'spc', '-': 'minus', '.': 'dot'}.get(ch, ch))
        ui.key('ret')

    def finish(*messages, status=0):
        for text in messages:
            ui.wait(text, terminal_text(text))
        exited = terminal_text(f'[Program exited] Status {status}')
        ui.wait('exit', exited)
        ui.key('esc')
        ui.wait('terminal closed', lambda rgb: not exited(rgb))

    def answers(names):
        # Hold all replies until the last question arrives. A sequential
        # resolver cannot satisfy this peer. Send them in reverse name order.
        pending = {}
        for frame in frames(8):
            if frame[12:14] == b'\x08\x06' and frame[38:42] in (dns, network['PEER_IP']):
                reply = struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                send(mac + peer + b'\x08\x06' + reply + peer + frame[38:42] + mac + guest)
                continue
            if frame[12:14] != b'\x08\0' or frame[23] != 17:
                continue
            packet = frame[34:14+int.from_bytes(frame[16:18],'big')]
            source, target = struct.unpack('!HH',packet[:4])
            if target != 53:
                continue
            question = packet[20:]
            name = question[1:1+question[0]]
            assert name in names and name not in pending
            assert question == bytes([len(name)]) + name + b'\x04test\0\0\x01\0\x01'
            error = names[name]
            response = packet[8:10] + struct.pack('!5H',0x8183 if error else 0x8180,
                                                  1,0 if error else 4,0,0) + question
            if not error:
                # Compressed canonical name, an unrelated A and two
                # addresses in the requested alias chain.
                rr = lambda name, kind, data: name + struct.pack('!HHIH',kind,1,10,len(data)) + data
                alias = struct.pack('!H',0xc000 + len(response) + 12)
                response += rr(b'\xc0\x0c',5,b'\x04real\xc0\x10')
                response += rr(b'\x05other\xc0\x10',1,bytes([192,0,2,99]))
                response += rr(alias,1,bytes([192,0,2,7])) + rr(alias,1,bytes([192,0,2,8]))
            udp = struct.pack('!4H',53,source,len(response)+8,0) + response
            hdr = struct.pack('!BBHHHBBH4s4s',0x45,0,20+len(udp),0,0x4000,64,17,0,dns,guest)
            hdr = hdr[:10] + struct.pack('!H',network['checksum'](hdr)) + hdr[12:]
            pending[name] = source, mac + peer + b'\x08\0' + hdr + udp
            if len(pending) == len(names):
                assert len({port for port,_ in pending.values()}) == len(names)
                for key in reversed(names):
                    send(pending[key][1])
                return
        raise AssertionError('missing DNS question')

    command('127.1 80')
    finish('IP address(es): 127.0.0.1:80/tcp, 127.0.0.1:80/udp')
    command('-a www.test')
    answers({b'www': False})
    finish('IP address(es): 192.0.2.7, 192.0.2.8','Canonical name: real.test')
    command('absent.test')
    answers({b'absent': True})
    finish('Name resolution failed.', status=1)
    missing = list('abcdefgh')
    command('-p ' + ' '.join(name+'.test' for name in missing) + ' www.test')
    answers({**{name.encode(): True for name in missing}, b'www': False})
    finish(*(name+'.test: Name resolution failed.' for name in missing),
           'www.test: IP address(es): 192.0.2.7, 192.0.2.8', 'Canonical name: real.test', status=1)
    command('')
    ui.wait('interactive prompt', terminal_text('Host name to resolve:'))
    for key in ['1','2','7','dot','1','ret']:
        ui.key(key)
    ui.wait('interactive answer', terminal_text('IP address(es): 127.0.0.1'))
    ui.key('ret')
    finish()
    print('PASS NETWORK.K64, IPv4 shorthand, service expansion, parallel DNS with reversed replies, CNAME chain and NXDOMAIN')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-lookup-test-',dir='/tmp') as folder:
        art = Path(folder)
        builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
        files = fixture_manifest(builder,root / 'user/desktop-manifest.json')
        paths = ('/PROGRAMS/LOOKUP.BIN','/LIB/NETWORK.K64','/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN')
        disk = art / 'disk.img'
        disk.write_bytes(builder['build_image'](manifest={p: files[p] for p in paths})[0])
        network['check'](art, args.bin_dir.resolve(), existing_disk=disk, peer_check=run_query)

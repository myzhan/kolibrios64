#!/usr/bin/env python3
"""Verify two UDP endpoints, ordered burst reception, overflow and wrap."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-network.py'))
ROOT = net['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def bursts(peer, art):
    send, frames = net['packet_link'](peer)
    remote, guest = net['PEER_IP'], net['GUEST_IP']
    mac, nic = net['PEER_MAC'], net['GUEST_MAC']

    def packet(value, dest=54321):
        udp = struct.pack('!HHHH', 42000+value, dest, 12, 0) + struct.pack('<I', value)
        hdr = struct.pack('!BBHHHBBH4s4s', 0x45, 0, 32, value, 0, 64, 17, 0, remote, guest)
        hdr = hdr[:10] + struct.pack('!H', net['checksum'](hdr)) + hdr[12:]
        send(nic + mac + net['IPV4'] + hdr + udp)

    Desktop(art).key('meta_l-r')
    expected = 0
    for frame in frames(15):
        if frame[12:14] == net['ARP'] and frame[38:42] == remote:
            send(nic + mac + net['ARP'] + struct.pack('!HHBBH', 1, 0x800, 6, 4, 2)
                 + mac + remote + nic + guest)
            continue
        if frame[12:14] != net['IPV4'] or frame[23] != 17 or frame[34:38] != struct.pack('!HH',54321,41000):
            continue
        stage, = struct.unpack_from('<I', frame, 42)
        assert stage == expected, (stage, expected)
        if stage == 99:
            print('PASS UDP 10 packets, overflow, wrap, short buffer and sender metadata')
            return
        if stage == 0:
            for value in range(10):
                packet(value)
            packet(999)  # full queue drops the newest packet
            expected = 6
        else:
            for value in range(10,16):
                packet(value)
            expected = 99
        packet(777, 54322)
    raise ValueError(f'no UDP signal for stage {expected}')


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'udp-queue-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = art / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    net['check'](art, bin_dir, existing_disk=disk, peer_check=bursts)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-udp-queue-',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

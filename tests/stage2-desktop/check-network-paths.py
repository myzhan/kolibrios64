#!/usr/bin/env python3
"""Drive boot DHCP, NetStat, NetCfg and Zeroconf without any network program aliases."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
zero = runpy.run_path(str(HERE/'check-zeroconf.py'))
net, dhcp, ROOT = zero['net'], zero['dhcp'], zero['root']
matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
session = runpy.run_path(str(HERE/'check-ktcc.py'))['compiler_session']
NIC = 'e1000e'
STATUS = '/SYS/NETWORK/NETSTAT'
CONFIG = '/SYS/NETWORK/NETCFG'
SERVICE = '/SYS/NETWORK/@ZEROCONF'


def exchange(peer, art):
    ui, launch, _, _ = session(art)
    send, frames = net['packet_link'](peer)
    request, reply = dhcp['exchange'](send, frames, net['checksum'], net['GUEST_MAC'], net['PEER_MAC'])

    def lease():
        xid = request(1)
        reply(2, xid)
        assert request(3) == xid
        reply(5, xid, unicast=True)

    def locate(heading):
        origins = ((192,224), (320,344), (320,340))
        return ui.wait(heading, lambda f: next(((x,y) for x,y in origins if
                       matches(f, x+24, y+16, heading, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))), None))

    def text(dx, dy, label, fg='e9edf2', bg='182532'):
        ui.wait(label, lambda f: matches(f, x+dx, y+dy, label, bytes.fromhex(fg), bytes.fromhex(bg)))

    def connected():
        ui.wait('lease notification', lambda f: zero['card'](f, zero['CONNECTED']))
        ui.click(990, 32)
        ui.move(940, 580)
        ui.wait('dismiss notification', lambda f: not zero['card'](f, zero['CONNECTED']))

    # The NEC8 wired profile must bind before the first user application.
    lease()
    launch(STATUS.lower())
    x,y = locate('Network status')
    text(24, 47, net['NIC_NAMES'][NIC])
    text(205, 84, net['GUEST_MAC'].hex(':').upper())
    text(205, 112, '10.23.7.16')
    ui.key('tab')
    text(205, 148, '255.255.255.0')
    text(205, 176, '10.23.7.1')
    text(205, 204, '10.23.7.53')
    text(205, 232, '1500')
    print('PASS automatic DHCP before launching', STATUS, 'MAC, lease, mask, gateway, DNS, MTU')

    # NetStat's Configure action must work on an original-layout volume.
    ui.click(x+74, y+264)
    ui.move(940, 580)
    x,y = locate('Network devices')
    text(186, 85, '10.23.7.16', bg='365672')
    ui.key('f4')
    lease()
    text(24, 278, 'DHCP settings applied.', 'ade8f4')
    ui.key('esc')
    x,y = locate('Network status')
    text(205, 204, '10.23.7.53')
    ui.key('esc')
    print('PASS', CONFIG, 'launched from Configure, requested a fresh lease and returned')

    launch(SERVICE.lower())
    connected()
    launch(SERVICE.lower()+' reload')
    lease()
    connected()
    launch(SERVICE.lower()+' stop')
    list(frames(.7))
    net['runtime']['monitor'](art,'set_link knet off')
    list(frames(1))
    rgb = net['runtime']['parse_ppm'](net['runtime']['logical_capture'](art,'demo.ppm'))[2]
    assert not zero['card'](rgb, zero['DISCONNECTED'])
    print('PASS', SERVICE, 'connection notification, reload, new handshake and stop')


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', STATUS, CONFIG, SERVICE)
    disk = work/'network.img'
    manifest = {p:files[p] for p in paths}
    manifest['/SETTINGS/NETWORK.INI'] = ROOT/'user/settings/network-nec8.ini'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    net['check'](work/'vm', bin_dir, nic=NIC, existing_disk=disk, peer_check=exchange)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-netpaths.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

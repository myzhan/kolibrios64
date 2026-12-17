#!/usr/bin/env python3
"""Drive the native Zeroconf service against an isolated DHCP peer."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-network.py'))
dhcp = runpy.run_path(str(HERE / 'dhcp-peer.py'))
desktop = dhcp['desktop']
run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
root = net['REPO']
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()
CONNECTED = 'You are now connected to the network.'
DISCONNECTED = 'You are now disconnected from the network.'
CONFLICT = 'An IP address conflict has been detected on the network.'


def card(frame, message, y=27):
    x = 1000 - 6 * len(message)
    for i, ch in enumerate(message):
        for row in range(9):
            bits = font[ord(ch) * 9 + row]
            index = ((y + row) * 1024 + x + i * 6) * 3
            for col in range(5):
                if frame[index] != (208 if bits & (1 << col) else 34):
                    return False
                index += 3
    return True


def service(peer, art):
    ui = desktop['Desktop'](art)
    send, frames = net['packet_link'](peer)
    request, reply = dhcp['exchange'](send, frames, net['checksum'], net['GUEST_MAC'], net['PEER_MAC'])

    def bind():
        xid = request(1)
        reply(2, xid)
        assert request(3) == xid
        reply(5, xid, unicast=True)

    def notice(text):
        ui.wait(text, lambda f: card(f, text))
        ui.click(990, 32)
        ui.move(940, 580)
        ui.wait('dismiss', lambda f: not card(f, text))

    def link(state):
        net['runtime']['monitor'](art, 'set_link knet ' + state)

    bind()
    run(ui, 'zeroconf')
    notice(CONNECTED)
    # An address claim by the local MAC must not trigger an alert.
    claim = bytearray(net['arp_request'](dhcp['OFFERED']))
    claim[28:32] = dhcp['OFFERED']
    local = bytearray(claim)
    local[6:12] = local[22:28] = net['GUEST_MAC']
    send(local)
    list(frames(.6))
    assert not card(net['runtime']['parse_ppm'](
        net['runtime']['logical_capture'](art, 'demo.ppm'))[2], CONFLICT)
    send(claim)
    notice(CONFLICT)
    # The new carrier must trigger a fresh lease instead of announcing
    # the previous link's cached address before an ACK.
    link('off')
    notice(DISCONNECTED)
    link('on')
    bind()
    notice(CONNECTED)
    run(ui, 'zeroconf reload')
    bind()
    notice(CONNECTED)
    run(ui, 'zeroconf')
    run(ui, 'zeroconf stop')
    list(frames(.6))
    link('off')
    list(frames(1))
    assert not card(net['runtime']['parse_ppm'](
        net['runtime']['logical_capture'](art, 'demo.ppm'))[2], DISCONNECTED)
    print('PASS Zeroconf startup lease, conflict, carrier change, reacquisition, reload and stop')


def check(work, bin_dir):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/ZEROCONF.BIN')}
    config = work / 'network.ini'
    config.write_bytes(b'[ip?]\r\nip_type=dhcp\r\ndns_type=auto\r\n')
    manifest['/SETTINGS/NETWORK.INI'] = config
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    net['check'](work / 'vm', bin_dir, nic='e1000e', existing_disk=disk, peer_check=service)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-zeroconf-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())

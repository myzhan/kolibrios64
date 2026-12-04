#!/usr/bin/env python3
"""Drive short DHCP leases against a controlled QEMU Ethernet peer."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
network = runpy.run_path(str(HERE / 'check-network.py'))
dhcp = runpy.run_path(str(HERE / 'dhcp-peer.py'))


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-dhcp-renew-', dir='/tmp') as directory:
        def peer_check(peer, art):
            send, frames = network['packet_link'](peer)
            dhcp['check_lease_maintenance'](art, send, frames, network['checksum'],
                                            network['GUEST_MAC'], network['PEER_MAC'])

        network['check'](Path(directory), bin_dir, peer_check=peer_check)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    check(parser.parse_args().bin_dir.resolve())

#!/usr/bin/env python3
"""Exercise Intel legacy and advanced descriptor rings with QEMU PCI DMA."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))


def guest(work, fixture, nic):
    network = runpy.run_path(str(HERE / 'check-network.py'))

    def verify(peer, art):
        deadline = time.monotonic() + 10
        while True:
            serial = (art / 'serial.log').read_text(errors='replace')
            if 'K64-INTEL-RING-OK' in serial:
                break
            if 'K64-INTEL-RING-FAIL' in serial or time.monotonic() >= deadline:
                raise ValueError(f'{nic} failed the TX ring probe')
            time.sleep(.05)
        send, frames = network['packet_link'](peer)
        header = b'\xff' * 6 + network['GUEST_MAC'] + b'\x88\xb5'
        burst = [p for p in frames(1) if p.startswith(header)]
        expected = [header + bytes([i]) * (114 + 4 * (i % 2)) for i in range(1, 66)]
        if burst != expected:
            raise ValueError(f'{nic} sent unexpected ring sequence {[p[14:15] for p in burst]}')
        network['check_link'](peer, art, False, False, False, nic=nic)
        # Every RX slot must be reused. On 82576 the device writes receive
        # metadata over the buffer address, so an initial pass is insufficient.
        reply = network['PEER_MAC'] + network['GUEST_MAC'] + network['IPV4']
        for seq in range(100, 165):
            payload = bytes([seq]) * 1459
            send(network['echo_request'](seq, payload))
            for packet in frames(2):
                if packet.startswith(reply) and packet[34:36] == b'\0\0' and packet[42:] == payload:
                    break
            else:
                raise ValueError(f'{nic} lost RX packet {seq} on descriptor reuse')

    network['check'](work, fixture, nic=nic, peer_check=verify)
    print(f'PASS {nic} 64 slots, full ring, delayed DD, ordered reclaim and wrap')


def check(bin_dir):
    driver = 'drivers/net/i8254x.inc'
    probe = (HERE / 'intel-ring-probe.inc').read_text()
    edits = [
        (driver, 'i8254x_send:', probe + '\ni8254x_send:'),
        (driver, '        test    byte [net_tx_ring + rdx + 12], 1',
         '        cmp     eax, [intel_fixture_hold]\n        je      .done\n'
         '        test    byte [net_tx_ring + rdx + 12], 1'),
        (driver, '        test    dword [rdi + 8], I8254X_STATUS_PCIX',
         '        test    r13d, INTEL_DEVICE_82544'),
        ('drivers/net/ethernet-data.inc', 'intel_tx_last:    dd 0',
         'intel_tx_last:    dd 0\nintel_fixture_hold dd -1'),
        ('drivers/net/ethernet.inc', '        mov     [net_driver_kind], r14d',
         '        mov     [net_driver_kind], r14d\n        call    intel_ring_probe'),
    ]
    with tempfile.TemporaryDirectory(prefix='k64-intel-rings-', dir='/tmp') as tmp:
        work = Path(tmp)
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, edits)
        with ThreadPoolExecutor(max_workers=2) as workers:
            runs = [workers.submit(guest, work / nic, fixture, nic)
                    for nic in ('e1000-82544gc', 'igb', 'e1000e')]
            for run in runs:
                run.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    check(parser.parse_args().bin_dir.resolve())

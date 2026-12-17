#!/usr/bin/env python3
"""Exercise PRO/100 transmit queues and media detection with a real QEMU NIC and scripted PHY states."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
network = runpy.run_path(str(HERE / 'check-network.py'))


def check(bin_dir, nic='i82559c'):
    driver = 'drivers/net/i8255x.inc'
    model = (HERE / 'i8255x-media-model.inc').read_text()
    edits = [
        (driver, '        test    al, 0x80               ; CUS active, retry at next pump',
         '        or      al, [eepro_model_hold]\n        test    al, 0x80'),
        (driver, 'eepro_command:', '''eepro_command:
        cmp     byte [eepro_model_reject], 0
        je      .normal
        stc
        ret
.normal:'''),
        (driver, 'eepro_mdio_read:', model + '\neepro_mdio_read:'),
        (driver, '        nic_port EEPRO_MDI_CTRL',
         '        mov     [eepro_model_command], eax\n        nic_port EEPRO_MDI_CTRL'),
        (driver, '        in      eax, dx\n        test    eax, EEPRO_MDI_READY',
         '        call    eepro_model_read\n        test    eax, EEPRO_MDI_READY'),
        (driver, '        call    eepro_media\n        mov     eax, 1',
         '        call    eepro_media\n        call    eepro_model_probe\n'
         '        jc      .reset_fail\n        mov     eax, 1'),
        ('drivers/net/ethernet-data.inc', 'eepro_next_media: dq 0', '''eepro_next_media: dq 0
eepro_model_command dd 0
eepro_model_hold db 0
eepro_model_reject db 0
eepro_model_mode db 0
eepro_model_bmsr_reads db 0
eepro_model_phy dw 0x1000, 0x7809, 0, 0, 0x1e1, 0x1e1, 26 dup 0'''),
    ]

    def verify(peer, art):
        # The desktop announces boot before it probes the network adapter.
        deadline = time.monotonic() + 10
        while 'K64-PRO100-MDI-OK' not in (art / 'serial.log').read_text(errors='replace'):
            if time.monotonic() >= deadline:
                raise ValueError('PRO/100 MDI or transmit ring probe failed')
            time.sleep(.05)
        prefix = network['PEER_MAC'] + network['DEFAULT_GUEST_MAC'] + bytes.fromhex('88b5')
        _, frames = network['packet_link'](peer)
        actual = [frame for frame in frames(.5) if frame.startswith(prefix)]
        expected = [prefix + bytes([i]) * (1500 if i == 15 else 46 + i) for i in range(18)]
        if actual != expected:
            raise ValueError(f'PRO/100 transmit order or payload mismatch: {[len(f) for f in actual]}')
        network['check_link'](peer, art, False, False, False, nic=nic)

    with tempfile.TemporaryDirectory(prefix='k64-i8255x-', dir='/tmp') as tmp:
        work = Path(tmp)
        fixture = hardware['fixture_kernel'](work, bin_dir, edits)
        network['check'](work / 'guest', fixture, nic=nic, peer_check=verify)
    print('PASS PRO/100 16-slot transmit wrap, full queue, SCB retry, MDI timeout, latch-low status, link loss, recovery and duplex selection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--nic', choices=('i82559c', 'i82557a'), default='i82559c')
    args = parser.parse_args()
    check(args.bin_dir.resolve(), args.nic)

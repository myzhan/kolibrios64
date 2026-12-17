#!/usr/bin/env python3
"""Exercise PNIC EEPROM, external MII, internal NWay and FIFO recovery."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import shutil
import struct
import tempfile
import zlib


HERE = Path(__file__).resolve().parent
BASE = runpy.run_path(str(HERE / 'check-tulip-direct.py'))
DRIVER = 'drivers/net/dec21x4x.inc'
PNIC = 'drivers/net/tulip-pnic.inc'


def receive_fixture():
    for nonce in range(65536):
        packet = bytes.fromhex('525400123456525400aabb0188b5') + bytes(44) + struct.pack('<H', nonce)
        fcs = struct.pack('<I', zlib.crc32(packet))
        if fcs[-1] == 0 and fcs[-2] != 0:
            break
    else:
        raise AssertionError('test frame must have one trailing zero FCS byte')
    frame = packet + fcs
    prefix, tail = frame[:17], frame[17:]
    bad = bytes((tail[0] ^ 1,)) + tail[1:]
    prefix, tail, bad = (','.join(map(str, part)) for part in (prefix, tail, bad))
    return f'''
PNIC_FIXTURE_LAST = ({len(frame)} shl 16) or 0x8180
fixture_pnic_head:
        db PNIC_RX_CHUNK-17 dup 0xa5
        db {prefix}
fixture_pnic_tail:
        db {tail}
        db PNIC_RX_CHUNK-({len(frame)}-17) dup 0
fixture_pnic_bad_tail:
        db {bad}
        db PNIC_RX_CHUNK-({len(frame)}-17) dup 0
'''


def check(work, bin_dir, base_disk, *, external):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    network['NIC_NAMES']['tulip'] = 'Lite-On LC82C168 PNIC'
    model = (f'PNIC_FIXTURE_EXTERNAL = {int(external)}\n' + receive_fixture()
             + (HERE / 'tulip-pnic-model.inc').read_text())
    edits = [
        ('drivers/net/ethernet.inc', '        cmp     eax, 0x00191011',
         '''        cmp     eax,0x00191011
        jne     @f
        mov     eax,0x000211ad
@@:
        cmp     eax, 0x00191011'''),
        ('drivers/net/ethernet-data.inc', 'tulip_srom_header: rb 26', '''tulip_srom_header: rb 26
pnic_fixture_word: db 0
pnic_fixture_eeprom_busy: db 0
pnic_fixture_mii_busy: db 0
pnic_fixture_mii_cmd: dd 0
pnic_fixture_bmcr: dw 0x0c00
pnic_fixture_advert: dw 0
pnic_fixture_cycles: db 0
pnic_fixture_pulse: db 0
pnic_fixture_hundred: db 0
pnic_fixture_fault: db 0
pnic_fixture_rx_checked: db 0'''),
        (PNIC, '        in      eax,dx\nend macro', '''        if offset = 9 * 8
                call    pnic_fixture_eeprom
        else if offset = 0xa0
                call    pnic_fixture_mii
        else if offset = 0xb8
                call    pnic_fixture_nway
        else
                xor     eax,eax        ; NWay result is provided at 0xb8
        end if
end macro'''),
        (PNIC, '        out     dx,eax\nend macro', '        call    pnic_fixture_write\nend macro'),
        (PNIC, 'tulip_pnic_mac:', model + '\ntulip_pnic_mac:'),
        (DRIVER, '        mov     ebx, TULIP_RX_COUNT\n.next:',
         '''        call    pnic_fixture_ready
        jc      .done
        mov     ebx, TULIP_RX_COUNT
.next:'''),
    ]
    fixture = BASE['HW']['fixture_kernel'](work, bin_dir, edits)
    guest = work / 'guest'
    guest.mkdir()
    disk = guest / 'disk.img'
    shutil.copyfile(base_disk, disk)
    network['check'](guest, fixture, nic='tulip', existing_disk=disk)
    media = 'external MII' if external else 'internal NWay, remote fault and renegotiation'
    print(f'PASS: LC82C168 EEPROM, {media}, FIFO recovery and descriptor DMA')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tulip-pnic-', dir='/tmp') as directory:
        root = Path(directory)
        disk = BASE['make_desktop'](root)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check, root / name, args.bin_dir.resolve(), disk, external=external)
                     for name, external in (('mii', True), ('nway', False))]
            for case in cases:
                case.result()

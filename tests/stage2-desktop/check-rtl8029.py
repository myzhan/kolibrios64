#!/usr/bin/env python3
"""Exercise NE2000 word DMA and the byte-mode RAM, PROM and ring fallback."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
network = runpy.run_path(str(HERE / 'check-network.py'))


def check(bin_dir):
    driver = 'drivers/net/rtl8029.inc'
    # QEMU exposes only the 0x4000..0x7fff RAM window and a duplicated
    # 16-bit PROM. Relocate the smaller 8 KiB window inside that RAM and
    # present a packed PROM. Data-port I/O and RX/TX DMA still run in QEMU.
    edits = [
        (driver, 'NE8_TX_PAGE = 0x20', 'NE8_TX_PAGE = 0x40'),
        (driver, '        repe cmpsb', '''        cmp     byte [ne_word_mode], 0
        je      .compare
        xor     byte [rdi+1], 1          ; word probe readback mismatch
.compare:
        repe cmpsb'''),
        (driver, '        lea     rdi, [net_mac]', '''        cmp     byte [ne_word_mode], 0
        jne     .fail
        cmp     byte [ne_rx_first], 0x46
        jne     .fail
        cmp     byte [ne_rx_end], 0x60
        jne     .fail
        xor     ecx, ecx
.pack:
        mov     al, [rsi+rcx*2]
        mov     [rsi+rcx], al
        inc     ecx
        cmp     ecx, 6
        jb      .pack
        lea     rdi, [net_mac]'''),
        # A lost RDC must terminate even if the card never clears busy.
        (driver, '        ne_set  0, 0x61', '''        mov     byte [ne_force_timeout], 1
        call    ne_dma_wait
        jnc     .fail
        mov     byte [ne_force_timeout], 0
        ne_set  0, 0x61'''),
        (driver, '        test    al, 0x40', '''        cmp     byte [ne_force_timeout], 0
        je      .sample
        and     al, not 0x40
.sample:
        test    al, 0x40'''),
        ('drivers/net/ethernet-data.inc', 'ne_next_page:     db 0',
         'ne_next_page:     db 0\nne_force_timeout: db 0'),
    ]
    with tempfile.TemporaryDirectory(prefix='k64-rtl8029-', dir='/tmp') as tmp:
        work = Path(tmp)
        fixture = hardware['fixture_kernel'](work, bin_dir, edits)
        network['check'](work / 'word', bin_dir, nic='ne2k_pci')
        network['check'](work / 'byte', fixture, nic='ne2k_pci')
    print('PASS RTL8029 native 16-bit, failed RAM probe, 8-bit fallback, bounded remote DMA and ring wrap')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    check(parser.parse_args().bin_dir.resolve())

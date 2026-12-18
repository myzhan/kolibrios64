#!/usr/bin/env python3
"""Check last-session ISO mounting with a controlled ATAPI TOC response."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
image = runpy.run_path(str(HERE / 'check-virtdisk.py'))
ROOT = hardware['REPO']
SESSION = 64
ISO_BLOCK = image['ISO_BLOCK']
OLD_DATA = image['OPTICAL_PAYLOAD']
NEW_DATA = OLD_DATA.replace(b'Optical', b'Session')


def prepare(art, bin_dir):
    primary = image['make_iso']()
    padding = bytes(SESSION * ISO_BLOCK - len(primary))
    latest = image['make_iso'](True, session_lba=SESSION, inherited_lba=29, payload=NEW_DATA)
    multi = primary + padding + latest
    valid = art / 'valid.iso'
    invalid = art / 'invalid.iso'
    single = art / 'single.iso'
    valid.write_bytes(multi)
    invalid.write_bytes(multi + bytes(ISO_BLOCK))
    single.write_bytes(primary)
    valid_count = len(multi) // ISO_BLOCK
    invalid_count = valid_count + 1
    decode = ".decode:\n        cmp     word [atapi_payload],0x0a00"
    inject = f""".decode:
        ; Substitute multisession fields after a real packet completes.
        mov     eax,{SESSION}
        cmp     qword [ata_capacity],{valid_count * 4}
        je      .fixture_session
        cmp     qword [ata_capacity],{invalid_count * 4}
        jne     .decode_wire
        lea     rax,[atapi_legacy_session_cdb]
        cmp     rbx,rax
        je      .fixture_invalid
        ; A format 0 header received for modern format 1 forces the retry.
        mov     word [atapi_payload],0x1200
        jmp     .decode_wire
.fixture_invalid:
        mov     eax,{invalid_count}
.fixture_session:
        mov     word [atapi_payload],0x0a00
        mov     word [atapi_payload+2],0x0201
        mov     byte [atapi_payload+5],0x14
        bswap   eax
        mov     [atapi_payload+8],eax
.decode_wire:
        cmp     word [atapi_payload],0x0a00"""
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/block/ahci-prdt.inc', '        cmp     qword [rsi],0', '''        cmp     byte [atapi_fixture_lowmem],0
        jne     .done
        cmp     qword [rsi],0'''),
        ('drivers/block/ata-pio-state.inc', 'ata_poll_hz:', '''atapi_fixture_counts: dq 0
atapi_fixture_reads: dq 0
atapi_fixture_case: dq 0
atapi_fixture_real: dq 0
atapi_fixture_short: db 0
atapi_fixture_lowmem db 0
atapi_fixture_full: rb 6144
atapi_fixture_reference: rb 65536
atapi_fixture_sliced: rb 65536
ata_poll_hz:'''),
        ('drivers/block/atapi-pio.inc', '.complete:\n', '''.complete:
        cmp     byte [atapi_fixture_short],0
        je      .wire_complete
        cmp     al,3
        jne     .error
        test    r13d,r13d
        jnz     .error
        mov     rdx,r14
        call    atapi_fixture_reply
        lea     rdi,[r14+rax]
        mov     r13d,ATAPI_SENSE_BYTES
        sub     r13d,eax
        mov     al,3
.wire_complete:
'''),
        ('drivers/block/ahci.inc', '        cmp     r8d, r13d\n', '''        cmp     byte [atapi_fixture_short],0
        je      .wire_count
        cmp     r8d,ATAPI_SENSE_BYTES
        jne     .error
        lea     rdx,[r15+AHCI_DMA_BUFFER]
        call    atapi_fixture_reply
        mov     r8d,eax
.wire_count:
        cmp     r8d, r13d
'''),
        ('drivers/block/atapi-events.inc', '        mov     r12d,[blk_active_medium]', '''
        mov     r13,[blk_backend]
        mov     r14d,[blk_active_medium]
        mov     r12d,[blk_active_medium]'''),
        ('drivers/block/atapi-events.inc', '        blk_leave', '''
        lea     rsi,[atapi_fixture_restore_error]
        cmp     [blk_active_medium],r14d
        jne     .report
        cmp     [blk_backend],r13
        jne     .report
        lea     rsi,[atapi_fixture_restore_ok]
.report:
        call    com1_puts
        blk_leave'''),
        ('drivers/block/atapi-events.inc', '        mov     r8d,ATAPI_EVENT_BYTES\n        call    qword [ata_packet_exec]', '''
        mov     r8d,ATAPI_EVENT_BYTES
        call    qword [ata_packet_exec]
        cmp     qword [ata_packet_exec],atapi_pio_packet
        je      .real_event
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .checked
.real_event:
        push    rax
        push    rsi
        lea     rsi,[atapi_fixture_event_pio]
        cmp     qword [ata_packet_exec],atapi_pio_packet
        je      .log
        lea     rsi,[atapi_fixture_event_sata]
.log:
        call    com1_puts
        pop     rsi
        pop     rax
.checked:'''),
        ('drivers/block/atapi.inc', decode, inject),
        ('drivers/block/atapi.inc', 'mov     [rsp+39],cx',
         'mov     [rsp+39],cx\n        inc     dword [atapi_fixture_reads]'),
        ('drivers/block/atapi.inc', 'mov     byte [ata_packet_failed],0',
         'mov     byte [ata_packet_failed],0\n        call    atapi_read_probe'),
        ('drivers/block/atapi.inc', 'call    ata_wait_10ms', 'call    atapi_ready_tick'),
        ('drivers/block/atapi.inc', 'atapi_measure:\n',
         (HERE / 'atapi-ready-model.inc').read_text()
         + (HERE / 'atapi-event-model.inc').read_text()
         + (HERE / 'atapi-short-model.inc').read_text()
         + (HERE / 'atapi-read-model.inc').read_text()
         + '\natapi_measure:\n        call    atapi_ready_probe\n'),
    ])
    return fixture, valid, invalid, single


def check(art, bin_dir):
    fixture, valid, invalid, single = prepare(art, bin_dir)
    def optical_drive(device, path):
        return f'if=none,id={device},file={path},format=raw,media=cdrom,readonly=on'
    with hardware['machine'](
            art, fixture, ROOT / 'build/fs-v1/disk-desktop.img',
            serial=f'file:{art / "serial.log"}',
            drives=(optical_drive('later', valid), optical_drive('bogus', invalid)),
            devices=('ich9-ahci,id=cds', 'ide-cd,drive=later,bus=cds.0',
                     'ide-cd,drive=bogus,bus=ide.1,unit=0')):
        serial = art / 'serial.log'
        until = time.monotonic() + 40
        while time.monotonic() < until:
            if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text(errors='replace'):
                break
            time.sleep(.1)
        else:
            raise RuntimeError('desktop did not start with optical fixtures')

        assert b'K64-SATAPI-PRDT-OK' in serial.read_bytes(), 'multi-page SATAPI READ(10) failed'
        assert b'K64-ATAPI-READY-OK' in serial.read_bytes(), 'readiness sequence failed'
        log = serial.read_bytes()
        assert b'K64-ATAPI-READ-FAIL' not in log, 'invalid ATAPI block slicing or batch count'
        for transport in ('PIO', 'SATA'):
            assert f'K64-ATAPI-READ-{transport}-OK'.encode() in log, transport
        ui = image['ImageDesktop'](art)

        def browse(path):
            ui.click(32, 754)
            ui.click(100, 699)
            ui.type_line('files ' + path)
            ui.keys('ret')
            ui.move(990, 700)
            ui.text('Open optical volume', 332, 352, path, 'ade8f4')

        def preview(payload):
            ui.keys('f3')
            ui.text('Read expected data extent', 732, 380, payload[:16].decode('ascii'))
            ui.keys('end')
            last = (len(payload) - 1) // 160 * 160
            final = ''.join(chr(b) if 32 <= b <= 126 else '.' for b in payload[last:last+16])
            ui.text('Read tail of the same file', 732, 380, final)

        browse('/sr0/1/')
        ui.text('Last session wins over the first ISO tree', 396, 405, 'JOLIET.TXT')
        ui.keys('down')
        preview(OLD_DATA)
        ui.keys('backspace', 'up', 'ret')
        ui.text('Last-session subdirectory', 332, 352, '/sr0/1/DOCS', 'ade8f4')
        preview(NEW_DATA)
        ui.keys('esc')

        monitor = hardware['monitor']
        def wait_tray(backend, state):
            until = time.monotonic() + 6
            while time.monotonic() < until:
                lines = monitor(art, 'info block').splitlines()
                for i, line in enumerate(lines):
                    if line.startswith((backend + ':', backend + ' (')):
                        if any(state in text for text in lines[i+1:i+5] if 'Removable' in text):
                            return
                time.sleep(.1)
            raise AssertionError((backend, state, lines))

        wait_tray('later', 'Removable device: locked, tray closed')
        wait_tray('bogus', 'Removable device: locked, tray closed')
        monitor(art, 'eject later')
        wait_tray('later', 'not locked, tray open')
        output = monitor(art, f'change later "{single}" raw')
        assert 'error' not in output.lower() and 'not found' not in output.lower(), output
        browse('/sr0/1/')
        ui.text('New medium uses session zero again', 396, 405, 'NOTICE.TXT')
        ui.keys('down')
        preview(OLD_DATA)
        ui.keys('esc')

        browse('/cd0/1/')
        ui.text('Out-of-range TOC falls back to session zero', 396, 405, 'NOTICE.TXT')
        ui.keys('down')
        preview(OLD_DATA)
        ui.keys('esc')

        interleaved = art / 'interleaved.iso'
        interleaved.write_bytes(image['make_weave_iso']())
        wait_tray('later', 'Removable device: locked, tray closed')
        monitor(art, 'eject -f bogus')
        output = monitor(art, f'change bogus "{interleaved}" raw')
        assert 'error' not in output.lower() and 'not found' not in output.lower(), output
        browse('/cd0/1/')
        ui.text('Interleaved disc mounted after replacement', 396, 405, 'MIXED.TXT')
        ui.keys('down')
        preview(image['MIXED_DATA'])
        log = serial.read_bytes().split(b'K64-FOUNDATION-OK', 1)[1]
        assert b'K64-ATAPI-RESTORE-FAIL' not in log
        for transport in ('PIO', 'SATA'):
            event = f'K64-ATAPI-EVENT-{transport}'.encode()
            assert log.count(event) >= 2, f'{transport} stopped polling after first response'
            assert b'K64-ATAPI-RESTORE-OK' in log.split(event, 1)[1], transport
    print('PASS: ATAPI PIO/SATA 512-4096 byte blocks, 60 KiB SATAPI PRDT and low-memory fallback, batched and cached reads, media protection, events and eject, short sense responses, sense-based retries, single-block fallback, spin-up, empty tray, attention, sense errors, last-session Joliet, absolute extents, malformed TOC fallback and interleaved reads')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    # Keep the monitor socket path short on both Linux and macOS.
    with tempfile.TemporaryDirectory(prefix='k64-cd-session-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

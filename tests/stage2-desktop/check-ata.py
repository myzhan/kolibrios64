#!/usr/bin/env python3
"""Persist files on MBR and GPT FAT32 disks through PCI IDE and AHCI."""
import argparse
import binascii
from pathlib import Path
import re
import runpy
import struct
import tempfile
import time
from uuid import UUID

HERE = Path(__file__).resolve().parent
usb = runpy.run_path(str(HERE / 'check-usb-storage.py'))
hw = usb['hardware']
root = hw['REPO']
fat32 = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']


def make_gpt(output, lba, sectors):
    # Store another FAT32 partition under the EFI GUID. It stays reserved
    # even when it is the first table entry and has a valid boot sector.
    entries = bytearray(128 * 128)
    esp = UUID('c12a7328-f81f-11d2-ba4b-00a0c93ec93b').bytes_le
    basic = UUID('ebd0a0a2-b9e5-4433-87c0-68b6b72699c7').bytes_le
    for slot, kind, start in ((0, esp, 2048), (1, basic, lba)):
        struct.pack_into('<16s16sQQQ', entries, slot * 128, kind,
                         UUID(int=slot + 1).bytes_le, start, start + sectors - 1, 0)

    last = lba + sectors + 2048
    array_sectors = len(entries) // 512
    for local, alternate, table in ((1, last, 2), (last, 1, last - array_sectors)):
        header = bytearray(512)
        struct.pack_into('<8sIIIIQQQQ16sQIII', header, 0, b'EFI PART', 0x10000, 92,
                         0, 0, local, alternate, 34, last - array_sectors - 1,
                         UUID(int=5).bytes_le, table, 128, 128, binascii.crc32(entries))
        struct.pack_into('<I', header, 16, binascii.crc32(header[:92]))
        output.seek(local * 512)
        output.write(header)
        output.seek(table * 512)
        output.write(entries)
    return last, last - array_sectors


def damage_table(disk, table):
    with disk.open('r+b') as output:
        output.seek(table * 512 + 64)
        output.write(b'\xff')


def check_dma_recovery(directory):
    # Keep the pattern outside the FAT32 partition. Force the same IDENTIFY
    # decoder to select LBA28 so both ATA DMA command families are exercised.
    with tempfile.TemporaryDirectory(prefix='kolibri-ide-dma-') as work:
        work = Path(work)
        payload = (root/'build/fs-v1/disk-desktop.img').read_bytes()
        disk = work/'dma.raw'
        with disk.open('wb') as output:
            mbr = bytearray(512)
            struct.pack_into('<B3xB3xII', mbr, 446, 0, 0x0c, 2048, len(payload)//512)
            mbr[510:512] = bytes.fromhex('55aa')
            output.write(mbr)
            output.seek(16*512)
            output.write(b''.join(bytes([i])*512 for i in range(1, 131)))
            output.seek(2048*512)
            output.write(payload)

        identify = '        mov     dx, word [ata_ident + 83*2]'
        probe = '        call    ata_dma_probe'
        complete = '.completed:\n        mov     dx,r12w'
        fixture = hw['fixture_kernel'](work/'fixture', directory, [
            ('drivers/block/ata-identify.inc', identify, identify+'\n        mov [ata_dma_test_caps],dx\n        and dx,not 0x400'),
            ('drivers/block/ata-pio.inc', probe, probe+'\n        call ata_dma_test'),
            ('drivers/block/ata-pio.inc', '.command:\n        out     dx, al',
             '.command:\n        inc dword [ata_test_pio_commands]\n        out     dx, al'),
            ('drivers/block/ata-dma-state.inc',
             'ata_dma_buffers: rb BLK_MAX_MEDIA * ATA_DMA_STRIDE - 1\n                 db 0',
             'ata_dma_buffers: rb BLK_MAX_MEDIA * ATA_DMA_STRIDE - 1\n                 db 0\n'
             'ata_dma_test_data: db 258*512 dup 0\nata_dma_test_fail: db 0\n'
             'ata_dma_test_caps: dw 0\nata_test_pio_commands: dd 0\n'
             'ata_dma_test_lowmem db 0\nata_dma_test_commands dd 0'),
            ('drivers/block/ata-dma-pages.inc', '        call    pmm_alloc_page',
             '        cmp     byte [ata_dma_test_lowmem],0\n        jne     .done\n        call    pmm_alloc_page'),
            ('drivers/block/ata-dma.inc', 'ata_dma_command:\n',
             'ata_dma_command:\n        inc     dword [ata_dma_test_commands]\n'),
            ('drivers/block/ata-dma.inc', complete, '''.completed:
        cmp byte [ata_dma_test_fail],0
        jne .error
        mov dx,r12w'''),
            ('drivers/block/ata-dma.inc', 'ata_dma_area:', r'''
ata_dma_test:
        blk_enter
        cmp qword [ata_poll_hz],0
        je .failed
        cmp word [ata_dma_port],0
        je .failed
        cmp byte [ata_lba48],0
        jne .failed
        mov byte [ata_dma_test_lowmem],1
        mov dword [ata_dma_test_commands],0
        mov ecx,16
        lea rdx,[ata_dma_test_data]
        mov r8d,130
        call ata_read
        test eax,eax
        jnz .failed
        lea rdi,[ata_dma_test_data]
        mov al,1
        cld
.pattern:
        mov ecx,512
        repe scasb
        jne .failed
        inc al
        cmp al,131
        jb .pattern
        cmp dword [ata_dma_test_commands],3 ; 64+64+2 on allocation failure
        jne .failed
        mov byte [ata_dma_test_lowmem],0
        test word [ata_dma_test_caps],0x400
        jz .failed
        ; DMA and PIO must both encode 256+2 for LBA28 and use a
        ; single 258-sector command in EXT mode.
        mov r12d,1152
        mov r13d,2
        jmp .io_mode
.dma_done:
        mov byte [ata_lba48],0
        mov byte [ata_dma_test_fail],1
        lea rdi,[ata_dma_test_data]
        mov ecx,130*512
        mov al,0xa5
        rep stosb
        mov ecx,16
        lea rdx,[ata_dma_test_data]
        mov r8d,130
        call ata_read
        mov byte [ata_dma_test_fail],0
        cmp eax,BLK_EIO
        jne .failed
        cmp word [ata_dma_port],0
        jne .failed
        lea rdi,[ata_dma_test_data]
        mov ecx,130*512
        mov al,0xa5
        repe scasb
        jne .failed
        mov ecx,16
        lea rdx,[ata_dma_test_data]
        mov r8d,1
        call ata_read
        test eax,eax
        jnz .failed
        cmp byte [ata_dma_test_data],1
        jne .failed
        ; The scratch disk supports EXT but the forced 28-bit mode above
        ; must split 258 sectors into a zero count (256) and two more.
        test word [ata_dma_test_caps],0x400
        jz .failed
        mov r12d,384
        mov r13d,2
.io_mode:
        lea rdi,[ata_dma_test_data]
        mov al,1
        mov ebx,258
.fill:
        mov ecx,512
        rep stosb
        inc al
        dec ebx
        jnz .fill
        mov dword [ata_test_pio_commands],0
        mov dword [ata_dma_test_commands],0
        mov rcx,r12
        lea rdx,[ata_dma_test_data]
        mov r8d,258
        call ata_write
        test eax,eax
        jnz .failed
        mov eax,[ata_test_pio_commands]
        cmp word [ata_dma_port],0
        cmovne eax,[ata_dma_test_commands]
        cmp eax,r13d
        jne .failed
        lea rdi,[ata_dma_test_data]
        xor eax,eax
        mov ecx,258*512/8
        rep stosq
        mov dword [ata_test_pio_commands],0
        mov dword [ata_dma_test_commands],0
        mov rcx,r12
        lea rdx,[ata_dma_test_data]
        mov r8d,258
        call ata_read
        test eax,eax
        jnz .failed
        mov eax,[ata_test_pio_commands]
        cmp word [ata_dma_port],0
        cmovne eax,[ata_dma_test_commands]
        cmp eax,r13d
        jne .failed
        lea rdi,[ata_dma_test_data]
        mov al,1
        mov ebx,258
.verify:
        mov ecx,512
        repe scasb
        jne .failed
        inc al
        dec ebx
        jnz .verify
        cmp r13d,1
        jne .ext
        cmp r12d,1536
        jne .done
        cmp word [ata_dma_port],0
        je .failed
        jmp .dma_done
.ext:
        mov byte [ata_lba48],1
        add r12d,384
        dec r13d
        jmp .io_mode
.done:
        mov byte [ata_lba48],0
        lea rsi,[ata_dma_test_ok]
        call com1_puts
.failed:
        blk_leave
        ret
ata_dma_test_ok db 'K64-ATA-DMA-RECOVERY-OK',13,10,0

ata_dma_area:'''),
        ])
        art = work/'qemu'
        serial = art/'serial.log'
        drive = f'if=ide,index=1,media=disk,format=raw,file={disk}'
        with hw['machine'](art, fixture, memory=256, serial=f'file:{serial}', drives=(drive,)):
            hw['wait_frame'](art, 'boot',
                             lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
            report = serial.read_text()
            if 'K64-ATA-DMA-RECOVERY-OK' not in report:
                raise ValueError(f'LBA28 DMA, burst read or PIO recovery failed:\n{report}')
            ui = runpy.run_path(str(HERE/'demo-session.py'))['Desktop'](art)
            ui.click(32, 754)
            ui.click(100, 699)
            usb['keys'](art, *'hddinfo', 'ret')
            hw['text'](art, 'pio-after-error', 552, 414, 'PCI IDE (ATA PIO)', '142537', 'ffffff')
        pattern = b''.join(bytes([i & 255]) * 512 for i in range(1, 259))
        with disk.open('rb') as source:
            for start in (384, 768, 1152, 1536):
                source.seek((start - 1) * 512)
                assert source.read(260 * 512) == bytes(512) + pattern + bytes(512), start
    print('PASS: 130-sector low-memory DMA, failed scatter read preserves buffer, PIO recovery and 258-sector LBA28/48 DMA and PIO writes and reads')


def wait_slow_ide_desktop(art):
    # FOUNDATION precedes the desktop loop. With the IDE IOPS limit the
    # launcher can still be reading ESkin when the first clicks arrive.
    # Require a painted desktop and a quiet command trace before input.
    trace = art / 'qemu.log'
    wallpaper = (root / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = 4 * (200 * 1024 + 13)
    expected = wallpaper[offset:offset + 3][::-1]
    last_size = -1
    last_change = time.monotonic()

    def ready(frame):
        nonlocal last_size, last_change
        size = trace.stat().st_size
        now = time.monotonic()
        if size != last_size or hw['crop'](frame, 13, 200, 1, 1) != expected:
            last_size, last_change = size, now
            return False
        return size > 0 and now - last_change >= 0.5

    hw['wait_frame'](art, 'ide-desktop-ready', ready)


def check(directory, ahci, external, gpt=False, no_ncq=False, slow_ide=False):
    source = root / 'build/fs-v1/disk-desktop.img'
    with tempfile.TemporaryDirectory(prefix='kolibri-ide-') as work:
        work = Path(work)
        disk = work / 'ide.raw'
        # An MBR partition beyond the LBA28 limit forces an actual high-byte
        # register transfer. The gap is sparse on the host.
        lba = (1 << (32 if gpt else 28)) + 2048
        payload = source.read_bytes()
        sectors = len(payload) // 512
        with disk.open('wb') as output:
            mbr = bytearray(512)
            if gpt:
                struct.pack_into('<B3xB3xII', mbr, 446, 0, 0xee, 1, 0xffffffff)
                # A hybrid MBR offers the EFI FAT32 as a decoy. Neither a
                # valid nor a rejected GPT may mount this MBR entry.
                struct.pack_into('<B3xB3xII', mbr, 462, 0, 0x0c, 2048, sectors)
            else:
                struct.pack_into('<B3xB3xII', mbr, 446, 0, 0x0c, lba, sectors)
            mbr[510:512] = bytes.fromhex('55aa')
            output.write(mbr)
            output.seek(lba * 512)
            output.write(payload)
            if gpt:
                output.seek(2048 * 512)
                output.write(payload)
                _, backup_table = make_gpt(output, lba, sectors)
        blank = work / 'usb.raw'
        if external:
            with blank.open('wb') as f:
                f.truncate(4*1024*1024)
        if gpt:
            # EDK II can repair the table before ExitBootServices. Inject
            # corruption in the kernel buffer so the backup path is exercised.
            before = '        lea     rsi, [fs_gpt_entries]\n        mov     ecx, ebx'
            after = ('        lea     rsi, [fs_gpt_entries]\n'
                     '        cmp     rbp, 1\n'
                     '        jne     .fixture_crc\n'
                     '        xor     byte [rsi + 64], 0x80\n'
                     '.fixture_crc:\n        mov     ecx, ebx')
            recovery = hw['fixture_kernel'](work / 'fixture', directory,
                                            [('fs/gpt.inc', before, after)])
        if no_ncq:
            before = '        test    dword [rax],AHCI_CAP_NCQ'
            directory = hw['fixture_kernel'](work / 'no-ncq', directory, [
                ('drivers/block/ahci-hotplug.inc', before, '        jmp     .number'),
            ])
        ncq = ahci and not no_ncq
        ncq_events = ('execute_ncq_command_read', 'execute_ncq_command_write')
        ide_events = ('ide_bus_exec_cmd',) if not ahci else ()
        for index in (1, 3):
            art = work / f'ide{index}'
            serial = art / 'serial.log'
            drive = f'if=ide,index={index},media=disk,format=raw,file={disk}'
            devices = ()
            marker = 'K64-ATA-DISK-OK'
            if ahci:
                drive = f'if=none,id=data,format=raw,file={disk}'
                devices = ('ich9-ahci,id=sata', f'ide-hd,bus=sata.{index},drive=data')
                marker = 'K64-AHCI-DISK-OK'
            elif slow_ide:
                drive += ',iops_rd=100,iops_wr=4'
            drives = (drive,)
            if external:
                drives += (f'if=none,id=emptyusb,format=raw,file={blank}',)
                devices += ('qemu-xhci,id=xhci','usb-storage,bus=xhci.0,drive=emptyusb')
            boot_files = recovery if gpt and index == 3 else directory
            with hw['machine'](art,boot_files,source if external else None,memory=256,
                               serial=f'file:{serial}',drives=drives,devices=devices,
                               trace=ncq_events if ahci else ide_events):
                hw['wait_frame'](art,'boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
                if not external:
                    assert marker in serial.read_text()
                if not ncq:
                    log = hw['monitor'](art,'trace-event ide_dma_cb on')
                    assert 'unknown' not in log.lower(), log
                def filename(shortcut):
                    prefix = ('1','shift-semicolon') if external else ()
                    usb['keys'](art,shortcut,*prefix,'slash',*'idelba','dot',*'txt','ret')
                if slow_ide:
                    wait_slow_ide_desktop(art)
                usb['open_tinypad'](art)
                if index == 1:
                    usb['keys'](art,*'idepersist')
                    filename('f2')
                    usb['status'](art,'saved','Saved.')
                else:
                    filename('f3')
                    usb['contents'](art,'cold-read','idepersist')
            trace = (art/'qemu.log').read_text()
            operation = 'WRITE' if index == 1 else 'READ'
            if ncq:
                event = ncq_events[1] if index == 1 else ncq_events[0]
                transfers = re.findall(rf'{event}[^\n]*\[{index}\]\[tag:0\][^\n]*LBA (\d+)', trace)
                if not any(int(start) >= lba for start in transfers):
                    raise ValueError(f'AHCI {operation} above LBA28 did not use NCQ')
            else:
                if no_ncq and any(event in trace for event in ncq_events):
                    raise ValueError('AHCI used NCQ with controller support disabled')
                transfers = re.findall(r'sector_num=(\d+) n=(\d+) cmd=DMA '+operation, trace)
                if not any(int(start) >= lba for start, _ in transfers):
                    raise ValueError(f'{marker} {operation} above LBA28 did not use DMA')
        if gpt:
            damage_table(disk, 2)
            damage_table(disk, backup_table)
            rejected = work / 'corrupt'
            serial = rejected / 'serial.log'
            with hw['machine'](rejected, directory, None, memory=256, serial=f'file:{serial}',
                               drives=(drive,), devices=devices[:2]):
                limit = time.monotonic() + 30
                report = ''
                while time.monotonic() < limit:
                    if serial.exists():
                        report = serial.read_text()
                        if 'foundation: blk bring-up failed' in report:
                            break
                        if 'K64-FOUNDATION-OK' in report:
                            raise ValueError('corrupt GPT booted from the hybrid MBR')
                    time.sleep(.1)
                else:
                    raise ValueError(f'expected GPT rejection, got:\n{report}\n'
                                     + (rejected / 'qemu.log').read_text())
        with disk.open('rb') as image:
            assert image.read(512) == mbr
            if gpt:
                image.seek(2048 * 512)
                assert image.read(sectors * 512) == payload
            image.seek(lba * 512)
            assert fat32(image.read(sectors * 512)).read('/IDELBA.TXT').rstrip(b'\r\n') == b'idepersist'
        controller = ('AHCI NCQ' if ncq else 'AHCI DMA') if ahci else 'PCI IDE DMA'
        if slow_ide:
            controller += ' with throttled I/O'
        print('PASS', controller,
              'GPT FAT32 beyond LBA32, backup CRC recovery and hybrid rejection' if gpt
              else 'FAT32 beyond LBA28, write, flush and cold read')


def check_ebr(directory, ahci):
    payload = (root / 'build/fs-v1/disk-desktop.img').read_bytes()
    sectors = len(payload) // 512
    spacing = sectors + 8
    extended = 2048
    table_lbas = [extended + index * spacing for index in range(3)]
    end = extended + 3 * spacing

    def table(*records):
        block = bytearray(512)
        for index, (kind, start, length) in enumerate(records):
            struct.pack_into('<B3xB3xII', block, 446 + index * 16, 0, kind, start, length)
        block[510:] = b'\x55\xaa'
        return block

    records = (
        table((0x0f, extended, end - extended)),
        table((0x0c, 1, sectors), (0x05, spacing, end - table_lbas[1])),
        # The FAT volume is valid, but its declared partition covers
        # the next EBR. It must be skipped before consuming a drive letter.
        table((0x0b, 1, spacing), (0xc5, 2 * spacing, end - table_lbas[2])),
        # A backwards link reuses a previous EBR. Keep this volume and stop.
        table((0x0c, 1, sectors), (0xd5, spacing, end - table_lbas[1])),
    )
    with tempfile.TemporaryDirectory(prefix='k64-ebr-') as work:
        work = Path(work)
        disk = work / 'logical.raw'
        with disk.open('wb') as image:
            image.truncate(end * 512)
            image.write(records[0])
            for lba, record in zip(table_lbas, records[1:]):
                image.seek(lba * 512)
                image.write(record)
                image.write(payload)
        art = work / 'guest'
        serial = art / 'serial.log'
        if ahci:
            drives = (f'if=none,id=data,format=raw,file={disk}',)
            devices = ('ich9-ahci,id=sata', 'ide-hd,bus=sata.2,drive=data')
            marker = 'K64-AHCI-DISK-OK'
        else:
            drives = (f'if=ide,index=3,media=disk,format=raw,file={disk}',)
            devices = ()
            marker = 'K64-ATA-DISK-OK'
        with hw['machine'](art, directory, drives=drives, devices=devices,
                           serial=f'file:{serial}',
                           trace=() if ahci else ('ide_bus_exec_cmd', 'ide_dma_cb')):
            hw['wait_frame'](art, 'boot',
                             lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
            assert marker in serial.read_text()
            # The serial marker precedes desktop initialization on IDE.
            hw['wait_desktop'](art)
            # Do not couple partition persistence to the host's double-click
            # timing. The classic desktop test covers launching via the icon.
            usb['keys'](art, 'meta_l-r')
            prompt = hw['glyph_line']('Open a program', bytes.fromhex('ade8f4'),
                                      bytes.fromhex('182532'))
            hw['wait_frame'](art, 'run', lambda ppm: any(
                hw['crop'](ppm, x, y, 112, 16) == prompt
                for x, y in ((214, 252), (342, 372))))
            usb['keys'](art, *'tinypad', 'ret')
            def editor_text(name, x, y, value, fg='ade8f4', bg='182532', rows=16):
                expected = hw['glyph_line'](value, bytes.fromhex(fg), bytes.fromhex(bg))
                hw['wait_frame'](art, name, lambda ppm: any(
                    hw['crop'](ppm, x+dx, y+dy, len(value)*8, rows) == expected[:len(value)*24*rows]
                    for dx, dy in ((0, 0), (128, 120))))

            editor_text('tinypad', 204, 234, 'Untitled')
            for index, char in enumerate('ab'):
                usb['keys'](art, char, 'f4', str(index), 'shift-semicolon', 'slash',
                            *'logical', 'dot', *'txt', 'ret')
                editor_text(f'save-logical-{index}', 204, 499, 'Saved.')
            usb['keys'](art, 'f3', '0', 'shift-semicolon', 'slash', *'logical', 'dot', *'txt', 'ret')
            editor_text('read-first-logical', 206, 269, 'a', 'e9edf2', '263b4c', 14)
            usb['keys'](art, 'f3', '2', 'shift-semicolon', 'slash', *'readme', 'dot', *'txt', 'ret')
            editor_text('no-third-logical', 204, 499, 'Could not open as a text file (64 KiB maximum).')
        with disk.open('rb') as image:
            for lba, record in zip((0, *table_lbas), records):
                image.seek(lba * 512)
                assert image.read(512) == record
            for lba, expected in zip(table_lbas, (b'a', None, b'ab')):
                image.seek((lba + 1) * 512)
                data = image.read(len(payload))
                if expected is None:
                    assert data == payload, 'the overlapping logical partition was changed'
                else:
                    assert fat32(data).read('/LOGICAL.TXT').rstrip(b'\r\n') == expected
        print('PASS', 'AHCI' if ahci else 'PCI IDE',
              'EBR-only boot, logical FAT32 writes, overlap rejection and backwards link')


def check_multiple(directory, ahci_only=False):
    source = root / 'build/fs-v1/disk-desktop.img'
    data = source.read_bytes()
    with tempfile.TemporaryDirectory(prefix='k64-disks-') as work:
        work = Path(work)
        art = work / 'guest'
        serial = art / 'serial.log'
        disks = [work / f'{name}.raw' for name in ('sata', 'primary', 'secondary')]
        drives = []
        for index, disk in enumerate(disks):
            disk.write_bytes(data)
            drives.append(f'if=none,id=data{index},format=raw,file={disk}')
        if ahci_only:
            identities = ('SATA-FIRST', 'SATA-SECOND', 'SATA-OTHER-HBA')
            paths = ('sd0', 'sd1', 'sd2')
            devices = (
                'ich9-ahci,id=sata',
                f'ide-hd,bus=sata.0,drive=data0,serial={identities[0]}',
                f'ide-hd,bus=sata.4,drive=data1,serial={identities[1]}',
                'ich9-ahci,id=extra',
                f'ide-hd,bus=extra.2,drive=data2,serial={identities[2]}',
            )
        else:
            identities = ('SATA-FAT32', 'PRIMARY-FAT32', 'SECONDARY-FAT32')
            paths = ('sd0', 'hd1', 'hd3')
            devices = (
                'ich9-ahci,id=sata',
                f'ide-hd,bus=sata.0,drive=data0,serial={identities[0]}',
                f'ide-hd,bus=ide.0,unit=1,drive=data1,serial={identities[1]}',
                f'ide-hd,bus=ide.1,unit=1,drive=data2,serial={identities[2]}',
            )
        with hw['machine'](art, directory, source, memory=256, serial=f'file:{serial}',
                           drives=drives, devices=devices,
                           trace=() if ahci_only else ('ide_bus_exec_cmd', 'ide_dma_cb')):
            hw['wait_frame'](art, 'boot',
                             lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
            ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](art)
            ui.click(34, 92)
            ui.click(34, 92)
            hw['text'](art, 'tinypad', 204, 234, 'Untitled', 'ade8f4', '182532')
            for volume, (path, char) in enumerate(zip(paths, 'abc'), 1):
                usb['keys'](art, char, 'f4', 'slash', *path, 'slash', '1', 'slash',
                            *'multi', 'dot', *'txt', 'ret')
                usb['status'](art, f'saved-{volume}', 'Saved.')
            for volume in (3, 1, 2):
                usb['keys'](art, 'f3', str(volume), 'shift-semicolon', 'slash',
                            *'multi', 'dot', *'txt', 'ret')
                usb['contents'](art, f'read-{volume}', 'abc'[:volume])
            usb['keys'](art, 'esc')

            ui.click(32, 754)
            ui.click(100, 699)
            usb['keys'](art, *'hddinfo', 'ret')
            hw['text'](art, 'ram-disk', 552, 414, 'Firmware RAM disk (volatile)',
                       '142537', 'ffffff')
            for index, identity in enumerate(identities):
                usb['keys'](art, 'f6')
                hw['text'](art, f'identify-{index}', 552, 434, identity, '142537', 'ffffff')
            usb['keys'](art, 'f6')
            hw['text'](art, 'cycle-to-ram', 552, 414, 'Firmware RAM disk (volatile)',
                       '142537', 'ffffff')
            usb['keys'](art, 'esc')

            ui.click(854, 160)
            ui.click(854, 160)

            def shell_text(name, label):
                expected = hw['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
                hw['wait_frame'](art, name, lambda ppm: any(
                    hw['crop'](ppm, 204, 234 + 16 * row, len(label) * 8, 16) == expected
                    for row in range(17)))

            shell_text('shell', '0:/> ')
            usb['keys'](art, 'c', 'd', 'spc', '3', 'shift-semicolon', 'slash', 'ret')
            shell_text('other-volume', '3:/> ')
            usb['keys'](art, 'c', 'd', 'spc', 'slash', *paths[-1], 'ret')
            shell_text('device-directory', f'0:/{paths[-1]}> ')
            usb['keys'](art, 'l', 's', 'spc', 'minus', '1', 'ret')
            shell_text('device-partitions', '1/')
            usb['keys'](art, 'c', 'd', 'spc', '1', 'ret')
            shell_text('partition-root', f'0:/{paths[-1]}/1> ')

        for volume, disk in enumerate(disks, 1):
            content = fat32(disk.read_bytes()).read('/MULTI.TXT').rstrip(b'\r\n')
            if content != b'abc'[:volume]:
                raise ValueError(f'wrong disk contents at volume {volume}: {content!r}')
        topology = 'three SATA disks across two AHCI controllers' if ahci_only else 'one AHCI disk and two IDE disks'
        print(f'PASS: {topology}, writes via native device paths, partition listing and HDD Info')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    p.add_argument('--ebr', action='store_true', help='boot from logical FAT32 partitions')
    p.add_argument('--multiple', action='store_true', help='mount three data disks, using only AHCI with --ahci')
    p.add_argument('--ahci', action='store_true')
    p.add_argument('--no-ncq', action='store_true', help='mask AHCI controller NCQ support')
    p.add_argument('--external', action='store_true', help='boot from RAM and mount the disk beside a non-FAT32 USB drive')
    p.add_argument('--gpt', action='store_true', help='test GPT partitions and backup recovery')
    p.add_argument('--dma-recovery', action='store_true', help='test multi-sector LBA28 DMA and fault recovery')
    p.add_argument('--slow-ide', action='store_true', help='throttle the PCI IDE disk during write and cold read')
    args=p.parse_args()
    if args.gpt and not args.ahci:
        p.error('--gpt requires --ahci')
    if args.no_ncq and (not args.ahci or args.gpt or args.ebr or args.multiple or args.dma_recovery):
        p.error('--no-ncq requires the standard --ahci disk check')
    if args.slow_ide and (args.ahci or args.ebr or args.multiple or args.dma_recovery):
        p.error('--slow-ide requires the standard PCI IDE disk check')
    if args.dma_recovery:
        check_dma_recovery(args.bin_dir.resolve())
    elif args.ebr:
        check_ebr(args.bin_dir.resolve(), args.ahci)
    elif args.multiple:
        check_multiple(args.bin_dir.resolve(), args.ahci)
    else:
        check(args.bin_dir.resolve(),args.ahci,args.external,args.gpt,args.no_ncq,args.slow_ide)

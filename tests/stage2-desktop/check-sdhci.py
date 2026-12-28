#!/usr/bin/env python3
"""Exercise PCI SD card PIO and ADMA2 with FAT32 and raw multiblock I/O."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
usb = runpy.run_path(str(HERE / 'check-usb-storage.py'))
hardware = usb['hardware']
Fat32 = usb['volumes']['Fat32']
PARTITION = 2048
TRACE = ('sdhci_send_command', 'sdhci_adma_loop', 'sdhci_adma_transfer_completed')
QEMU_HOST_CAPS = 0x057834b4
CAP_ADMA2 = 1 << 19
CAP_HIGH_SPEED = 1 << 21
BURST_LBA = 16
BURST_SECTORS = 65


def check_hot_swap(art, bin_dir):
    art.mkdir()
    cards = []
    builder = usb['builder']
    for name, start, capacity in (('old', 2048, 64), ('new', 4096, 4096)):
        source = art / f'{name}.txt'
        source.write_bytes(name.encode() + b'!')
        payload, _ = builder['build_image'](34, {'/MARK.TXT': source}, include_roms=False,
                                            writable_paths=('/MARK.TXT',))
        header = bytearray(512)
        struct.pack_into('<B3xB3xII', header, 446, 0, 0x0c, start, len(payload) // 512)
        header[510:] = b'\x55\xaa'
        disk = art / f'{name}.img'
        with disk.open('wb') as output:
            output.write(header)
            output.seek(start * 512)
            output.write(payload)
            output.truncate(capacity * 1024 * 1024)
        cards.append(disk)

    probe = r'''
sdhci_swap_probe:
        ; Leave desktop descriptors visible to the actual poller. Schedule
        ; the probe only when no other owner is using the active table.
        cmp     byte [sdhci_swap_phase], 3
        jae     fs_sdhci_poll
        lea     rax, [fs_fd_table]
        mov     ecx, FS_MAX_FDS
.idle_fd:
        cmp     qword [rax + FS_FD_IN_USE], 0
        jne     fs_sdhci_poll
        add     rax, FS_FD_SIZE
        loop    .idle_fd
        fs_enter
        sub     rsp, (CPU_FRAME_SIZE + 15) and -16
        ; fs_fd_table is scratch space projected by the scheduler. Give
        ; the probe its own descriptor table across desktop iterations,
        ; just as a task would. Project it BEFORE polling so normal card
        ; retirement must invalidate the original descriptor itself.
        cld
        lea     rsi, [sdhci_swap_fds]
        lea     rdi, [fs_fd_table]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        rep     movsq
        call    fs_sdhci_poll
        movzx   ebx, byte [sdhci_swap_phase]
        cmp     ebx, 1
        je      .removed
        lea     rcx, [sdhci_swap_path]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .out
        mov     r12d, edx
        mov     ecx, edx
        lea     rdx, [sdhci_swap_buffer]
        mov     r8d, 4
        call    fs_read
        test    eax, eax
        jnz     .close
        cmp     edx, 4
        jne     .close
        test    ebx, ebx
        jnz     .replacement
        cmp     dword [sdhci_swap_buffer], 'old!'
        jne     .close
        mov     [sdhci_swap_fd], r12d
        lea     rsi, [sdhci_swap_old]
        jmp     .report
.removed:
        lea     rcx, [sdhci_swap_path]
        call    fs_path_volume
        cmp     eax, FS_ENOENT
        jne     .out
        call    .read_old_fd
        cmp     eax, FS_EIO
        jne     .out
        lea     rsi, [sdhci_swap_eject]
        jmp     .report
.replacement:
        cmp     dword [sdhci_swap_buffer], 'new!'
        jne     .close
        call    .read_old_fd
        cmp     eax, FS_EIO
        jne     .close
        lea     rcx, [rsp + 32]
        mov     rax, (1 shl MUTATE_CHECK_MEDIA_BIT) or 2
        mov     [rcx + CPU_FRAME_RDI], rax
        mov     rax, [fs_media_generation]
        dec     rax
        mov     [rcx + CPU_FRAME_R8], rax
        call    fsys_h_mutate
        cmp     eax, FS_EIO
        jne     .close
        mov     ecx, [sdhci_swap_fd]
        call    fs_close
        mov     ecx, r12d
        call    fs_close
        lea     rsi, [sdhci_swap_new]
.report:
        inc     byte [sdhci_swap_phase]
        call    com1_puts
        jmp     .out
.close:
        mov     ecx, r12d
        call    fs_close
.out:
        cld
        lea     rsi, [fs_fd_table]
        lea     rdi, [sdhci_swap_fds]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        rep     movsq
        lea     rdi, [fs_fd_table]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        xor     eax, eax
        rep     stosq
        add     rsp, (CPU_FRAME_SIZE + 15) and -16
        fs_leave
        ret
.read_old_fd:
        mov     ecx, [sdhci_swap_fd]
        lea     rdx, [sdhci_swap_buffer]
        mov     r8d, 1
        jmp     fs_read
sdhci_swap_path  db '1:/MARK.TXT',0
sdhci_swap_old   db 'K64-SD-FIRST-OK',13,10,0
sdhci_swap_eject db 'K64-SD-EJECT-OK',13,10,0
sdhci_swap_new   db 'K64-SD-REPLACEMENT-OK',13,10,0
'''
    entry = '        call    fs_sdhci_poll'
    fixture = hardware['fixture_kernel'](art / 'fixture', bin_dir, [
        ('desktop/desktop.inc', entry, '        call    sdhci_swap_probe'),
        ('fs/sdcard.inc', 'fs_sdhci_poll:', probe + '\nfs_sdhci_poll:'),
        ('fs/data.inc', 'fs_volume_publish_count: dd 0',
         'fs_volume_publish_count: dd 0\nsdhci_swap_fd dd -1\n'
         'sdhci_swap_fds db FS_MAX_FDS * FS_FD_SIZE dup 0\n'
         'sdhci_swap_phase db 0\nsdhci_swap_buffer db 4 dup 0'),
    ])
    case = art / 'vm'
    serial = case / 'serial.log'
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    devices = ('sdhci-pci,id=sdhost', 'sd-card,bus=sd-bus,drive=sddata,id=sdcard')

    def wait(marker):
        hardware['wait_frame'](case, marker, lambda _: serial.exists() and
                               marker in serial.read_text())

    with hardware['machine'](case, fixture, ramdisk, memory=256, serial=f'file:{serial}',
                             drives=('if=none,id=sddata',), devices=devices):
        wait('K64-FOUNDATION-OK')
        monitor = hardware['monitor']
        monitor(case, f'change sddata {cards[0]} raw')
        wait('K64-SD-FIRST-OK')
        monitor(case, 'eject sddata')
        wait('K64-SD-EJECT-OK')
        monitor(case, f'change sddata {cards[1]} raw')
        wait('K64-SD-REPLACEMENT-OK')

        ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](case)
        ui.launch_files()
        ui.move(925, 565)
        hardware['text'](case, 'files-root', 204, 232, '0:/', 'ade8f4', '182532')
        ui.key('f6')
        hardware['text'](case, 'files-card', 204, 232, '1:/', 'ade8f4', '182532')
        ui.key('delete')
        hardware['text'](case, 'files-delete-prompt', 204, 268,
                         'Delete the selected file?', 'ade8f4', '182532')
        monitor(case, 'eject sddata')
        hardware['text'](case, 'files-returned-to-root', 204, 232, '0:/', 'ade8f4', '182532')
        hardware['text'](case, 'files-hides-ejected-card', 308, 248, '  ', 'acbccd', '182532')
        monitor(case, f'change sddata {cards[0]} raw')
        hardware['text'](case, 'files-shows-inserted-card', 308, 248, '1:', 'acbccd', '182532')
        ui.click(312, 252)
        ui.move(925, 565)
        hardware['text'](case, 'files-opens-replacement', 204, 232, '1:/', 'ade8f4', '182532')
        hardware['text'](case, 'replacement-file-preserved', 268, 265,
                         'MARK.TXT', 'e9edf2', '304b65')
    print('PASS: boot with empty slot, insert SDSC, eject, replace with SDHC at the same volume number, stale fd rejected')
    print('PASS: Files updates the available volumes, cancels the delete prompt, and browses the replacement card')


def build_burst_fixture(art, bin_dir):
    # The isolated boot verifies a request that crosses the driver's chunk
    # limit. Its scratch sectors are outside the FAT32 partition.
    marker = 'sdhci_read:'
    verifier = f'''
sdhci_test_burst:
        blk_enter
        mov     rax, [sdhci_host]
        movzx   ecx, byte [rax + 0x28]
        and     ecx, SDHCI_CTRL_4BIT or SDHCI_CTRL_HIGH_SPEED
        cmp     ecx, SDHCI_CTRL_4BIT or SDHCI_CTRL_HIGH_SPEED
        jne     .out
        test    word [rax + 0x2c], 0xffc0 ; 50 MHz source undivided
        jnz     .out
        lea     rdi, [sdhci_test_data]
        mov     al, 1
        cld
.fill:
        mov     ecx, 512
        rep     stosb
        inc     al
        cmp     al, {BURST_SECTORS + 1}
        jb      .fill
        mov     ecx, {BURST_LBA}
        lea     rdx, [sdhci_test_data]
        mov     r8d, {BURST_SECTORS}
        call    blk_write
        test    eax, eax
        jnz     .out
        lea     rdi, [sdhci_test_data]
        xor     eax, eax
        mov     ecx, {BURST_SECTORS} * 512 / 8
        rep     stosq
        mov     ecx, {BURST_LBA}
        lea     rdx, [sdhci_test_data]
        mov     r8d, {BURST_SECTORS}
        call    blk_read
        test    eax, eax
        jnz     .out
        lea     rdi, [sdhci_test_data]
        mov     al, 1
.compare:
        mov     ecx, 512
        repe    scasb
        jne     .out
        inc     al
        cmp     al, {BURST_SECTORS + 1}
        jb      .compare
        lea     rsi, [sdhci_test_ok]
        call    com1_puts
.out:
        blk_leave
        ret
sdhci_test_ok db 'K64-SDHCI-BURST-OK',13,10,0
{marker}'''
    anchor = '        k64_report kmsg_sdhci_disk_ok, .fail'
    return hardware['fixture_kernel'](art, bin_dir, [
        ('core/foundation.inc', anchor, anchor + '\n        call    sdhci_test_burst'),
        ('drivers/block/sdhci.inc', marker, verifier),
        ('drivers/block/sdhci-state.inc', 'sdhci_adma_end:',
         f'sdhci_adma_end:\nsdhci_test_data: db {BURST_SECTORS} * 512 dup 0'),
    ])


def check_case(art, bin_dir, high_capacity):
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    volume = ramdisk.read_bytes()
    disk = art / 'sd.img'
    header = bytearray(512)
    struct.pack_into('<B3xB3xII', header, 446, 0, 0x0c, PARTITION, len(volume) // 512)
    header[510:] = b'\x55\xaa'
    with disk.open('wb') as target:
        target.write(header)
        target.seek(PARTITION * 512)
        target.write(volume)
        # QEMU expects power-of-two media. Include the MBR gap and keep
        # the whole FAT32 partition when the desktop grows past 64 MiB.
        capacity = 4096 * 1024 * 1024 if high_capacity else 1 << (target.tell() - 1).bit_length()
        assert target.tell() <= capacity and (high_capacity or capacity <= 2**31)
        target.truncate(capacity)

    def boot(case, boot_bin=bin_dir):
        serial = case / 'serial.log'
        drive = f'if=none,id=sddata,format=raw,file={disk}'
        if high_capacity:
            caps = (QEMU_HOST_CAPS & ~0xff00) | (50 << 8)
        else:
            caps = QEMU_HOST_CAPS & ~(CAP_ADMA2 | CAP_HIGH_SPEED)
        host = f'sdhci-pci,id=sdhost,capareg={caps}'
        devices = (host, 'sd-card,bus=sd-bus,drive=sddata')
        return hardware['machine'](case, boot_bin, None if high_capacity else ramdisk, memory=256,
                                   serial=f'file:{serial}', drives=(drive,), devices=devices,
                                   trace=TRACE)

    def ready(case):
        serial = case / 'serial.log'
        try:
            hardware['wait_frame'](case, 'desktop', lambda _: serial.exists() and
                                   'K64-FOUNDATION-OK' in serial.read_text())
        except ValueError as error:
            raise ValueError(f'{error}\n{(case / "qemu.log").read_text()}\n{serial.read_text()}') from error
        if high_capacity:
            assert 'K64-SDHCI-DISK-OK' in serial.read_text()

    def filename(case, shortcut):
        prefix = () if high_capacity else ('1', 'shift-semicolon')
        usb['keys'](case, shortcut, *prefix, 'slash', *'sdtest', 'dot', *'txt', 'ret')

    sentinel = 'sdhcrecord' if high_capacity else 'sdscpersist'
    first = art / 'write'
    with boot(first):
        ready(first)
        usb['open_tinypad'](first)
        usb['keys'](first, *sentinel)
        filename(first, 'f2')
        usb['status'](first, 'saved-on-sd', 'Saved.')

    second = art / 'cold'
    with boot(second):
        ready(second)
        usb['open_tinypad'](second)
        filename(second, 'f3')
        usb['contents'](second, 'cold-sd-read', sentinel)

    first_trace = (first / 'qemu.log').read_text()
    assert 'CMD24 ' in first_trace
    assert 'CMD51 ARG[0x00000000]' in first_trace
    assert 'CMD06 ARG[0x00000002]' in first_trace
    if high_capacity:
        assert 'CMD06 ARG[0x00fffff1]' in first_trace
        assert 'CMD06 ARG[0x80fffff1]' in first_trace
        assert 'sdhci_adma_transfer_completed' in first_trace
        fixture = build_burst_fixture(art / 'burst-fixture', bin_dir)
        third = art / 'burst'
        with boot(third, fixture):
            ready(third)
            assert 'K64-SDHCI-BURST-OK' in (third / 'serial.log').read_text()
        burst_trace = (third / 'qemu.log').read_text()
        for command in (18, 25):
            assert f'CMD{command} ARG[0x{BURST_LBA:08x}]' in burst_trace
        assert burst_trace.count('len=32768, attr=0x23') >= 2
    else:
        assert 'sdhci_adma_loop' not in first_trace
        assert 'CMD06 ARG[0x80fffff1]' not in first_trace
        # QEMU's SD card refuses a read-only backend. Simulate a card whose
        # returned CSD advertises write protection at the decode boundary.
        before = '        test    byte [rdi + SDHCI_RESPONSE], 0x30 ; CSD permanent or temporary write protect'
        bus_switch = '        or      byte [rdi + 0x28], SDHCI_CTRL_4BIT'
        readonly = hardware['fixture_kernel'](art / 'fixture', bin_dir, [
            ('drivers/block/sdhci.inc', before, '        mov     al, [rdi + SDHCI_RESPONSE]\n'
             '        or      al, 0x20\n'
             '        test    al, 0x30'),
            # Fail after the card accepts ACMD6, before the host switches.
            ('drivers/block/sdhci.inc', bus_switch, '        jmp     .retry'),
        ])
        third = art / 'readonly'
        with boot(third, readonly):
            ready(third)
            usb['open_tinypad'](third)
            filename(third, 'f3')
            usb['contents'](third, 'protected-sd-read', sentinel)
            usb['keys'](third, 'shift-x', 'f2')
            usb['status'](third, 'sd-write-protected', 'Could not save.')
        fallback_trace = (third / 'qemu.log').read_text()
        _, switch, restart = fallback_trace.rpartition('CMD06 ARG[0x00000002]')
        assert switch and 'CMD00 ARG[0x00000000]' in restart
        assert 'CMD51 ARG[0x00000000]' not in restart

    with disk.open('rb') as output:
        assert output.read(512) == header
        if high_capacity:
            output.seek(BURST_LBA * 512)
            for value in range(1, BURST_SECTORS + 1):
                assert output.read(512) == bytes([value]) * 512
        output.seek(PARTITION * 512)
        assert Fat32(output.read(len(volume))).read('/SDTEST.TXT').rstrip(b'\r\n') == sentinel.encode('ascii')
    kind = ('SDHC four-bit high speed at 50 MHz and ADMA2 65-sector read/write' if high_capacity
            else 'SDSC PIO data volume, one-bit recovery and write protection')
    print(f'PASS: {kind}, FAT32 write and cold read')


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-sdhci-', dir='/tmp') as directory:
        work = Path(directory)
        with ThreadPoolExecutor(max_workers=2) as pool:
            tasks = []
            for name, high_capacity in (('sdsc', False), ('sdhc', True)):
                case = work / name
                case.mkdir()
                tasks.append(pool.submit(check_case, case, bin_dir, high_capacity))
            tasks.append(pool.submit(check_hot_swap, work / 'swap', bin_dir))
            for task in tasks:
                task.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.bin_dir.resolve())

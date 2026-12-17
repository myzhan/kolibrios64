#!/usr/bin/env python3
"""Verify IDE and SATA format-0 TOC reads, then scripted CD-DA packets."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def packets():
    script = bytearray()

    def packet(cdb, data=b''):
        script.extend(bytes(cdb).ljust(16, b'\0') + struct.pack('<I', len(data)) + data)

    def read(data):
        packet([0x43, 2, 0, 0, 0, 0, 0, len(data) >> 8, len(data) & 255], data)

    def toc(data, header=None):
        read(header or data[:4])
        read(data)

    mixed = bytes.fromhex('00 1a 03 04  00 10 03 00 00 00 3b 4a'
                          '00 14 04 00 00 02 00 00  00 10 aa 00 00 03 00 00')
    for _ in range(6):
        toc(mixed)
    packet([0x47, 0, 0, 1, 1, 0, 2, 0, 0])
    packet([0x4b])
    packet([0x4b] + [0]*7 + [1])
    packet([0x4e])
    # Impossible first, last and length. No second transfer allowed.
    for header in ('00 1a 00 01', '00 1a 63 64', '00 12 03 04'):
        read(bytes.fromhex(header))
    # Changed header, absent position, bad MSF, duplicate track, decreasing address,
    # missing lead-out. The caller must see no partially decoded records.
    for pos, byte in ((3, 5), (5, 0x20), (11, 75), (14, 3), (17, 0), (22, 5)):
        altered = bytearray(mixed)
        altered[pos] = byte
        toc(altered, mixed[:4])
    maximum = struct.pack('>HBB', 802, 1, 99)
    maximum += b''.join(bytes((0, 16, i if i < 100 else 170, 0, 0, i, 0, 0))
                        for i in range(1, 101))
    toc(maximum)
    return script


def fixture(art, bin_dir):
    # Pass the first two complete TOC reads to the real IDE and AHCI
    # transports. Then demand an exact match for every 16-byte CDB,
    # transfer length and direction before delivering the next response.
    model = """
audio_fixture:
        cmp     dword [audio_real],0
        je      .script
        dec     dword [audio_real]
        jmp     qword [ata_packet_exec]
.script:
        push    rsi
        push    rdi
        mov     rsi,[audio_cursor]
        lea     rax,[audio_end]
        cmp     rsi,rax
        jae     .bad
        mov     rdi,rcx
        mov     ecx,2
        repe cmpsq
        jne     .bad
        lodsd
        cmp     eax,r8d
        jne     .bad
        test    eax,eax
        jz      .control
        lea     rdi,[atapi_payload]
        cmp     rdi,rdx
        jne     .bad
        mov     ecx,eax
        rep movsb
        jmp     .ok
.control:
        test    rdx,rdx
        jnz     .bad
.ok:
        mov     [audio_cursor],rsi
        xor     eax,eax
        jmp     .out
.bad:
        mov     eax,BLK_EIO
.out:
        pop     rdi
        pop     rsi
        ret
audio_script:
"""
    data = packets()
    model += ''.join('        db ' + ','.join(map(str, data[i:i+32])) + '\n'
                     for i in range(0, len(data), 32)) + 'audio_end:\n'
    anchor = 'atapi_payload: db ATAPI_BLOCK_BYTES dup 0'
    return HW['fixture_kernel'](art, bin_dir, [
        ('drivers/block/atapi-audio.inc', '        call    qword [ata_packet_exec]',
         '        call    audio_fixture'),
        ('drivers/block/atapi.inc', "include 'atapi-audio.inc'", "include 'atapi-audio.inc'\n" + model),
        ('drivers/block/ata-pio-state.inc', anchor,
         anchor + '\naudio_cursor dq audio_script\naudio_real dd 4'),
    ])


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'cd-audio-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    kernel = fixture(work, bin_dir)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    iso = work / 'data.iso'
    iso.write_bytes(runpy.run_path(str(HERE / 'check-virtdisk.py'))['make_iso']())
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def done(_):
        try:
            data = FAT['Fat32'](disk.read_bytes()).read('/STATUS.BIN')
        except FAT['Fat32Error']:
            return False
        stage, result = struct.unpack('<cq', data)
        if stage != b'P':
            raise ValueError(f'CD audio probe failed at {stage!r}, RAX={result}')
        return True

    drives = [f'if=none,id=desktop,format=raw,file={disk}']
    drives += [f'if=none,id={name},file={iso},format=raw,media=cdrom,readonly=on'
               for name in ('idecd', 'satacd')]
    with HW['machine'](guest, kernel, serial=f'file:{serial}', cpus=2, drives=drives,
                       devices=('virtio-blk-pci,drive=desktop', 'ich9-ahci,id=cds',
                                'ide-cd,drive=idecd,bus=ide.1,unit=0',
                                'ide-cd,drive=satacd,bus=cds.0')):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'audio', done)
    print('PASS IDE/SATA TOC, mixed audio/data tracks, playback CDBs, malformed and full TOCs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cdda.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())

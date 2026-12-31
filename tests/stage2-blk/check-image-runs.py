#!/usr/bin/env python3
"""Exercise the raw image and boot RAM disk drivers on host memory."""
import argparse
import ctypes
import mmap
import os
from pathlib import Path
import platform
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FORK = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()

# All executable code is on the first page. Data and the simulated three-level
# map are separate. No backing file, PCI access or filesystem service is used.
PROBE = """
org 0x100400000
dd invoke-$$, fixture-$$, image_disks-$$, image_ro, IMAGE_MEDIUM_FIRST
dd ram_init-$$, ram_io-$$, ram_span-$$, blk_ramdisk_generation-$$, BLK_RAMDISK_SPLIT_BYTES
ram_init:
        mov rcx,rdi
        jmp blk_ramdisk_init
ram_io:
        mov r8,rsi
        test ecx,ecx
        mov rcx,rdi
        jnz blk_ramdisk_write
        jmp blk_ramdisk_read
ram_span:
        mov rcx,rdi
        mov r8,rsi
        sub rsp,40
        call blk_ramdisk_span
        add rsp,40
        mov [rdx],r10
        ret
invoke:
        ; SysV (lba, count, buffer, writing) -> kernel (lba, buffer, count).
        mov r8,rsi
        test ecx,ecx
        mov rcx,rdi
        jnz blk_image_write
        jmp blk_image_read

blk_select_medium:
        mov [blk_active_medium],ecx
        ret
blk_read:
        xor r9d,r9d
        jmp record
blk_write:
        mov r9d,1
record:
        cmp dword [blk_active_medium],3
        jne unexpected
        mov eax,[requests]
        cmp eax,16
        jae unexpected
        shl eax,5
        lea r10,[log]
        add r10,rax
        mov [r10],rcx
        mov [r10+8],r8
        mov [r10+16],rdx
        mov [r10+24],r9
        inc dword [requests]
        mov eax,[requests]
        cmp eax,[fail_at]
        je .failed
        xor eax,eax
        ret
.failed:
        mov eax,BLK_EIO
        ret
pmm_alloc_page:
pmm_free_page:
unexpected:
        mov eax,-99
        ret
"""

DATA = """
align 4096
fixture:
blk_capacity dq 0
blk_active_medium dd IMAGE_MEDIUM_FIRST
requests dd 0
fail_at dd 0
fs_volume_failed db 8 dup 0
align 8
log dq 16*4 dup 0
blk_ready dq 0
blk_backend dq 0
blk_write_backend dq 0
blk_ramdisk_base dq 0
blk_ramdisk_tail dq 7 dup 0
blk_ramdisk_bytes dq 0
blk_ramdisk_generation dq 0
"""


def source():
    data = (ROOT / 'kernel/blk/data.inc').read_text()
    constants = data[data.index('BLK_MAX_MEDIA ='):data.index('end if', data.index('BLK_MAX_MEDIA ='))]
    records = data[data.index('virtual at 0\n        image_map'):data.index('end if', data.index('image_disks:'))]
    return '\n'.join(((ROOT / 'kernel/blk/api.inc').read_text(), 'FS_PATH_MAX = 4096', constants, PROBE,
                      (ROOT / 'kernel/drivers/block/image.inc').read_text(),
                      (ROOT / 'kernel/drivers/block/ramdisk.inc').read_text(), DATA, records))


def ramdisk_probe(mem, base):
    init, io, span, generation, split = struct.unpack_from('<5I', mem, 20)
    u64, ptr = ctypes.c_uint64, ctypes.c_void_p
    initialize = ctypes.CFUNCTYPE(ctypes.c_int, ptr)(base + init)
    transfer = ctypes.CFUNCTYPE(ctypes.c_int, u64, u64, ptr, ctypes.c_int)(base + io)
    resolve = ctypes.CFUNCTYPE(ptr, u64, u64, ptr)(base + span)
    # Only touch the final two sectors of the head and first two of the
    # tail. Put guard bytes in the gap to catch an unsplit write.
    storage = ctypes.create_string_buffer(4096)
    head_end = ctypes.addressof(storage) + 1024
    boot = (u64 * 26)()
    boot[128//8] = head_end - split
    boot[136//8] = split + 1024
    buf = ctypes.create_string_buffer(2048)
    lba = split // 512
    for gap in (2048, 0):
        boot[152//8] = head_end + gap if gap else 0
        assert initialize(boot) == 0
        storage.raw = b'!' * 4096
        buf.raw = b'A'*512 + b'B'*512 + b'C'*512 + b'D'*512
        before = struct.unpack_from('<Q', mem, generation)[0]
        assert transfer(lba-2, 4, buf, 1) == 0
        assert storage.raw[:1024+gap+1024] == buf.raw[:1024] + b'!'*gap + buf.raw[1024:]
        expected = buf.raw
        for first, count in ((-2, 2), (-1, 2), (0, 2), (1, 1)):
            assert transfer(lba+first, count, buf, 0) == 0
            pos = (2+first)*512
            assert buf.raw[:count*512] == expected[pos:pos+count*512]
        assert transfer(lba+1, 2, buf, 1) == -10
        assert transfer(lba, 0, buf, 1) == -1
        assert struct.unpack_from('<Q', mem, generation)[0] == before+1
        # RDSAVE may request a byte range straddling the allocation cut.
        n = u64()
        assert resolve(split-3, 17, ctypes.byref(n)) == head_end-3
        assert n.value == (3 if gap else 17)
        assert resolve(split+1, 13, ctypes.byref(n)) == head_end+gap+1 and n.value == 13
    # Seven physically reversed allocations with guard bytes. Stream from
    # the end of the head to the second tail, then touch all six tail cuts.
    for chunk in (4 << 20, 8 << 20, 16 << 20):
        backing = ctypes.create_string_buffer(7 * (chunk + 1024))
        tails = [ctypes.addressof(backing) + i*(chunk+1024) for i in reversed(range(7))]
        boot[136//8] = split + 7*chunk
        boot[152//8:] = tails
        assert initialize(boot) == 0
        boot[152//8:] = [0]*7  # The driver must own its copy of the table.
        stream = ctypes.create_string_buffer(chunk+1024)
        stream.raw = b'H'*512 + b'X'*chunk + b'Y'*512
        before = struct.unpack_from('<Q', mem, generation)[0]
        assert transfer(lba-1, len(stream)//512, stream, 1) == 0
        assert struct.unpack_from('<Q', mem, generation)[0] == before+1
        assert ctypes.string_at(head_end-512, 512) == b'H'*512
        assert ctypes.string_at(tails[0], chunk) == b'X'*chunk
        assert ctypes.string_at(tails[1], 512) == b'Y'*512
        for i in range(1,7):
            cut = split + i*chunk
            buf.raw = bytes([i])*512 + bytes([i+1])*512 + bytes(1024)
            assert transfer(cut//512-1, 2, buf, 1) == 0
            assert ctypes.string_at(tails[i-1]+chunk-512, 512) == buf.raw[:512]
            assert ctypes.string_at(tails[i], 512) == buf.raw[512:1024]
            assert ctypes.string_at(tails[i-1]+chunk, 1024) == bytes(1024)
            assert resolve(cut-5, 20, ctypes.byref(n)) == tails[i-1]+chunk-5 and n.value == 5
            assert resolve(cut, 15, ctypes.byref(n)) == tails[i] and n.value == 15
            expected = buf.raw
            buf.raw = bytes(2048)
            assert transfer(cut//512-1, 2, buf, 0) == 0
            assert buf.raw == expected
    print('PASS RAM disk contiguous and 4/8/16 MiB seven-chunk reads, writes, generation and export spans')


def probe(path):
    image = path.read_bytes()
    entry, state, descriptor, ro, medium = struct.unpack_from('<5I', image)
    assert entry < state == 4096
    mem = mmap.mmap(-1, len(image), flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                    prot=mmap.PROT_READ | mmap.PROT_WRITE)
    mem[:] = image
    base = ctypes.addressof(ctypes.c_char.from_buffer(mem))
    libc = ctypes.CDLL(None, use_errno=True)
    if libc.mprotect(ctypes.c_void_p(base), state, mmap.PROT_READ | mmap.PROT_EXEC):
        raise OSError(ctypes.get_errno(), 'mprotect image driver')
    invoke = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_uint64, ctypes.c_uint64,
                              ctypes.c_void_p, ctypes.c_int)(base + entry)
    Page = ctypes.c_uint64 * 512
    root, mid0, mid1, first, second = (Page() for _ in range(5))
    root[0], root[1] = ctypes.addressof(mid0), ctypes.addressof(mid1)
    mid0[511], mid1[0] = ctypes.addressof(first), ctypes.addressof(second)
    # Start just before both a leaf and a middle-page boundary. Split
    # physical runs after cluster 512 and again after 514 in this slice.
    spc = 8
    start = (512*512 - 2) * spc
    high = (1 << 32) - 8
    first[510], first[511] = high, high + 8
    second[0], second[1], second[2], second[3] = high + 16, 80, 88, 400
    struct.pack_into('<4Q', mem, descriptor, ctypes.addressof(root), spc, 2, 3)
    capacity = start + 45
    struct.pack_into('<Q', mem, state, capacity)
    buffer = ctypes.create_string_buffer(520*512)
    buf = ctypes.addressof(buffer)

    def run(lba, count, expected, write=False, fail=0, status=0):
        struct.pack_into('<II', mem, state+12, 0, fail)
        result = invoke(lba, count, buf, write)
        selected, n = struct.unpack_from('<II', mem, state+8)
        assert result == status and selected == medium, (result, selected)
        actual = [struct.unpack_from('<4Q', mem, state+32+32*i) for i in range(n)]
        cursor, wanted = buf, []
        for sector, length in expected:
            wanted.append((sector, length, cursor, int(write)))
            cursor += length*512
        assert actual == wanted, (actual, wanted)

    runs = [(high+3, 21), (80, 16), (400, 5)]
    for write in (False, True):
        run(start, 0, [], write, status=-1)
        run(start+3, 42, runs, write)
        run(start+5, 12, [(high+5, 12)], write)
        run(start+23, 2, [(high+23, 1), (80, 1)], write)
        run(capacity-1, 2, [], write, status=-10)
        run((1<<64)-1, 2, [], write, status=-10)
    mem[descriptor+ro] = 1
    run(start, 1, [], True, status=-5)
    mem[descriptor+ro] = 0
    # One sector per cluster is common on small FAT32 volumes. Even a
    # 512-cluster sequential request should reach the backend in one call.
    struct.pack_into('<Q', mem, descriptor+8, 1)
    for i in range(512):
        second[i] = 5000+i
    for write in (False, True):
        run(512*512, 512, [(5000,512)], write)
    struct.pack_into('<Q', mem, descriptor+8, spc)
    second[0], second[1], second[2], second[3] = high + 16, 80, 88, 400
    mid1[0] = 0
    run(start, 16, [(high,16)])  # no lookahead beyond request
    run(start, 17, [], True, status=-9)
    mid1[0] = ctypes.addressof(second)
    second[0] = 0
    run(start, 17, [], status=-9)
    second[0] = high+16
    run(start+3, 42, runs[:2], fail=2, status=-9)
    assert mem[state+22] == 0
    run(start+3, 42, runs[:2], True, fail=2, status=-9)
    assert mem[state+22] == 1
    run(start, 1, [], True, status=-9)
    run(start, 1, [(high,1)])
    ramdisk_probe(mem, base)
    mem.close()
    print('PASS image extents across map pages, fragmented I/O, bounds, write protection and errors')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('assembler', type=Path, nargs='?',
                    default=os.environ.get('FASMG', FORK / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    args = ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-image-probe.') as tmp:
        src, binary = Path(tmp) / 'probe.asm', Path(tmp) / 'probe.bin'
        src.write_text(source())
        subprocess.run([args.assembler.resolve(), "-iInclude 'fasm2.inc'", src, binary],
                       env={**os.environ, 'INCLUDE': str(FORK / 'include')}, check=True)
        if platform.machine() == 'x86_64':
            probe(binary)
        elif platform.system() == 'Darwin':
            subprocess.run(['arch', '-x86_64', '/usr/bin/python3', '-c',
                            'import runpy,sys,pathlib; runpy.run_path(sys.argv[1])["probe"](pathlib.Path(sys.argv[2]))',
                            __file__, binary], check=True)
        else:
            raise RuntimeError('requires x86-64 or Rosetta')

#!/usr/bin/env python3
"""Run the native KFar/Unz ZIP assembly against a host file-service fixture."""
import argparse
import ctypes as c
from io import BytesIO
import mmap
from pathlib import Path
import platform
import struct
import subprocess
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[2]
ASM = """
use64
org 0x100400000
SYS_SYSTEM=13
SYSTEM_HEAP_RESIZE=57
MUTATE_CHECK_MEDIA_BIT=32
KFAR_ZIP_HOST=1
dd far_zip_open-$$, far_zip_extract-$$, far_zip_close-$$, zip_bss-$$, finish-$$

; Preserve the native syscall arguments around a SysV callback.
zip_fixture:
        push rbp
        push rdi
        push rsi
        push rdx
        push r8
        push r9
        push r10
        mov rbp,rsp
        and rsp,-16
        mov rcx,rdx
        mov rdx,rsi
        mov rsi,rdi
        mov edi,eax
        call [service]
        mov rsp,rbp
        pop r10
        pop r9
        pop r8
        pop rdx
        pop rsi
        pop rdi
        pop rbp
        ret

far_zip_space:
        cmp edi,2048*8232
        ja zip_error
        mov rax,[table]
        ret

include 'user/kfar/archive-data.inc'
include 'user/kfar/archive.inc'
align 4096
zip_bss:
virtual at zip_bss
service rq 1
table rq 1
zip_storage
finish:
end virtual
"""


class Files:
    def __init__(self):
        self.paths = {b'0:/dest': None}
        self.pending = None
        self.fail = False
        self.generation = 42
        self.error = None
        self.fd = False

    def syscall(self, op, a, b, size, generation):
        try:
            if op == 4:
                assert not self.fd and c.string_at(a) == b'0:/file.zip'
                self.fd = True
                return 7
            if op in (5, 6, 7):
                assert self.fd and a == 7
                if op == 6:
                    self.fd = False
                    return 0
                if op == 7:
                    self.pos = len(self.archive) if size == 2 else b
                    return self.pos
                data = self.archive[self.pos:self.pos+size]
                self.pos += len(data)
                c.memmove(b, data, len(data))
                return len(data)
            if op == 8:
                path = c.string_at(a)
                if path not in self.paths:
                    return -3
                c.c_ubyte.from_address(b + 8).value = 16 if self.paths[path] is None else 0
                return 0
            assert op == 11
            if a == 9:
                self.pending = None
                return 0
            assert a & (1 << 32)
            if generation != self.generation:
                return -1
            action = a & 0xffffffff
            if action in (1, 6):
                path = c.string_at(b)
                assert path.startswith(b'0:/dest/') and b'..' not in path.split(b'/')
                if path in self.paths:
                    return -4
                if action == 1:
                    self.paths[path] = None
                else:
                    assert size == 1 and self.pending is None
                    self.pending = (path, bytearray())
                return 0
            if action == 12:
                assert c.string_at(b) in self.paths
                assert c.c_uint32.from_address(size+12).value
                return 0
            path, data = self.pending
            if action == 7:
                if self.fail:
                    return -2
                data.extend(c.string_at(b, size))
                return 0
            assert action == 8
            self.paths[path] = bytes(data)
            self.pending = None
            return 0
        except Exception as exc:
            self.error = exc
            return -1


def probe(path):
    raw = path.read_bytes()
    start, extract, close, store, size = struct.unpack_from('<5I', raw)
    assert len(raw) <= store < size
    mem = mmap.mmap(-1, size, flags=mmap.MAP_PRIVATE | mmap.MAP_ANON,
                    prot=mmap.PROT_READ | mmap.PROT_WRITE)
    mem[:len(raw)] = raw
    base = c.addressof(c.c_char.from_buffer(mem))
    libc = c.CDLL(None, use_errno=True)
    if libc.mprotect(c.c_void_p(base), store, mmap.PROT_READ | mmap.PROT_EXEC):
        raise OSError(c.get_errno(), 'mprotect ZIP code')
    files = Files()
    service = c.CFUNCTYPE(c.c_long, *([c.c_ulong] * 5))(files.syscall)
    table = c.create_string_buffer(2048 * 8232)
    struct.pack_into('<QQ', mem, store, c.cast(service, c.c_void_p).value, c.addressof(table))
    open_zip = c.CFUNCTYPE(c.c_int, c.c_char_p, c.c_char_p, c.c_ulong, c.c_void_p)(base+start)
    unpack = c.CFUNCTYPE(c.c_int, c.c_uint)(base+extract)
    close_zip = c.CFUNCTYPE(None)(base+close)
    pointer = c.c_void_p()

    def opened(data, count):
        files.archive = data
        actual = open_zip(b'0:/file.zip', b'0:/dest', 42, c.byref(pointer))
        if files.error:
            raise files.error
        assert actual == count, (actual, count)
        if actual >= 0:
            assert pointer.value == c.addressof(table)

    def member(index, success):
        result = unpack(index)
        if files.error:
            raise files.error
        assert (result == 0) == success and files.pending is None, (index, result)

    buf = BytesIO()
    payload = bytes(range(256))*51
    with zipfile.ZipFile(buf, 'w') as z:
        z.writestr('folder/中文.txt', payload, compress_type=zipfile.ZIP_DEFLATED)
        z.writestr('stored.dat', b'original data')
        z.writestr('../outside.txt', b'unsafe')
        z.writestr('empty', b'')
        with z.open('wide.dat', 'w', force_zip64=True) as out:
            out.write(payload)
    raw = buf.getvalue()
    opened(raw, 5)
    assert c.string_at(pointer.value+4129) == 'folder/中文.txt'.encode()
    files.fail = True
    member(0, False)
    files.fail = False
    assert len(files.paths) == 2
    member(0, True)
    assert files.paths['0:/dest/folder/中文.txt'.encode()] == payload
    member(0, False)
    member(2, False)
    member(3, True)
    assert files.paths[b'0:/dest/empty'] == b''
    files.generation += 1
    member(4, False)
    files.generation -= 1
    member(4, True)
    assert files.paths[b'0:/dest/wide.dat'] == payload
    member(5, False)
    close_zip()
    opened(raw.replace(b'original data', b'corrupt bytes'), 5)
    member(1, False)
    assert b'0:/dest/stored.dat' not in files.paths
    close_zip()
    opened(raw, 5)
    member(1, True)
    assert files.paths[b'0:/dest/stored.dat'] == b'original data'
    close_zip()
    opened(raw[:-10], -1)
    assert not files.fd and not files.error
    mem.close()
    print('PASS: KFar ZIP stored, Deflate, ZIP64 local header, UTF-8, CRC, paths, rollback and media checks')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        src, binary = Path(tmp) / 'probe.asm', Path(tmp) / 'probe.bin'
        src.write_text(ASM)
        subprocess.run([args.assembler.resolve(), "-iInclude 'fasm2.inc'", src, binary],
                       cwd=ROOT, check=True)
        if platform.machine() == 'x86_64':
            probe(binary)
        elif platform.system() == 'Darwin':
            subprocess.run(['arch', '-x86_64', '/usr/bin/python3', '-c',
                            'import runpy,sys,pathlib; runpy.run_path(sys.argv[1])["probe"](pathlib.Path(sys.argv[2]))',
                            __file__, binary], check=True)
        else:
            raise RuntimeError('this probe requires an x86-64 host or Rosetta')

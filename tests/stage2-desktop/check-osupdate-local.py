#!/usr/bin/env python3
"""Exercise OSUPDATE's Check local action offline with an in-memory disk."""
import ctypes as ct
import hashlib
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[2]
SIZE = 32 * 1024 * 1024 + 512
BOOT = 2048 * 512

HOST = r'''
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
using byte = unsigned char;
using addr = uintptr_t;
using qword = uint64_t;
typedef uint32_t cmm_packed_dword __attribute__((aligned(1), may_alias));
struct CmmFileInfo { qword size; };
static const char image_path[] = "/disk/KolibriOS64.img";
static const char sum_path[] = "/disk/KolibriOS64.img.sha256";
static const byte *disk;
static qword length, cursor;
static const char *sidecar, *fault;
static bool opened;
static void *allocation;
static bool fail(const char *name) { return !strcmp(fault, name); }
static bool dir_exists(const char *path) {
    assert(!strcmp(path, "/disk") || !strcmp(path, "/disk/"));
    return !fail("directory");
}
static int GetFileInfo(const char *path, CmmFileInfo *info) {
    if (!strcmp(path, sum_path)) {
        info->size = strlen(sidecar);
        return fail("sumstat");
    }
    assert(!strcmp(path, image_path));
    info->size = fail("oversize") ? 1ULL << 32 : length;
    return fail("stat");
}
static int ReadFile(qword offset, qword count, void *out, const char *path) {
    const byte *data = disk;
    qword size = length;
    if (!strcmp(path, sum_path)) {
        if (fail("checksum")) return 1;
        data = (const byte *)sidecar;
        size = strlen(sidecar);
    } else {
        assert(!strcmp(path, image_path));
        if (fail(offset ? "boot" : "mbr")) return 1;
    }
    if (offset > size || count > size-offset) return 1;
    memcpy(out, data+offset, count);
    return 0;
}
static void *cmm_try_allocate(qword size) {
    assert(!allocation);
    if (fail("allocate")) return nullptr;
    return allocation = malloc(size);
}
static void cmm_release(void *p) {
    assert(p && p == allocation);
    free(p);
    allocation = nullptr;
}
static long cmm_call(long op, addr a, addr b, addr count, addr) {
    if (op == 4) {
        assert(!opened && !strcmp((const char *)a, image_path));
        if (fail("open")) return -1;
        opened = true;
        return 7;
    }
    assert(opened && a == 7);
    if (op == 6) { opened = false; return 0; }
    assert(op == 5 && (void *)b == allocation && cursor <= length);
    if (cursor && fail("read")) return -1;
    if (cursor && fail("eof")) return 0;
    if (count > length-cursor) count = length-cursor;
    memcpy((void *)b, disk+cursor, count);
    cursor += count;
    return count;
}
// Any attempt to start the downloader, delete or rename a file must fail the test.
#define RunProgram(...) (abort(), 0)
#define WaitProcess(...) (abort(), 0)
#define DeleteFile(...) abort()
#define file_exists(...) (abort(), false)
#define cmm_length strlen
static void show_progress() {}

// Pass the actual update spans to hashlib, including the final short block.
using Hash = void (*)(const byte *, qword, byte *);
static Hash hash_block;
extern "C" void sha256_init(void *) { hash_block(nullptr, 0, nullptr); }
extern "C" void sha256_update(void *, const byte *p, qword n) { hash_block(p, n, nullptr); }
extern "C" void sha256_final(void *, byte *out) { hash_block(nullptr, 0, out); }
#include "local.hpp"

extern "C" const char *check(const byte *data, qword size, const char *sum,
                             const char *error, Hash hash, bool success) {
    disk = data;
    length = size;
    cursor = 0;
    sidecar = sum;
    fault = error;
    hash_block = hash;
    strcpy(folder, fail("empty") ? "" : fail("slash") ? "/disk/" : "/disk");
    complete = true;
    progress = 450;
    notice = nullptr;
    EventInstall(true);
    assert(!opened && !allocation);
    assert(complete == success);
    if (success) assert(progress == 450 && cursor == length);
    if (!cursor) assert(progress == 0);
    return notice;
}
'''


def build(work):
    sys.path.insert(0, str(ROOT / 'tools'))
    from cmm64 import read_source, translate

    code = translate(read_source(ROOT / 'user/osupdate/osupdate.cmm'), bindings=set())
    # Omit the picker, drawing functions and event loop. Keep the original
    # path construction, download, verify and EventInstall implementations.
    declarations = code[:code.index('opendialog picker')]
    actions = code[code.index('static void join('):code.index('void cmm_entry(')]
    (work / 'local.hpp').write_text(declarations + actions)
    source = work / 'host.cpp'
    source.write_text(HOST)
    library = work / 'host.so'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-std=c++17', '-O2',
                    '-shared', '-fPIC', '-fno-exceptions', source, '-o', library], check=True)
    return ct.CDLL(str(library)).check


def exercise(check):
    disk = bytearray(SIZE)
    disk[450] = 0xef
    sectors = (SIZE - BOOT) // 512
    struct.pack_into('<II', disk, 454, BOOT // 512, sectors)
    disk[510:512] = disk[BOOT+510:BOOT+512] = b'\x55\xaa'
    struct.pack_into('<I', disk, BOOT+32, sectors)
    disk[BOOT+82:BOOT+90] = b'FAT32   '
    disk[-512:] = bytes(range(256)) * 2
    data = (ct.c_ubyte * SIZE).from_buffer(disk)
    digest = hashlib.sha256(disk).hexdigest().encode()
    line = digest + b'  KolibriOS64.img\n'
    hasher = None

    @ct.CFUNCTYPE(None, ct.c_void_p, ct.c_uint64, ct.c_void_p)
    def hash_block(src, count, out):
        nonlocal hasher
        if src:
            hasher.update(ct.string_at(src, count))
        elif out:
            ct.memmove(out, hasher.digest(), 32)
        else:
            hasher = hashlib.sha256()

    check.argtypes = [ct.c_void_p, ct.c_uint64, ct.c_char_p, ct.c_char_p,
                      type(hash_block), ct.c_bool]
    check.restype = ct.c_char_p

    def case(sum_file=line, *, fault=b'', size=SIZE, success=False):
        expected = b'Image or checksum invalid. No image installed.'
        if success:
            expected = b'Checksum matched. Boot KolibriOS64.img via Ventoy.'
        elif fault in (b'empty', b'directory'):
            expected = b'Select a writable destination folder first.'
        actual = check(data, size, sum_file, fault, hash_block, success)
        assert actual == expected, (fault, sum_file, actual)

    case(success=True)
    case(digest.upper() + b'\n', fault=b'slash', success=True)
    case(digest + b'\r\n', success=True)
    for bad in (b'', digest[:63] + b'\n', digest, digest + b'\tfile',
                b'g' + line[1:], digest[:-1] + (b'1' if digest.endswith(b'0') else b'0') + b'\n'):
        case(bad)
    for fault in b'empty directory sumstat checksum stat oversize mbr boot allocate open read eof'.split():
        case(fault=fault)
    case(size=SIZE-1024)
    # Recompute the sidecar so a digest mismatch cannot mask a bad header.
    for offset in (450, 454, 458, 510, BOOT+32, BOOT+82, BOOT+86, BOOT+511):
        disk[offset] ^= 1
        case(hashlib.sha256(disk).hexdigest().encode() + b'\n')
        disk[offset] ^= 1
    disk[-1] ^= 1
    case()
    disk[-1] ^= 1
    case(success=True)


if __name__ == '__main__':
    sys.dont_write_bytecode = True
    with tempfile.TemporaryDirectory() as folder:
        exercise(build(Path(folder)))
    print('PASS OSUPDATE local image and SHA-256 verification')

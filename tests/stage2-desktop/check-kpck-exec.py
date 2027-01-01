#!/usr/bin/env python3
"""Exercise the native loader with KPCK images and malformed headers."""
import argparse
import lzma
import os
from pathlib import Path
import random
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
paths = runpy.run_path(str(HERE / 'check-path-encoding.py'))
ROOT = paths['ROOT']
HW = paths['HW']


def pack(raw, method=1, target=0x12000):
    raw = bytearray(raw)
    trailer = b''
    if method != 1:
        branch = b'\xe9' if method == 65 else b'\x31\xc0\x0f\x84'
        raw[24:24+len(branch)+4] = branch + bytes([0xfa]) + target.to_bytes(3, 'big')
        trailer = struct.pack('<IB', 1, 0xfa)
    payload = lzma.compress(raw, format=lzma.FORMAT_RAW,
                            filters=[dict(id=lzma.FILTER_LZMA1, dict_size=1 << 20)])
    return b'KPCK' + struct.pack('<II', len(raw), method) + payload[1:5][::-1] + payload[5:] + trailer


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    for name, source, flags in [('linux', 'linux-exit64.asm', []),
                                ('object', 'ktcc-object.asm', []),
                                ('leaf', 'sample-library-v2.asm', []),
                                ('module', 'library-link-fixture.asm', ['-iLINK_CASE = 1'])]:
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE / source,
                        work / name], env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    linux = (work / 'linux').read_bytes()
    obj = (work / 'object').read_bytes()
    for data, kind in ((linux, 2), (obj, 1)):
        assert data[:7] == b'\x7fELF\x02\x01\x01' and struct.unpack_from('<HH', data, 16) == (kind, 62)
    assert linux[7] == 3
    leaf = pack((work / 'leaf').read_bytes())
    module = (work / 'module').read_bytes()
    assert module.count(b'SAMPLE2.K64') == 1
    root = pack(module)
    bad_dep = pack(module.replace(b'SAMPLE2.K64', b'CORRUPT.K64'))
    (work / 'packed-module.bin').write_bytes(root)
    (work / 'packed-bad-dep.bin').write_bytes(bad_dep)
    for name, flags in [('probe', []), ('child', ['-iCHILD_TEST = 1'])]:
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE / 'kpck-exec-probe.asm',
                        work / name], cwd=work, env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    plain = (work / 'child').read_bytes()
    packed = pack(plain)
    # An incompressible middle section expands the file past a page
    # boundary. The first data page must not expose the old packed tail.
    noise = random.Random(710).randbytes(0x12000-29)
    shorter = plain[:29] + noise + plain[0x12000:]
    shorter += random.Random(711).randbytes(0x13000-len(plain))
    assert len(packed) < 4096 and len(pack(shorter)) > 0x13000
    files = {
        'Тест': root, 'Пуск': packed,
        'BADDEP': bad_dep,
        'LINUX': linux, 'ELFPACK': pack(linux), 'OBJECT': obj,
        'PROGRAMS/RUN': pack((work / 'probe').read_bytes()),
        'PLAIN': plain, 'ONE': packed, 'JUMP': pack(plain, 65), 'JCC': pack(plain, 129),
        'SHRINK': pack(shorter), 'LEGACY': pack(b'MENUET01'+bytes(40)),
        'OVERSIZE': packed[:4] + struct.pack('<I', 0x4000001) + packed[8:],
        'BROKEN': packed[:14], 'ENTRY': pack(plain[:12]+struct.pack('<I', len(plain))+plain[16:]),
        'METHOD': packed[:8]+struct.pack('<I', 2)+packed[12:], 'FILTER': pack(plain, 65, len(plain)),
    }
    manifest = {'/PROGRAMS/SAMPLE2.K64': work / 'sample2.k64',
                '/PROGRAMS/CORRUPT.K64': work / 'corrupt.k64'}
    (work / 'sample2.k64').write_bytes(leaf)
    (work / 'corrupt.k64').write_bytes(leaf[:20])
    for name, contents in files.items():
        target = work / (name.split('/')[-1] + '.bin')
        target.write_bytes(contents)
        manifest['/' + name + '.BIN'] = target
    disk = work / 'test.img'
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = paths['FAT']['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except paths['FAT']['Fat32Error']:
            return False
        if status != b'0':
            raise ValueError(f'KPCK launch failed at stage {status!r}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        paths['Desktop'](guest).key('meta_l-r')
        HW['wait_frame'](guest, 'kpck-launch', done)
    print('PASS rejected Linux x86-64 ET_EXEC, KPCK-wrapped ET_EXEC and AMD64 ET_REL as applications')
    print('PASS 70.7/80.7 encoded spawn, KPCK 1/65/129, suspend, page growth/shrink, corrupt and foreign images')
    print('PASS memory KPCK root, corrupt stream, decoded size, nested imports and slot rollback')
    print('PASS 68.18/19 CP866, UTF-16LE, UTF-8, packed K64LIB03 + K64LIB02, import rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kpck-exec.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())

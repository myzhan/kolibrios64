#!/usr/bin/env python3
"""Exercise large RX, initialized data and BSS through both K64 module loaders."""
import argparse
from pathlib import Path
import random
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
batch = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
pack = runpy.run_path(str(HERE/'check-kpck-exec.py'))['pack']


def fixture(noise=False):
    # A callable export in the 32nd code page, initialized data after
    # 128 KiB, a relocated pointer to the very end of the zero-fill tail.
    rw = 128 * 1024
    code = rw - 16
    span = (2 << 20) + 4096
    image = bytearray(rw + 17)
    if noise:
        image[128:code] = random.Random(64).randbytes(code - 128)
    struct.pack_into('<8s8I', image, 0, b'K64LIB03', len(image), 2, rw, span, 1, 96, 0, 0)
    struct.pack_into('<5I', image, 40, code, 60, rw, 64, rw)
    image[60:69] = b'get\0cell\0'
    # mov rax,[rip+9] / ret
    image[code:code+8] = bytes.fromhex('48 8b 05 09 00 00 00 c3')
    struct.pack_into('<QQB', image, rw, span-8, 0x100000007, 42)
    return bytes(image)


def bridge(path):
    # One import thunk in RX. The deepest loader frame decodes a large
    # compressed image while all seven parent linkers are still live.
    image = bytearray(4096)
    struct.pack_into('<8s8I', image, 0, b'K64LIB03', 4096, 1, 4096, 4096, 0, 96, 1, 1)
    struct.pack_into('<6I', image, 40, 96, 80, 64, 104, 0, 80)
    struct.pack_into('<16s4s', image, 64, path.encode(), b'get')
    image[96:102] = bytes.fromhex('ff 25 02 00 00 00')
    return image


def check(work, binary):
    raw = fixture()
    small, large = pack(raw), pack(fixture(True))
    assert len(small) < 65536 < len(large)
    files = {'/loader.c': HERE/'library-large.c'}
    for name, data in [('raw',raw), ('small',small), ('large',large)]:
        path = work / (name+'.k64')
        path.write_bytes(data)
        files['/'+path.name] = path
    for i in range(7):
        path = work/f'dep{i}.k64'
        path.write_bytes(bridge(f'/dep{i+1}.k64' if i < 6 else '/large.k64'))
        files['/'+path.name] = path
    results = batch['run_batch'](work,binary,files,['-run /loader.c'],memory=256)
    assert results == [(0,b'large modules OK\r\n')], results
    print('PASS large file and memory modules, both KPCK sizes, private RX, eight-deep graph, '
          '64 MiB span, out-of-memory rollback and page recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    with tempfile.TemporaryDirectory(prefix='k64-modules.',dir='/tmp') as work:
        check(Path(work),parser.parse_args().bin_dir.resolve())

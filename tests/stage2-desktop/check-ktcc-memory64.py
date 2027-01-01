#!/usr/bin/env python3
"""Exercise a >4 GiB C range, a >65535-page allocation and large ELF objects."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
archive = runpy.run_path(str(HERE/'check-ktcc-archives.py'))
suite = archive['suite']
ROOT = suite['ROOT']


def check(work, bin_dir):
    large = work/'large.c'
    large.write_text('unsigned char payload[9*1024*1024]={73,29,61};\n')
    data = work/'input.dat'
    data.write_bytes(b'KOLIBR64')
    installed = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = suite['SDK']+'LIB/'
    files = {'/align.c': HERE/'ktcc-alignment.c', '/crt.o': installed[sdk+'CRT0.O'],
             sdk+'LIBC.A': installed[sdk+'LIBC.A'], '/mem.c': HERE/'ktcc-memory64.c', '/large.c': large, '/input.dat': data}
    newlib = suite['SDK']+'NEWLIB'
    # The source manifest names a directory, CI snapshots name individual files.
    files.update((name, path) for name,path in installed.items()
                 if name.upper() == newlib or name.upper().startswith(newlib+'/'))
    commands = [f'-Werror @{newlib.lower()}/heap.rsp -o /heap.o',
                '-Werror -c /align.c -o /align.o', '/align.o -o /aligned', '!/aligned',
                '-nostdlib /crt.o /align.o -lc -o /archived', '!/archived',
                '-o /mem.bin /mem.c', '!/mem.bin', '!/mem.bin',
                '-c /large.c -o /large.o', '-r /large.o -o /copy.o']
    results = suite['run_batch'](work, bin_dir, files, commands, memory=5121)
    for cmd, (code, out) in zip(commands, results):
        assert code == 0, (cmd, code, out[:500])
        if cmd in ('!/aligned','!/archived'):
            assert b'aligned native blocks OK' in out, out
        elif cmd.startswith('!'):
            assert b'diagnostic counters and debug bytes OK' in out, out
            assert b'sparse index pages 1' in out and b'compact reservations OK' in out, out
            assert b'discard retained pages 0' in out and b'64-bit blocks OK' in out, out
    print('PASS aligned allocation, exact sizes, gap reuse and failure handling with both CRTs')
    print('PASS 8 GiB reservation uses one index page, boundary splits and 1 GiB sparse relocation')
    print('PASS 64 split leaves reclaimed after discard, prefix growth and mapped suffixes')
    print('PASS two runs with a 4 GiB + 12 KiB sparse range and 272 MiB committed malloc')
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    heap = disk.read('/heap.o')
    assert heap[16:20] == b'\x01\x00\x3e\x00'
    symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols'](heap)
    for name in ('malloc','free','calloc','realloc'):
        binding, section, _, _ = symbols[name]
        assert binding == 1 and section, (name, symbols[name])
    print('PASS original newlib allocation sources compiled directly into one x86-64 object')
    for path in ('/large.o', '/copy.o'):
        obj = disk.read(path)
        assert obj.startswith(b'\x7fELF\x02')
        payload = archive['sections'](obj)['.data'][1]
        assert payload[5] == 9*1024*1024
        start = payload[4]
        assert obj[start:start+payload[5]] == bytes([73,29,61])+bytes(payload[5]-3)
    print('PASS guest KTCC ELF64 object and partial link with 9 MiB data verified')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktmem64.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

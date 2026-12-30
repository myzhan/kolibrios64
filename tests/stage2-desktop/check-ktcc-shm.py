#!/usr/bin/env python3
"""Guest-side KTCC IPC over 4K-sized surfaces, plus allocation rollback."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
# The C API returns a primary result. Inspect the secondary word in a
# separate translation unit to check child exit status and free page counts.
HELPER = """
typedef struct { long status, value; } Pair;
extern Pair k64_call6(long,long,long,long,long,long,long);
long free_bytes(int service) { return k64_call6(13,service,0,0,0,0,0).value; }
long run_child(const char *name) {
    long pid=k64_call6(10,26,(long)name,0,0,0,0).status;
    if(pid<=0) return -100;
    Pair r=k64_call6(10,11,pid,0,0,0,0);
    return r.status ? -101 : r.value;
}
"""


def check(work, bin_dir, memory, full):
    helper = work / 'pair.c'
    helper.write_text(HELPER)
    files = {'/pair.c': helper, '/frame.c': HERE / 'ktcc-shm.c'}
    commands = ['-o /owner.bin /frame.c /pair.c', '-DPEER -o /peer.bin /frame.c',
                '-DPEER -DFAULT -o /fault.bin /frame.c']
    if memory == 192:
        commands.append('!/owner.bin pressure')
    elif full:
        commands.append('!/owner.bin full')
    commands.extend(['!/owner.bin', '!/owner.bin alias', '!/owner.bin'])
    results = suite['run_batch'](work, bin_dir, files, commands, memory=memory)
    for cmd, (status, out) in zip(commands, results, strict=True):
        assert status == 0, (memory, cmd, status, out[:512], results[:3])
        if cmd in ('!/owner.bin', '!/owner.bin alias'):
            assert b'4K frame' in out and b'private blocks and encoded file loads OK' in out, out
        if cmd.endswith(' alias'):
            assert b'published frame released' in out, out
        if cmd.endswith(' pressure'):
            assert b'allocation rollback OK' in out
        if cmd.endswith(' full'):
            assert b'1 GiB final page' in out
    volume = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    assert volume.read('/px.dat') == bytes.fromhex('44332211') + bytes(12) + b'\r'
    print('PASS', memory, 'MiB:', ', '.join(cmd for cmd in commands if cmd.startswith('!')))
    print('PASS full 3840x2160 frame, peer read/write, read-only fault, slot reuse and free page counts')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT'] / 'build/fasm2')
    parser.add_argument('--full', action='store_true', help='also allocate a full 1 GiB object twice')
    args = parser.parse_args()
    for size in (5121, 192):
        with tempfile.TemporaryDirectory(prefix='k64-shm.', dir='/tmp') as tmp:
            check(Path(tmp), args.bin_dir.resolve(), size, args.full)

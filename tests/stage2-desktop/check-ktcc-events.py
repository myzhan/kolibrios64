#!/usr/bin/env python3
"""Run the original desktop and IPC event masks in both KTCC link modes."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    source = (HERE/'ktcc-events.c').read_text()
    upstream = suite['REFERENCE']/'libc.obj/include/sys/ksys.h'
    if upstream.is_file():
        original = upstream.read_text()
        for name in ('KSYS_EVENT_DESKTOP', 'KSYS_EVENT_IPC', 'KSYS_EVM_BACKGROUND', 'KSYS_EVM_IPC'):
            value = re.search(r'\b'+name+r'\s*=\s*(\d+)', original).group(1)
            source += f'\n_Static_assert({name} == {value}, "{name}");'
    (work/'events.c').write_text(source+'\n')
    extra = {SDK+'LIB/LIBC.A': files[SDK+'LIB/LIBC.A'], '/CRT.O': files[SDK+'LIB/CRT0.O'],
             '/EVENTS.C': work/'events.c'}
    commands = ['-Werror -c /events.c -o /e.o', '/e.o -o /e.bin', '!/e.bin',
                '-nostdlib /crt.o /e.o -lc -o /s.bin', '!/s.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        if status or (cmd.startswith('!') and b'PASS KTCC desktop and IPC' not in output):
            raise AssertionError((cmd, status, output[:512]))
    print('PASS KTCC desktop damage, IPC masks, queue limits, worker delivery and both libc modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-ev-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

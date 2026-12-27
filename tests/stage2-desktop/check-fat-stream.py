#!/usr/bin/env python3
"""Time a guest FAT32 read and verify sequential chunks, seeks and slot reuse."""
import argparse
from pathlib import Path
import re
import runpy
from statistics import median
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))


def check(work, bin_dir):
    source = work/'stream.dat'
    source.write_bytes(bytes((x*7+(x>>9)*5+(x>>17))&255 for x in range(4*1024*1024+123)))
    other = work/'other.dat'
    other.write_bytes(b'+')
    files = {'/test.c': HERE/'ktcc-fat-stream.c','/stream.dat': source,'/other.dat': other}
    results = suite['run_batch'](work,bin_dir,files,['-o /read.bin /test.c','!/read.bin'])
    assert all(status==0 for status,_ in results),results
    ticks = [int(v) for v in re.findall(rb'cycles (\d+)',results[1][1])]
    assert len(ticks)==3,results
    print('PASS 4194427 bytes, short EOF, cluster boundaries, seek failure and FD reuse')
    print('guest TSC ticks',ticks,'median',median(ticks))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=suite['ROOT']/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fatr.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve())

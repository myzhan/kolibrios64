#!/usr/bin/env python3
"""Exercise function 22 on the emulated RTC of an isolated QEMU machine."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    extra = {
        '/RTC.C': HERE/'ktcc-rtc.c',
    }
    commands = ['-Werror -o /rtc.bin /rtc.c', '!/rtc.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output)
    assert b'RTC round trip OK' in results[-1][1], results[-1]
    print('PASS KTCC RTC BCD setters, date/time preservation, invalid inputs and Gregorian centuries')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-rtc.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())

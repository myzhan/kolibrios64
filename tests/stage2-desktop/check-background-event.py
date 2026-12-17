#!/usr/bin/env python3
"""Verify independent per-thread desktop background events and 15.8/9."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
FIXTURE = runpy.run_path(str(HERE / 'check-workarea.py'))


def check(work, bin_dir):
    with FIXTURE['probe_session'](work, bin_dir, 'background-event-probe.asm') as ui:
        ui.wait('damage and worker checks', lambda rgb:
                FIXTURE['pixels'](rgb, [(250, 205), (601, 511)]) ==
                ((0x33, 0x99, 0x44), (0x31, 0x51, 0x72)))
    print('PASS 15.8/9 background redraw, bounds, coalescing, thread isolation and wakeup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=FIXTURE['ROOT'] / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-background-event.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())

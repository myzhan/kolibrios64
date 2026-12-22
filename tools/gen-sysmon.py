#!/usr/bin/env python3
"""Regenerate the native System Monitor assembly."""
import argparse
from pathlib import Path

import cmm64


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/sysmon'
    code = cmm64.generate(cmm64.read_source(directory / 'sysmon.cmm'), [], args.clang)
    (directory / 'core.inc').write_text(code)


if __name__ == '__main__':
    main()

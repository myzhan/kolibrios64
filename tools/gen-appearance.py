#!/usr/bin/env python3
"""Regenerate the native Appearance assembly."""
import argparse
from pathlib import Path

import cmm64


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/appearance'
    code = cmm64.generate(cmm64.read_source(directory / 'appearance.cmm'), [], args.clang)
    (directory / 'core.inc').write_text(code)


if __name__ == '__main__':
    main()

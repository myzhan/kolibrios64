#!/usr/bin/env python3
"""Generate EPEP's fasm2 core from freestanding C."""
import argparse
from pathlib import Path
import runpy
import sys

tools = Path(__file__).resolve().parents[2]/'tools'
sys.path.insert(0, str(tools))
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang-18')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
runpy.run_path(str(tools/'gen-coff-tools.py'))['generate']('epep', args.clang, args.check)

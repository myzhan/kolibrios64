"""Build a Shell model with the same upstream headers as the native port."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
BUILD = HERE.parents[1] / 'user/shell/build-native.py'


def check_model(name):
    with tempfile.TemporaryDirectory(prefix='shell-host-') as directory:
        work = Path(directory)
        runpy.run_path(str(BUILD))['stock_sources'](work)
        linker = '-Wl,-dead_strip' if sys.platform == 'darwin' else '-Wl,--gc-sections'
        model = work / name
        subprocess.run([os.getenv('CC', 'cc'), '-std=c11', '-Wall', '-Wextra', '-Werror',
                        '-O2', '-ffunction-sections', '-fdata-sections', linker,
                        '-I', work, HERE / f'shell-{name}.c', '-o', model], check=True)
        subprocess.run([model], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('model', choices=('editor', 'list', 'files'))
    check_model(parser.parse_args().model)

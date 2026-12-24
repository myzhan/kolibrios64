"""Run the Blocks parser and resize checks without a desktop image."""
from pathlib import Path
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
headers = root.parent/'kolibrios/programs/develop/libraries/TinyGL/include'
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'blocks'
    link = '-Wl,-dead_strip' if sys.platform=='darwin' else '-Wl,--gc-sections'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-ffunction-sections',
                    '-fdata-sections',link,'-I',headers,'user/blocks/check.c','-o',exe],
                   cwd=root,check=True)
    subprocess.run([exe,*sorted((root/'user/blocks/models').glob('*.bjs'))],cwd=root,check=True)

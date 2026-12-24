"""Exercise the native C++ quiz logic with the installed CP866 question bank."""
import os
from pathlib import Path
import subprocess
import tempfile

here=Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'check'
    subprocess.run([os.environ.get('CXX','c++'),'-std=c++17','-Wall','-Werror',
                    'check.cpp','-o',exe],cwd=here,check=True)
    subprocess.run([exe],cwd=here,check=True,timeout=10)

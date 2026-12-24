"""Build the game logic with host adapters and the shipped sprite bytes."""
from pathlib import Path
import os
import subprocess
import tempfile

here = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'hunter'
    data = (here/'sprites.dat').read_bytes()
    src = Path(tmp)/'data.c'
    src.write_text('const unsigned char sprites[]={'+','.join(map(str,data))+'};\n')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror',
                    'check.c',src,'-o',exe],cwd=here,check=True)
    subprocess.run([exe],check=True)

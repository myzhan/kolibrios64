"""Host checks for the native CNC Control preview."""
from pathlib import Path
import subprocess,tempfile
root=Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as t:
 out=Path(t)/'cnc_control.bin'
 subprocess.run(['../fasm2/fasm2',root/'user/cnc_control/cnc_control.asm',out],cwd=root,check=True)
 data=out.read_bytes()
 assert data[:8]==b'K64APP01' and len(data)>5000
 source=(root/'user/cnc_editor/kolibri.NC').read_bytes()
 assert b'G1' in source and b'X' in source and b'Y' in source
print('PASS CNC Control native header, preview source and assembly')

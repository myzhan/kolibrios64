"""Run the same Go code with host callbacks instead of the K64 syscall adapters."""
import os
from pathlib import Path
import re
import subprocess
import tempfile

here = Path(__file__).resolve().parent
source = (here / 'example.go').read_text()
source = source.replace('package example', 'package main', 1)
# Replace the declarations implemented by goexample.asm with Go functions.
source, count = re.subn(r'(?m)^func [a-z]\w*\([^\n]*\)(?: int)?$', '', source)
assert count == 6
with tempfile.TemporaryDirectory() as temp:
    work = Path(temp)
    (work / 'example.go').write_text(source)
    (work / 'host.go').write_text((here / 'host.go.in').read_text())
    subprocess.run(['go', 'run', 'example.go', 'host.go'], cwd=work, check=True, timeout=60,
                   env=dict(os.environ, CGO_ENABLED='0', GOTOOLCHAIN='local', GOPROXY='off'))
print('PASS Go example callbacks, button edges, 32-pixel steps and off-screen clipping')

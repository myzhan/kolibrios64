"""Host-side check of the checked-in model and native renderer, without a disk image."""
import os
from pathlib import Path
import subprocess
import tempfile

from generate import assets, here

data = (here / 'native.inc').read_text().split('\nmesh:\n')[1]
with tempfile.TemporaryDirectory() as tmp:
    test = Path(tmp) / 'check.c'
    exe = Path(tmp) / 'check'
    with test.open('w') as out:
        out.write('#include "render.c"\n#include <assert.h>\n')
        for label, entries in zip(('mesh', 'sinus', 'texture'), assets()):
            if label != 'mesh':
                data = data.split(label + ':\n')[1]
            values = [int(t) for line in data.split(':')[0].splitlines()
                      if line.startswith('dd ') for t in line[3:].split(',')]
            assert values == entries, label
            kind = 'unsigned' if label == 'texture' else 'int'
            out.write(f'static const {kind} {label}[] = {{' + ','.join(map(str, values)) + '};\n')
        out.write(r'''
static unsigned pixels[WIDTH*HEIGHT];
int main(void) {
    for (int a = 0; a < 3600; a += 10) {
        for (int scale = 10; scale <= 220; scale += 35) {
            for (int i = 0; i < WIDTH*HEIGHT; i++) pixels[i] = ~0u;
            render(pixels, mesh, sinus, texture, a, scale);
            assert(pixels[120*WIDTH+160] != ~0u);
            if (scale < 45) assert(pixels[0] == ~0u);
        }
    }
    return 0;
}
''')
    subprocess.run([os.getenv('CLANG', 'clang'), '-I', here, '-Wall', '-Werror',
                    '-O2', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                    test, '-o', exe], check=True)
    subprocess.run([exe], check=True)

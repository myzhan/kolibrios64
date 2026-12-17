"""Run 512 native frames on an x86-64 host (or macOS Rosetta), without guest syscalls."""
import os
from pathlib import Path
import platform
import subprocess
import tempfile

app = Path(__file__).resolve().parent
root = app.parents[1]
fasm = root.parent / 'fasm2'
platform_flags = ['-arch', 'x86_64'] if platform.system() == 'Darwin' else []
assets = root.parent / 'kolibrios/programs/demos/3dtcub10'
assert (assets / 'texture.raw').read_bytes() == (app / 'texture.raw').read_bytes()

with tempfile.TemporaryDirectory() as name:
    tmp = Path(name)
    (tmp / 'probe.asm').write_text(f"include '{app}/3dtcub10.asm'\n" + '''
probe:
        push    rbx
        test    edi, edi
        jnz     .next
        call    initialize
.next:
        call    animate
        pop     rbx
        ret
        dd      probe - APP_BASE, scratch_end - APP_BASE
''')
    default = fasm / 'build/fasm2-bootstrap/fasmg-macos-x64'
    subprocess.run([os.getenv('FASMG', default), "-iInclude 'fasm2.inc'", 'probe.asm', 'probe.bin'],
                   cwd=tmp, env=dict(os.environ, INCLUDE=str(fasm / 'include')), check=True)
    (tmp / 'check.c').write_text('''
#include <assert.h>
#include <stdio.h>
#include <sys/mman.h>

int main(void) {
    FILE *fp = fopen("probe.bin", "rb");
    assert(fp);
    unsigned char *image = mmap(NULL, 4194304, PROT_READ|PROT_WRITE,
                                MAP_PRIVATE|MAP_ANON, -1, 0);
    assert(image != MAP_FAILED);
    size_t n = fread(image, 1, 2097152, fp);
    fclose(fp);
    assert(n > 8 && n < 2097152);
    unsigned entry, end;
    __builtin_memcpy(&entry, image+n-8, 4);
    __builtin_memcpy(&end, image+n-4, 4);
    assert(entry < n && end <= 4194304-16384);
    assert(mprotect(image, 2097152, PROT_READ|PROT_EXEC) == 0);
    assert(mprotect(image+4194304-16384, 16384, PROT_NONE) == 0);
    const unsigned *frame = (const unsigned *)(image+2097152);
    for (int i=0; i<512; ++i) {
        ((void (*)(int))(image+entry))(i);
        int count = 0;
        for (int y=40; y<580; ++y)
            for (int x=0; x<800; ++x)
                if (frame[y*800+x]) {
                    assert(x>=300 && x<500 && y>=240 && y<440);
                    ++count;
                }
        if (i==255) assert(count==0);
        if (i<80 || i>=430) assert(count>1000);
    }
    return 0;
}
''')
    subprocess.run([os.getenv('CLANG', 'clang'), *platform_flags, '-O2', 'check.c',
                    '-o', 'check'], cwd=tmp, check=True)
    subprocess.run(['./check'], cwd=tmp, check=True)

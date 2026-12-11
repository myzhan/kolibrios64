#!/usr/bin/env python3
"""Generate the native x86-64 Fplay support code for fasm2."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def decoder_unit(assembly, unit):
    # Give C translation units separate static namespaces and resolve ELF GOT
    # references directly in the single native image.
    exported = set(re.findall(r'^\s*\.globl\s+(\w+)', assembly, re.M))
    private = set(re.findall(r'^(\w+):', assembly, re.M)) - exported
    if private:
        symbols = r'(?<![\w.])(?:' + '|'.join(sorted(private)) + r')(?![\w.])'
        assembly = re.sub(symbols, lambda match: f'{unit}_{match[0]}', assembly)
    assembly = re.sub(r'mov\s+(\w+), qword ptr \[rip \+ (\w+)@GOTPCREL\]',
                      r'lea \1, [rip + \2]', assembly)
    encoded = fasm_source(assembly, unit, '0', read_only_tables=True)
    code, storage = encoded.rsplit('virtual at 0\n', 1)
    return code, storage.removesuffix('end virtual\n')


root = Path(__file__).resolve().parents[1]
app = root / 'user/fplay'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as directory:
    work = Path(directory)
    for path in (app / 'fplay.c', app / 'avi.c', app / 'mov.c', app / 'mov-fragments.c', app / 'pcm.c', app / 'mp3.c', app / 'yuv.c',
                 app / 'transport.c', app / 'avc.c', app / 'aac.c', root / 'user/common/raster-image.h',
                 root / 'user/ac97snd/minimp3.h'):
        shutil.copyfile(path, work / path.name)
    for decoder in ('h264bsd', 'faad2'):
        shutil.copytree(app / decoder, work / decoder)
    headers = work / 'headers'
    headers.mkdir()
    (headers / 'memory.h').write_text('#include <string.h>\n')
    (headers / 'stdio.h').write_text('/* No stdio in native decoders. */\n')
    freestanding = ('-I', str(headers), '-I', str(root / 'user/ac97snd/freestanding'))
    compiled = compile_c(work / 'fplay.c', args.clang, extra_flags=(
        '-Wall', '-Wextra', '-Werror', *freestanding,
    ))
    core = fasm_source(compiled, 'fplay', 'fplay_bss', read_only_tables=True)
    storage = []
    for decoder, output, allocator, flags in (
        ('h264bsd', 'h264.inc', 'avc', ()),
        ('faad2', 'aac.inc', 'aac', ('-DFIXED_POINT', '-DLC_ONLY_DECODER',
                                    '-DHAVE_STDINT_H=1', '-DHAVE_STRING_H=1',
                                    '-DPACKAGE_VERSION="native"')),
    ):
        (headers / 'stdlib.h').write_text(
            f'#include <stddef.h>\nvoid *fplay_{allocator}_alloc(size_t);\n'
            f'void fplay_{allocator}_free(void *);\n'
            f'#define malloc fplay_{allocator}_alloc\n#define free fplay_{allocator}_free\n'
            'int abs(int);\nvoid qsort(void *, size_t, size_t, int (*)(const void *, const void *));\n')
        modules = []
        for source in sorted((work / decoder).glob('*.c')):
            assembly = compile_c(source, args.clang, extra_flags=(
                *freestanding, '-I.', '-fvisibility=hidden', *flags,
            ))
            code, bss = decoder_unit(assembly, f'{allocator}_{source.stem}')
            modules.append(code)
            if bss.strip():
                storage.append(bss)
        (app / output).write_text(''.join(modules))
    (app / 'core.inc').write_text(core.removesuffix('end virtual\n') +
                                  ''.join(storage) + 'end virtual\n')

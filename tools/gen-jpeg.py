#!/usr/bin/env python3
"""Regenerate the IJG decoder from the original KolibriOS source checkout."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT / 'user/common/jpeg'
DECODER = ('jcomapi', 'jdapimin', 'jdapistd', 'jdarith', 'jdcoefct',
           'jdcolor', 'jddctmgr', 'jdhuff', 'jdinput', 'jdmainct', 'jdmarker',
           'jdmaster', 'jdmerge', 'jdpostct', 'jdsample', 'jidctint', 'jmemmgr',
           'jutils', 'jaricom')


def native_code(assembly, unit):
    # Each source file gets its own static symbols, like a separately linked object.
    exported = set(re.findall(r'^\s*\.globl\s+(\w+)', assembly, re.M))
    defined = set(re.findall(r'^(\w+):', assembly, re.M))
    private = defined - exported
    if private:
        pattern = r'(?<![\w.])(?:' + '|'.join(sorted(private)) + r')(?![\w.])'
        assembly = re.sub(pattern, lambda match: f'ijg_{unit}_{match[0]}', assembly)
    # Native images link these references directly without an ELF GOT.
    assembly = re.sub(r'mov\s+(\w+), qword ptr \[rip \+ (\w+)@GOTPCREL\]',
                      r'lea \1, [rip + \2]', assembly)
    encoded = fasm_source(assembly, f'ijg_{unit}', '0', read_only_tables=True)
    code, storage = encoded.rsplit('virtual at 0\n', 1)
    if storage.strip() != 'end virtual':
        raise ValueError(f'{unit} emitted writable globals')
    return code


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent / 'kolibrios/contrib/media/'
                        'updf/mupdf-1.19.0-source/thirdparty/libjpeg')
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--raw-plugin', action='store_true',
                        help='generate the zSea adapter and JPEG2RAW instead of the shared decoder')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        stage = Path(folder)
        for file in args.source.glob('*.h'):
            shutil.copyfile(file, stage / file.name)
        for unit in DECODER:
            shutil.copyfile(args.source / (unit + '.c'), stage / (unit + '.c'))
        shutil.copyfile(PORT / 'native.c', stage / 'native.c')
        # The decoder uses caller-provided data and memory, with no stdio.
        (stage / 'jconfig.h').write_text(
            '#define HAVE_PROTOTYPES\n#define HAVE_UNSIGNED_CHAR\n'
            '#define HAVE_UNSIGNED_SHORT\n#define HAVE_STDDEF_H\n#define NO_GETENV\n')
        config = stage / 'jmorecfg.h'
        unused = ('IDCT_SCALING_SUPPORTED', 'DCT_IFAST_SUPPORTED', 'DCT_FLOAT_SUPPORTED',
                  'QUANT_1PASS_SUPPORTED', 'QUANT_2PASS_SUPPORTED')
        config.write_text(re.sub(r'^#define (' + '|'.join(unused) + r')\b.*$', '',
                                 config.read_text(), flags=re.M))
        (stage / 'stdio.h').write_text('typedef struct jpeg_unused_FILE FILE;\n')
        (stage / 'string.h').write_text(
            '#include <stddef.h>\nvoid *memcpy(void *, const void *, size_t);\n'
            'void *memset(void *, int, size_t);\nchar *strncpy(char *, const char *, size_t);\n')
        if args.raw_plugin:
            plugin = PORT.parents[1] / 'cnv_jpeg'
            shutil.copyfile(plugin / 'cnv_jpeg.c', stage / 'cnv_jpeg.c')
            assembly = compile_c(stage / 'native.c', args.clang,
                                 extra_flags=('-I.', '-I' + str(PORT.parent),
                                              '-fvisibility=hidden', '-DJPEG_RAW_PLUGIN'))
            code = native_code(assembly, 'raw')
            if re.search(r'^\s*dq\s+[A-Za-z_]', code, re.M):
                raise ValueError('JPEG plugin must remain position independent')
            (plugin / 'cnv_jpeg.inc').write_text(code)
            source = Path(shutil.copy(plugin / 'jpeg2raw.c', stage))
            assembly = compile_c(source, args.clang, extra_flags=('-I' + str(PORT.parent),))
            (plugin / 'jpeg2raw.inc').write_text(fasm_source(assembly, 'raw', 'tool_bss'))
            return
        modules = []
        for unit in (*DECODER, 'native'):
            assembly = compile_c(stage / (unit + '.c'), args.clang,
                                 extra_flags=('-I.', '-I' + str(PORT.parent), '-fvisibility=hidden'))
            code = native_code(assembly, unit)
            if unit == 'native':
                code = 'if ~ defined JPEG_RAW_PLUGIN\n' + code + 'end if\n'
            modules.append(code)
        (PORT / 'decoder.inc').write_text(''.join(modules))


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Compile the original Objconv C++ sources into freestanding K64 assembly."""
from pathlib import Path
import argparse
import re
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/objconv'


def cof2elf(text):
    # Objconv 2.52 leaves the inline COFF addend in section data. ELF64 linkers
    # consume the RELA entry instead. Preserve both pointer-sized absolute
    # addends and signed PC-relative displacements, including unaligned fields.
    i = text.index('// Find inline addend')
    j = text.index('// Put relocation record into table', i)
    text = text[:i] + """
            uint32 pos = OldReloc.p->VirtualAddress;
            uint32 size = NewSections[newsec].GetDataSize();
            uint32 width = WordSize == 64 && NewRelocEntry.r_type == R_X86_64_64 ? 8 : 4;
            if (pos > size || width > size-pos || NewSectionHeaders[newsec].sh_type == SHT_NOBITS) {
               err.submit(2032);
               continue;
            }
            int32 *paddend = (int32*)(NewSections[newsec].Buf() + pos);
            """ + text[j:]
    i = text.index('/*', text.index('// Save 32-bit relocation record'))
    j = text.index('// Save 64-bit relocation record', i)
    return text[:i] + """
               if (NewRelocEntry.r_type == R_X86_64_64 ||
                   NewRelocEntry.r_type == R_X86_64_32S ||
                   NewRelocEntry.r_type == R_X86_64_PC32) {
                  int64 delta;
                  if (width == 8) memcpy(&delta, paddend, 8);
                  else {
                     int32 value;
                     memcpy(&value, paddend, 4);
                     delta = value;
                  }
                  NewRelocEntry.r_addend = uint64(NewRelocEntry.r_addend) + uint64(delta);
                  memset(paddend, 0, width);
               }
               """ + text[j:]


def generate(source, clang):
    stdafx = (source/'stdafx.h').read_text()
    stdafx = re.sub(r'^#include <(?:stdlib|stdio|string|time)\.h>$', '', stdafx, flags=re.M)
    files = re.findall('"([a-z0-9]+[.]cpp)"', (source/'Tupfile.lua').read_text())
    if set(files) != {p.name for p in source.glob('*.cpp')}:
        raise ValueError('Objconv module list has changed')
    # Amalgamation enables template inlining without an external C++ linker.
    # Two source files originally define the same translation-unit local table.
    parts = [(APP/'platform.cpp').read_text(), stdafx]
    for name in files:
        if name == 'omf2cof.cpp':
            parts.append('#define OMFAlignTranslate OMFTablePrivate')
        parts.append(f'#include "{name}"')
        if name == 'omf2cof.cpp':
            parts.append('#undef OMFAlignTranslate')
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)/'objconv.cpp'
        path.write_text('\n'.join(parts)+'\n')
        (path.parent/'cof2elf.cpp').write_text(cof2elf((source/'cof2elf.cpp').read_text()))
        asm = compile_c(path, clang, extra_flags=(
            '-I'+str(source), '-fno-strict-aliasing', '-Wno-nontrivial-memcall',
            '-Wno-write-strings', '-Wno-deprecated-declarations'))
    # LLVM can separate the implicit string operands with tabs. Drop them
    # before conversion and avoid fasm2's reserved directive ERR.
    asm = re.sub(r'(?m)^(\s*rep\s+(?:movsb|stosb))[ \t]+byte ptr es:.*$',r'\1',asm)
    generated = fasm_source(asm,'objconv','tool_bss', initialized_data=True)
    generated = re.sub(r'\berr\b', 'obj_error', generated)
    return generated.replace('$_','lambda_').replace('.rel','_rel').replace('objconv.cpp','objconv_cpp')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent/'kolibrios/programs/develop/objconv')
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    result = generate(args.source.resolve(), args.clang)
    target = APP/'core.inc'
    if args.check:
        if target.read_text()!=result:
            raise SystemExit('stale generated Objconv source')
    else:
        target.write_text(result)

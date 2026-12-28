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


def replace_once(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f'Objconv source changed near {old!r}')
    return text.replace(old, new)


def patch_unit(name, text):
    if name == 'main.cpp':
        text = replace_once(text, '// Conversion from ELF to COFF', '''// Conversion from ELF to COFF
            if (WordSize==64 && ObjWideCoff::needed(*this)) {
               ObjWideCoff wide;
               if (cmd.LibraryOptions || !wide.convert(*this)) err.submit(2110);
               break;
            }''')
        return replace_once(text, '''case FILETYPE_ELF:
            COF2COF();''', '''case FILETYPE_ELF:
            if (obj_wide_input(Buf(), GetDataSize())) {
               ObjWideElf wide;
               if (!wide.convert(*this)) err.submit(2110);
               break;
            }
            COF2COF();''')
    if name == 'containers.cpp':
        return replace_once(text, 'uint32 namelen = FileName ?', '''
    if (obj_wide_input(Buf(), DataSize)) {
        if (cmd.OutputType!=FILETYPE_ELF || cmd.LibraryOptions) {
            err.submit(2110);
            return 0;
        }
        WordSize=64;
        return FileType=FILETYPE_COFF;
    }
    if (!obj_prepare(Buf(), DataSize)) {
        err.submit(2110);
        return 0;
    }
    uint32 namelen = FileName ?''')
    if name == 'elf2cof.cpp':
        return elf2cof(text)
    # Use the same extended count in the disassembler, dump and ELF converter.
    if name == 'cof2elf.cpp':
        text = cof2elf(text)
        text = replace_once(text, '// Make new relocation entry and set to zero',
                            'if (!OldReloc.p->Type) continue; // COFF padding')
    if name == 'coff.cpp':
        text = replace_once(text, r'printf("\nRelocation entries: %i", SectionHeader->NRelocations);',
                            r'printf("\nRelocation entries: %i", objCount);')
    line = ('OldReloc' if name == 'cof2elf.cpp' else 'Reloc') + '.b = Buf() + SectionHeader->PRelocations;'
    if name == 'coff.cpp':
        key = r'printf("\nRelocation entries: %i", objCount);'
    else:
        key = line
    text = replace_once(text, key, '''uint32 objOffset;
            uint32 objCount = obj_relocations(Buf(), GetDataSize(), SectionHeader, objOffset);
            ''' + key)
    text = replace_once(text, line, line.replace('SectionHeader->PRelocations', 'objOffset'))
    return replace_once(text, '< SectionHeader->NRelocations;', '< objCount;')


def elf2cof(text):
    text = replace_once(text, '// Find relocation table for this section by searching through all sections',
                        'uint32 objCount = 0;')
    i = text.index('// Found the right relocation table. Get pointer')
    j = text.index('// Loop through relocation table entries', i)
    text = text[:i] + '''
               uint32 entrysize = sizeof(TELF_Relocation);
               if (OldRelHeader.sh_type == SHT_REL) entrysize -= this->WordSize/8;
               if (OldRelHeader.sh_entsize != entrysize || OldRelHeader.sh_size % entrysize ||
                   OldRelHeader.sh_offset > this->GetDataSize() ||
                   OldRelHeader.sh_size > this->GetDataSize() - OldRelHeader.sh_offset) {
                  err.submit(2033);
                  continue;
               }
               int8 *reltab = this->Buf() + OldRelHeader.sh_offset;
               int8 *reltabend = reltab + OldRelHeader.sh_size;
               if (!objCount) NewHeader.PRelocations = NewRawData.GetDataSize() + RawDataOffset;
               ''' + text[j:]
    text = replace_once(text, 'if (InlinePosition >= this->GetDataSize()) {', '''
                  if (!OldRelocation.r_type) continue;
                  uint32 width = this->WordSize == 64 && OldRelocation.r_type == R_X86_64_64 ? 8 : 4;
                  if (OldHeader.sh_type == SHT_NOBITS || OldRelocation.r_offset > OldHeader.sh_size ||
                      width > OldHeader.sh_size - OldRelocation.r_offset) {''')
    text = replace_once(text, 'NewRelocation.SymbolTableIndex = 0; // Symbol table index out of range',
                        'err.submit(2031); continue;')
    text = replace_once(text, 'NewHeader.NRelocations++;', '++objCount;')
    text = replace_once(text, 'SymbolsUsed[NewRelocation.SymbolTableIndex]++;',
                        'SymbolsUsed[NewRelocation.SymbolTableIndex] = 1;')
    text = replace_once(text, '// Align raw data for next section',
                        'obj_finish_relocations(NewRawData, NewHeader, RawDataOffset, objCount);')
    return replace_once(text, 'AuxSym.section.NumberOfRelocations = (uint16)(uint32(OldSecHdr[1].sh_size) / uint32(OldSecHdr[1].sh_entsize));',
                        '''uint64 n = OldSecHdr[1].sh_size / OldSecHdr[1].sh_entsize;
                     AuxSym.section.NumberOfRelocations = n > 65535 ? 65535 : uint16(n);''')


def generate(source, clang):
    stdafx = (source/'stdafx.h').read_text()
    stdafx = re.sub(r'^#include <(?:stdlib|stdio|string|time)\.h>$', '', stdafx, flags=re.M)
    files = re.findall('"([a-z0-9]+[.]cpp)"', (source/'Tupfile.lua').read_text())
    if set(files) != {p.name for p in source.glob('*.cpp')}:
        raise ValueError('Objconv module list has changed')
    # Amalgamation enables template inlining without an external C++ linker.
    # Two source files originally define the same translation-unit local table.
    parts = [(APP/'platform.cpp').read_text(), stdafx, (APP/'coff64.inc').read_text(),
             (APP/'wide-elf.inc').read_text(), (APP/'wide-coff.inc').read_text()]
    for name in files:
        if name == 'omf2cof.cpp':
            parts.append('#define OMFAlignTranslate OMFTablePrivate')
        parts.append(f'#include "{name}"')
        if name == 'omf2cof.cpp':
            parts.append('#undef OMFAlignTranslate')
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)/'objconv.cpp'
        path.write_text('\n'.join(parts)+'\n')
        for name in ('main.cpp', 'containers.cpp', 'coff.cpp', 'cof2asm.cpp', 'cof2elf.cpp', 'elf2cof.cpp'):
            (path.parent/name).write_text(patch_unit(name, (source/name).read_text()))
        asm = compile_c(path, clang, extra_flags=(
            '-I'+str(source), '-fno-strict-aliasing', '-Wno-unknown-warning-option',
            '-Wno-nontrivial-memcall',
            '-Wno-write-strings', '-Wno-deprecated-declarations'))
    # Clang 18 uses .set aliases for identical C++ constructor variants.
    # Preserve them as fasm2 constants without interpreting other expressions.
    asm = re.sub(r'(?m)^[ \t]*\.set[ \t]+(_Z\w+),[ \t]*(_Z\w+)[ \t]*$', r'\1 = \2', asm)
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

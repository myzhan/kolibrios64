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


def library(text):
    before_dump = '    if (cmd.DumpOptions && !(cmd.LibraryOptions & CMDL_LIBRARY_EXTRACTMEM))'
    text = replace_once(text, before_dump, '''
    if (FileType==FILETYPE_LIBRARY && !ObjArchive(*this).prepare(*this)) {
        if (!err.Number()) err.submit(2500);
        return;
    }
''' + before_dump)
    # The original header dump NUL-terminates names inside the source
    # archive, invalidating the second pass through its directory.
    i = text.index('    if (cmd.DumpOptions & DUMP_SECTHDR)', text.index('void CLibrary::DumpUNIX()'))
    j = text.index(r'    printf("\n\nExported symbols by member:', i)
    text = text[:i] + '    if (cmd.DumpOptions & DUMP_SECTHDR) ObjArchive(*this).headings();\n' + text[j:]
    text = replace_once(text, '        // Get symbol table for specific file type',
                        '        if (obj_special_dump(MemberBuffer)) continue;')
    i = text.index('        case IMPORT_LIBRARY_MEMBER:', text.index('void CLibrary::DumpUNIX()'))
    j = text.index('        default:', i)
    text = text[:i] + '        case IMPORT_LIBRARY_MEMBER: err.submit(2500); return;\n' + text[j:]
    i = text.index('char * CLibrary::ExtractMemberUNIX(')
    j = text.index('void CLibrary::InsertMember(', i)
    text = text[:i] + '''char * CLibrary::ExtractMemberUNIX(CFileBuffer *dest) {
    return ObjArchive(*this).extract(dest,CurrentOffset,CurrentNumber,LongNames,LongNamesSize);
}

''' + text[j:]
    i = text.index('void CLibrary::StripMemberNamesUNIX()')
    j = text.index('void CLibrary::Dump()', i)
    preflight = replace_once(text[i:j], '    // Loop through input library', '    ObjExtractNames targets;')
    preflight = replace_once(preflight, '        StripMemberName(MemberName1);', '')
    preflight = replace_once(preflight, 'if (MemberBuffer.Get<uint32>(0) == 0xFFFF0000)', '''
        bool isImport=ObjImport::matches(MemberBuffer);
        bool selected=cmd.LibraryOptions==CMDL_LIBRARY_EXTRACTMEM;
        if (MemberBuffer.Get<uint32>(0)==0xffff0000 && !obj_big_member(MemberBuffer) &&
            (!isImport || (!selected && !cmd.DumpOptions && cmd.OutputType!=FILETYPE_COFF &&
                         cmd.OutputType!=FILETYPE_LIBRARY)))''')
    preflight = replace_once(preflight, '        // Check word size', '''
        const char *target=obj_extract_target(MemberName1);
        if (target && !targets.accept(target)) { err.submit(2017,target); return; }
        if (isImport) MemberBuffer.GetFileType();
        if (isImport && target && cmd.OutputType!=FILETYPE_COFF &&
            cmd.OutputType!=FILETYPE_LIBRARY) { err.submit(2507,cmd.InputFile); return; }
        // Check word size''')
    text = text[:i] + preflight + text[j:]
    text = replace_once(text, '                    if (MemberBuffer.OutputFileName == 0) {', '''
                    if (FileType==FILETYPE_LIBRARY) {
                        MemberBuffer.OutputFileName=obj_extract_target(MemberName1);
                        if (!MemberBuffer.OutputFileName) { err.submit(2500); return; }
                    } else if (MemberBuffer.OutputFileName == 0) {''')
    # The upstream filename helper also sees dots in directory names and
    # truncates long stems. Use a checked suffix change for ar members.
    text = replace_once(text, '''if (MemberBuffer.OutputFileName == 0 || FileType1 != FileType0) {
                    MemberBuffer.OutputFileName = MemberBuffer.SetFileNameExtension(MemberBuffer.FileName);''',
                        '''if (MemberBuffer.OutputFileName == 0 || FileType1 != FileType0) {
                    if (cmd.OutputType==FILETYPE_COFF || cmd.OutputType==FILETYPE_ELF)
                        MemberBuffer.OutputFileName=obj_member_extension(
                            MemberName2?MemberName2:MemberName1,cmd.OutputType);
                    else MemberBuffer.OutputFileName=MemberBuffer.SetFileNameExtension(MemberBuffer.FileName);''')
    text = replace_once(text, 'name = StripMemberName((char*)(member->OutputFileName));', '''
        name=(char*)member->OutputFileName;
        if (cmd.OutputType==FILETYPE_COFF || cmd.OutputType==FILETYPE_ELF) {
            if (!obj_member_name(name,strlen(name))) { err.submit(2510,name); return; }
        } else name=StripMemberName(name);''')
    # A slash in a short header is an end marker to GNU and LLVM tools.
    text = replace_once(text, 'if (NameLength < 16) {',
                        "if (NameLength < 16 && !strchr(name,'/')) {")
    text = replace_once(text, '    if (GetDataSize()) FixNames();', '''    if (GetDataSize()) FixNames();
    ObjImportPlan imports;
    if (!err.Number() && FileType==FILETYPE_LIBRARY && cmd.OutputType==FILETYPE_COFF &&
        cmd.SymbolChangesRequested() && !(cmd.LibraryOptions & CMDL_LIBRARY_EXTRACTMEM) &&
        !ObjArchive(*this).plan(imports)) return;''')
    text = replace_once(text, '                MemberBuffer.Go();                   // Do required conversion',
                        '''                if (imports.active) {
                    if (!imports.rewrite(MemberBuffer)) return;
                } else MemberBuffer.Go();''')
    text = replace_once(text, '        // Make output library', '''
        if (!imports.check(StringBuffer,StringEntries)) return;
        // Make output library''')
    text = replace_once(text, '    // Get public string table\n    switch(member->GetFileType())',
                        '''    if (obj_member_names(*member,{StringBuffer,StringEntries,mindex})) return;
    switch(member->GetFileType())''')
    # UNIX ar padding is outside the member. Including it as data changes
    # odd-length BigObj files every time they are inserted into a library.
    text = replace_once(text, 'NameAfter + RawSize + AlignmentPadding);',
                        'NameAfter + RawSize + (cmd.OutputType==FILETYPE_MACHO_LE?AlignmentPadding:0));')
    text = replace_once(text, '    // Remove any spaces or other illegal characters\n    for (i = 0; i < nlen;',
                        '''    if (nlen<0) nlen=len;
    // Remove any spaces or other illegal characters
    for (i = 0; i < nlen;''')
    # Shell sort is unstable. Keep the same provider order in the
    # Windows sorted index as in the first, unsorted linker member.
    text = replace_once(text, 'j >= 0 && strcmp(strkey, StringBuffer.Buf() + Table[j].String) < 0; j -= gap) {',
                        '''j >= 0; j -= gap) {
                int order=strcmp(strkey,StringBuffer.Buf()+Table[j].String);
                if (order>0 || (!order && key.Member>=Table[j].Member)) break;''')
    # A GNU name ends in "/\\n". GetModuleName must return a terminated
    # copy before the duplicate-symbol warning grows LongNamesBuffer.
    text = replace_once(text, '''if (NameIndex < LongNamesSize) {
                    return LongNamesBuffer.Buf() + NameIndex;''', r'''if (NameIndex < LongNamesBuffer.GetDataSize()) {
                    static char label[256];
                    const char *p=LongNamesBuffer.Buf()+NameIndex;
                    uint32 left=LongNamesBuffer.GetDataSize()-NameIndex, n=0;
                    while (n<left && p[n] && p[n]!='\n') n++;
                    if (n && n<left && p[n]=='\n' && p[n-1]=='/') n--;
                    if (n>=sizeof label) return "?";
                    memcpy(label,p,n);
                    label[n]=0;
                    return label;''')
    return text


def patch_unit(name, text):
    if name == 'error.cpp':
        return replace_once(text, '   {2600, 2,', '''   {2508, 2, "Cannot preserve COFF import or reference while renaming %s"},
   {2509, 2, "COFF import name conflicts with another definition: %s"},
   {2510, 2, "Invalid or overlong archive member name: %s"},
   {2511, 2, "Cannot read valid x86-64 thin archive member: %s"},
   {2512, 2, "Conflicting thin archive output: %s"},
   {2513, 2, "Invalid thin archive member offset %u in %s"},
   {2600, 2,''')
    if name == 'cmdline.cpp':
        # -lib defaults to basenames of disk files. An explicit
        # -la:file:member instead names an entry inside the archive.
        text = replace_once(text, 'CLibrary::StripMemberName(Sym.Name1);',
                            '''if (membername==filename) CLibrary::StripMemberName(Sym.Name1);
    else if (!obj_member_name(Sym.Name1,strlen(Sym.Name1))) {
        err.submit(2510,Sym.Name1); return;
    }''')
        # A suffix rule can be longer than an unrelated short member name.
        return replace_once(text, '== SYMA_CHANGE_SUFFIX && strcmp(oldname+onlen-n1len,',
                            '== SYMA_CHANGE_SUFFIX && onlen>=n1len && strcmp(oldname+onlen-n1len,')
    if name == 'library.cpp':
        return library(text)
    if name == 'main.cpp':
        text = replace_once(text, '   if (cmd.OutputType == CMDL_OUTPUT_DUMP) {', '''
   if (cmd.DumpOptions && (cmd.LibraryOptions & CMDL_LIBRARY_EXTRACTMEM) &&
       obj_special_dump(*this)) return;
   if (ObjImport::matches(*this)) {
      if (cmd.DumpOptions) obj_special_dump(*this);
      else if (cmd.OutputType!=FILETYPE_COFF ||
               (cmd.DesiredWordSize && cmd.DesiredWordSize!=WordSize)) err.submit(2507,FileName);
      else if (cmd.SymbolChangesRequested()) {
         ObjImportPlan one;
         if (one.scan(Buf(),GetDataSize())) one.rewrite(*this);
      }
      return;
   }
   if (cmd.OutputType == CMDL_OUTPUT_DUMP) {''')
        text = replace_once(text, '// Conversion from ELF to COFF', '''// Conversion from ELF to COFF
            if (WordSize==64 && ObjWideCoff::needed(*this)) {
               ObjWideCoff wide;
               if (!wide.convert(*this)) err.submit(2110);
               break;
            }''')
        text = replace_once(text, '// Make changes in ELF file\n            if (cmd.SymbolChangesRequested())',
                            '''// Make changes in ELF file
            if (WordSize==64 && ObjWideCoff::needed(*this)) {
               if (cmd.SymbolChangesRequested()) err.submit(2500);
               break;
            }
            if (cmd.SymbolChangesRequested())''')
        text = replace_once(text, '''// No conversion. Modify file
            if (cmd.DebugInfo''', '''// No conversion. Modify file
            if (obj_wide_input(Buf(),GetDataSize()) || obj_big_member(*this)) {
               if (cmd.SymbolChangesRequested() || cmd.DebugInfo==CMDL_DEBUG_STRIP ||
                   cmd.ExeptionInfo==CMDL_EXCEPTION_STRIP) err.submit(2500);
               break;
            }
            if (cmd.DebugInfo''')
        return replace_once(text, '''case FILETYPE_ELF:
            COF2COF();''', '''case FILETYPE_ELF:
            if (obj_wide_input(Buf(), GetDataSize())) {
               ObjWideElf wide;
               if (!wide.convert(*this)) err.submit(2110);
               break;
            }
            COF2COF();''')
    if name == 'containers.cpp':
        text = replace_once(text, 'if (strncmp(Buf(),"!<arch>",7) == 0)',
                            'if (strncmp(Buf(),"!<arch>",7) == 0 || strncmp(Buf(),"!<thin>",7) == 0)')
        text = replace_once(text, 'static char name[MAXFILENAMELENGTH+8];',
                            '''static char paths[2][MAXFILENAMELENGTH+8];
    char *name=paths[!!(FileType & (FILETYPE_LIBRARY|FILETYPE_OMFLIBRARY))];''')
        return replace_once(text, 'uint32 namelen = FileName ?', '''
    if (ObjImport::matches(*this)) {
        ObjImport item;
        if (!item.read(Buf(),DataSize)) { err.submit(2500); return 0; }
        WordSize=item.wordSize;
        return FileType=FILETYPE_COFF;
    }
    bool keepCoff=(cmd.InputType==FILETYPE_LIBRARY || cmd.LibraryOptions) &&
                  (cmd.OutputType==FILETYPE_COFF || cmd.OutputType==FILETYPE_LIBRARY ||
                   cmd.DumpOptions);
    if (obj_wide_input(Buf(), DataSize) || (keepCoff && obj_big_member(*this))) {
        if (cmd.OutputType!=FILETYPE_ELF && !keepCoff) {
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
    # Inspect -lx destinations in FixNames without using SymbolChange,
    # which would mark a member as extracted before the write happens.
    cmdline = replace_once((source/'cmdline.h').read_text(), '   int  SymbolIsInList(', '''
   const char *ExtractTarget(const char *name) {
      if (DumpOptions || !(LibraryOptions & CMDL_LIBRARY_EXTRACTMEM)) return nullptr;
      if (LibraryOptions==CMDL_LIBRARY_EXTRACTALL) return name;
      int i;
      if (!SymbolBinSearch(name,SymbolList.GetNumEntries(),&i)) return nullptr;
      const SSymbolChange &entry=((const SSymbolChange *)SymbolList.Buf())[i];
      if (entry.Action!=SYMA_EXTRACT_MEMBER) return nullptr;
      return entry.Name2?entry.Name2:name;
   }
   int  SymbolIsInList(''')
    stdafx = replace_once(stdafx, '#include "cmdline.h"', cmdline)
    files = re.findall('"([a-z0-9]+[.]cpp)"', (source/'Tupfile.lua').read_text())
    if set(files) != {p.name for p in source.glob('*.cpp')}:
        raise ValueError('Objconv module list has changed')
    # Amalgamation enables template inlining without an external C++ linker.
    # Two source files originally define the same translation-unit local table.
    parts = [(APP/'platform.cpp').read_text(), stdafx, (APP/'coff64.inc').read_text(),
             (APP/'wide-elf.inc').read_text(), (APP/'wide-coff.inc').read_text(),
             (APP/'archive.inc').read_text()]
    for name in files:
        if name == 'omf2cof.cpp':
            parts.append('#define OMFAlignTranslate OMFTablePrivate')
        parts.append(f'#include "{name}"')
        if name == 'omf2cof.cpp':
            parts.append('#undef OMFAlignTranslate')
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)/'objconv.cpp'
        path.write_text('\n'.join(parts)+'\n')
        for name in ('main.cpp', 'library.cpp', 'containers.cpp', 'coff.cpp', 'cof2asm.cpp',
                     'cof2elf.cpp', 'elf2cof.cpp', 'error.cpp', 'cmdline.cpp'):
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

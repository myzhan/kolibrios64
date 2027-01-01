# Objconv for KolibriOS64

The generator compiles the original Objconv 2.52 C++ sources from the adjacent
KolibriOS tree. It applies the K64 adapters in a temporary directory, leaving
the upstream sources intact. Use the repository root for these commands.

```
python3 -B tools/gen-objconv.py
python3 -B tools/gen-objconv.py --check
mkdir -p build/user-objconv
INCLUDE="$PWD/../fasm2/include" ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64 \
    "-iInclude 'fasm2.inc'" user/objconv/objconv.asm build/user-objconv/objconv.bin
python3 -B tests/stage2-desktop/check-objconv.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objconv-large.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objconv-bigobj.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-extended.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-archive.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-imports.py --bin-dir build/fasm2 --require-llvm
```

The AMD64 COFF reader handles extended relocation counts in conversion,
disassembly and dumps. ELF64 to COFF emits the overflow flag and count record
for sections with over 65,535 relocations. The guest regression checks all
65,536 target names, offsets and 64-bit addends across a round trip.

For AMD64 COFF and BigObj v2 inputs, `-felf64` supports section
numbers above 32,767. The C++ adapter uses 32-bit maps and contiguous buffers
when section or relocation counts can exhaust the original index space.
ELF counts at or above 0xff00 use section zero. High symbol references use
`SHN_XINDEX` and `.symtab_shndx`, keeping ABS and COMMON distinct from
sections with the same numeric indices. Renaming, defined weak aliases,
COMDAT selection ANY and associative members retain their references.
The wide path converts ADDR64, ADDR32 and REL32 through REL32_5 to ELF RELA.
ADDR32NB needs an explicit image base. Unrepresentable COMDAT policies,
unsupported fixups, invalid symbol references and overlapping data or fixup
fields fail before writing the output.

For x86-64 relocatable ELF files with more than 32,767 section
headers or extended section indices, `-fcoff64` emits AMD64 BigObj v2.
The adapter reads extended section counts and name-table indices from
section zero. It validates the symbol index companion table and remaps the
retained sections, symbols and relocations to 32-bit BigObj indices.
Long names use the COFF string table. Section definitions include the high
half of the parent number for associative COMDATs. A COMDAT signature must
be defined at the start of its primary member. The key becomes an external
symbol with selection ANY, and other data or code members follow that key.
Defined weak symbols outside the key use a weak external with a defined
fallback. Undefined weak references, TLS, compressed data, GOT relocations
and unsupported section groups are rejected.

The reverse conversion supports ELF REL and RELA with absolute 64-bit,
32-bit, PC32 and PLT32 fixups. COFF holds addends in the relocated fields
and measures REL32 from the end of the displacement. ELF 32 and 32S share
COFF ADDR32, and PC32 and PLT32 share REL32. Round trips therefore restore
32S and PC32 respectively. Common symbols retain their size. COFF does not
encode their ELF alignment separately.

Wide conversion requires no optional BigObj metadata, at most 64 MiB each
for input and output, and sufficient guest memory for intermediate tables.
Other operations retain the original signed 16-bit section model. Small
BigObj files with trailing symbols are compacted in memory for those paths.
Auxiliary records that would lose nonzero payload are rejected. Ordinary
small ELF inputs continue to use standard COFF headers.

The same conversions work on members of ordinary static libraries. These
guest commands create a Windows library, rename a symbol while converting
its members to ELF, then convert the archive back to COFF.

```
objconv -fcoff64 -lib /source.lib /large.obj /helper.obj
objconv -felf64 -nr:oldname:newname /source.lib /lib/result.a
objconv -fcoff64 /lib/result.a /result.lib
```

Objconv processes members in archive order and rebuilds public symbol
indices after conversion. GNU archives get a big-endian directory.
Windows libraries also get the sorted little-endian directory. The
reader understands GNU 32- and 64-bit directories, Windows linker members,
GNU and Windows long names, and BSD inline names. Directory offsets and
member boundaries are checked before conversion, including either byte
order of BSD ranlib maps.

ELF64 and AMD64 COFF conversion preserves relative member paths from
`ar P`, including spaces, leading `./` and repeated basenames. Only the
last filename suffix changes. Paths use the long-name table even if
they fit in the header. The first and sorted Windows indices keep
duplicate definitions in the original member order.

```
ar rPc /chain.lib a/unit.obj b/unit.obj
objconv -felf64 /chain.lib /chain.a
objconv -fcoff64 /chain.a /round.lib
objconv -lx:b/unit.obj:/selected.obj /round.lib
objconv -ld:a/unit.obj /round.lib /smaller.lib
objconv -la:/extra.obj:new/unit.obj /smaller.lib /added.lib
```

Use the full stored name when selecting a member. Extraction defaults
to the basename in the current directory. Only an explicit destination
can select another directory. Conflicting extraction targets, including
aliases of the input archive, fail before writing. The `-lib` command
still adds input files by basename. The explicit `-ls` option requests
short names. Member names are limited to 255 bytes. Absolute paths,
parent or empty components, trailing dots or spaces (except intermediate
`.`), backslashes, colons and control bytes are rejected.

The archive test checks long names, both Windows indices and a KTCC
client whose reference requires loading an earlier archive member.
It also passes converted libraries to Clink and compares the resulting
AMD64 code with a direct link using LLVM's `lld-link` when available.

### GNU thin archives

```
ar rcsTP libs/objects.a a/unit.obj b/unit.obj
objconv -dh libs/objects.a
objconv -felf64 libs/objects.a objects.a
objconv -lx:a/unit.obj:chosen.obj libs/objects.a
ar rcST libs/refs.a a/unit.o b/unit.o
objconv -fcoff64 libs/refs.a objects.lib
```

Objconv reads external AMD64 COFF, BigObj and x86-64 ELF relocatable
objects and writes an ordinary self-contained library. It checks GNU
`/` and `/SYM64/` offsets against the proxy headers and rebuilds the
output indices from the current definitions. An input index is optional.
A `/nameOffset:headerOffset` proxy can select a member of an ordinary
library. Recursive thin references are unsupported.

External paths resolve relative to the containing archive, with
absolute paths and intermediate `..` components allowed within the
volume. Safe relative names retain their spelling. For other references
Objconv collapses dot components and drops leading root and parent
components. For example, `../a/unit.obj` becomes `a/unit.obj`. A nested
member retains its name inside the ordinary library. Use the labels shown
by `-dh` for member selection.

All external inputs must be present, including during selective
extraction. Each distinct file is read once using its current size.
Archive and extraction outputs that alias the input archive or any
referenced file are rejected. The thin library and each referenced
archive can have up to 4,096 members. The combined thin file and external
snapshots are limited to 64 MiB, as is the materialized input archive.

### Windows imports

Windows libraries can contain short COFF imports alongside ordinary
objects and BigObj v2. Use `-dh` to list member exports and the DLL,
ordinal or export alias. Selected imports can be extracted byte for byte.
Use `-felf64 -lx` to convert a selected object while leaving imports in
the source library.

```
objconv -dh /mixed.lib
objconv -lx:api.obj:/copy.obj /mixed.lib
objconv -felf64 -lx:large.obj:/large.o /mixed.lib
objconv -ld:api.obj /mixed.lib /smaller.lib
```

COFF output preserves short import records and rebuilds both symbol maps.
CODE and CONST entries publish both the linker name and its `__imp_`
symbol. DATA entries publish only the latter. A library can contain several
members named after the same DLL. Objconv rejects ambiguous extraction,
malformed import fields and conversion of import records into static ELF
objects. The import regression uses `llvm-dlltool` when available to check
libraries containing real descriptor objects.

To rename the public linker spelling while retaining the DLL entry point,
use `-nr` (exact name), `-np` (prefix) or `-ns` (suffix) on a COFF library.

```
objconv -fcoff64 -nr:open_file:client_open /mixed.lib /client.lib
objconv -fcoff64 -nr:__imp_value:__imp_count /mixed.lib /data.lib
```

A change to the public name updates its `__imp_` spelling and vice versa.
The tool scans all short records first so AMD64 COFF and BigObj callers
can precede their definitions. Ordinals, DLL names, hints and existing
export aliases survive a rename. Objconv keeps the original DLL spelling
using NAME, NOPREFIX or UNDECORATE wherever possible. Otherwise the new
record uses COFF EXPORTAS and requires a linker supporting this mode.
In a local LLVM 18 test, `lld-link` interpreted an EXPORTAS record as an
ordinal import. Use a compatible linker for this case. Both Windows indices are
rebuilt. Conflicting pairs, colliding public definitions and changes that
would require an additional thunk are rejected before saving the library.
Longer reference names require a trailing COFF string table. Edit an
existing library separately from adding or replacing its members.

The large tests use 512 MiB of RAM and disposable FAT volumes. The BigObj
test generates a real Windows AMD64 object with Clang, converts it in the
guest, and runs two KTCC clients. The function in that fixture takes no
arguments and returns an integer. Conversion does not adapt calling
conventions.

The extended ELF test converts Clang and KTCC objects to BigObj, verifies
headers and fixups, then round-trips the results through ELF. Its KTCC
clients exercise high symbol indices, a 65,536-entry relocation table and
duplicate Clang C++ template instances. Set `LLVM_BIN` to the directory
containing `llvm-readelf`, `llvm-ar`, `llvm-nm` and `llvm-readobj` if needed. Omit
`--require-llvm` to permit runs without these tools.

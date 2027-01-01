# Clink on KolibriOS64

This C port of `programs/develop/clink` combines i386 or AMD64 COFF
objects into one relocatable object for the same machine. Run `/PROGRAMS/CLINK.BIN` or
`/SYS/DEVELOP/CLINK`. The default destination is `a.out.obj`.

```text
clink -v /refs.obj /defs.obj -o /joined.obj
clink --no-undefined /joined.obj /other.obj -o /ready.obj
ar rcs /example.a /ready.obj
```

## Build the original Clink inside KolibriOS64

`upstream/` contains byte-for-byte copies of `main.c`, `cdict/cdict.h`,
`cvec/cvec.h` and `epep/epep.h` from `programs/develop/clink` at KolibriOS
revision `8d5545ae78b17a01ba5580f8ea35e7a8e899e357`. The three header
libraries share the MIT notice in `upstream/LICENSE`. The desktop image
installs these files under `/KOLIBRIOS/DEVELOP/TCC/CLINK/`.

Place a pair of ordinary i386 COFF objects at `/a.obj` and `/b.obj`.
The first command follows the original `test.bat` and writes
`a.out.obj` in the current directory. The next two commands build a
reusable 64-bit Clink executable and run it with verbose logging.

```text
run -c tcc -Werror -run /kolibrios/develop/tcc/clink/main.c /a.obj /b.obj
run -c tcc -Werror /kolibrios/develop/tcc/clink/main.c -o /stock
run -c /stock -v /a.obj /b.obj -o /joined.obj
```

The original program always writes an i386 COFF header. Use ordinary
i386 object inputs with matching section order. It concatenates section
payloads without alignment padding and copies LLVM address-significance
bytes without updating their symbol indices. For the original sample
objects, `_main` begins at byte 10 in the combined `.text` section.
The preinstalled `/SYS/DEVELOP/CLINK` places it at byte 16 and updates
`.llvm_addrsig` to refer to `_f`.

Use a fresh output path with the original program. It opens the output
before checking all relocation targets and can leave an incomplete file
when a symbol is missing. The preinstalled linker's `--no-undefined`
option checks those references and preserves the previous output on error.
The library, AMD64 and BigObj features below apply to the preinstalled
`clink.c` port.

## Static libraries

The original SDK builds an i386 MS COFF archive in
`contrib/sdk/sources/sound/Makefile`. The SDL demo and TinyPy use
`-lsound`. Clink accepts that archive before the TCC build converts it
to ELF32. For a caller that references `_PlayBuffer@8`, these commands
link the buffer functions and their sound service handle definitions.

```text
clink -v --no-undefined /client.obj -L/libs -lsound -o /partial.obj
clink --no-undefined /client.obj /libs/libsound.a -o /partial.obj
clink --no-undefined /client.obj -L /libs -l:sound.lib -o /partial.obj
```

Each `-L` adds a search directory. Clink tries them in command order and
then the current directory. Use `-lname` for `libname.a` and `-l:filename`
for an exact file name. A library is searched at its position on the
command line. Put the referring object first, or repeat a library if
later objects need additional definitions.

The linker reads or builds an in-memory index and includes only members needed by
ordinary external relocations. References from included members can
select earlier or later members of that library. Unused declarations
and weak aliases alone do not trigger a search. Existing definitions,
including COMMON, satisfy references. Verbose output lists each selected
member. No member is extracted to disk. Clink writes a relocatable COFF
object for the next link step.

Clink accepts GNU 32-bit and 64-bit symbol directories, Windows libraries
with both linker members and BSD/Darwin archives with inline or extended
`#1/length` names. It reads both byte orders of `__.SYMDEF` and
`__.SYMDEF_64`, including their `SORTED` variants.

For a library created with `ar rcS`, Clink scans the symbol tables of
matching COFF and BigObj members without writing an index to the archive.
Non-object data and other CPUs are skipped. If two members offer the same
name, the first provider in the directory or scan wins. If both members
are required for different names, the normal duplicate-definition and
COMDAT rules apply. A malformed index, a selected member missing its
advertised definition or a broken candidate symbol table fails the link.

Clink preserves relative directory names from `ar P`, including spaces,
leading `./` and repeated basenames. It identifies members by header
offset and uses the full `archive(member)` spelling for private symbols,
verbose selection and link diagnostics. In regular archives these paths
are labels only. Absolute
names, empty or parent components, trailing spaces or dots (except
intermediate `.`), backslashes, colons and control bytes are rejected.
GNU and Windows long-name references must start at a record boundary.
Each archive may contain up to 4,096 members with names up to 255 bytes
and 1,048,576 index entries. The input byte budget includes the complete
archives. Only selected members count toward the module limit.

### GNU thin archives on AMD64

```text
ar rcsTP libs/libthin.a a/unit.obj b/unit.obj
clink -v --no-undefined root.obj -Llibs -lthin -o merged.obj
ar rcsT libs/wrapped.a normal.a
clink --no-undefined root.obj libs/wrapped.a -o merged.obj
```

Clink resolves external references relative to the directory containing
the thin archive. Absolute paths remain absolute. Intermediate `..`
components can reach a sibling directory within the volume. All proxy
paths are checked for conflicts with the output before opening any
external file, including unused references. Self references are rejected.

With a GNU `/` or `/SYM64/` index, Clink opens only the files required
to resolve relocations. Without an index, it reads all referenced files
to build a transient symbol table. The current external file size takes
precedence over the size recorded by ar. External data counts toward the
64 MiB input limit. Within each thin archive, multiple references to a
file share a snapshot.

A `/nameOffset:headerOffset` proxy selects an object from an ordinary
external archive. Clink checks the header boundary and uses
`thin.a(normal.a(member.obj))` in diagnostics and private labels.
Recursive thin containers are unsupported. Refresh the index with ranlib
when symbols change. Rebuild the thin archive if the containing library
moves any referenced member header.

## Object handling

- The default preserves unresolved declarations for further linking.
  Use `--no-undefined` for the original Clink check on relocations. This
  reports each missing target once. A weak alias follows its fallback.
  An unused declaration alone does not prevent output.
- `-v`, `-verbose` and `--verbose` show inputs and the resulting format,
  section and symbol counts and byte size. Use `--` before paths beginning
  with a dash. The linker maps `_EXPORTS` to `EXPORTS`.
- Ordinary private static symbols and labels are qualified as
  `name@object`. Names containing `@` retain their spelling during
  another link. Section definitions and file records retain COFF names.
  Relocations bind by the input symbol index, including duplicate locals.
- Strong definitions take precedence over COMMON and weak entries. The
  linker remaps weak fallback and function-definition auxiliary indices.
  It supports COMDAT selection, associative sections and extended
  relocation counts. Absolute padding and AMD64 PAIR records keep their
  original fields. A PAIR requires a preceding SREL32.
- i386 inputs use their own relocation widths. These include DIR32,
  REL32, SECTION, SECREL and GNU byte and word fixups. An absolute
  R_PCRLONG retains its all-ones symbol index. The linker rewrites
  Clang's `.llvm_addrsig` symbol indices after coalescing definitions.
- BigObj v2 inputs can be mixed with ordinary COFF for the same CPU. The
  result uses BigObj if any input uses that format or if the output
  exceeds 65,279 sections. BigObj has 32-bit section numbers, 20-byte
  symbol records and a 56-byte header. Section associations keep both
  halves of the parent number. Use tools that understand BigObj when
  passing such output to another linker.

### AMD64 COFF line records

Clink preserves legacy COFF line-number tables on AMD64, including
BigObj. A zero-line record refers to a function's symbol-table index.
Subsequent six-byte records carry section-relative addresses. The
linker remaps each index, adds the aligned fragment offset to each
address and updates section headers and section-definition auxiliaries.
Discarded COMDAT contributions do not contribute line records.

Function-definition auxiliaries receive new file offsets, including
when an assembler used a table-relative offset or omitted the pointer.
The linker also remaps the tag and next-function indices, connects
`.bf` records across inputs and preserves the values of `.lf` and
`.ef`. A merged section may contain at most 65,535 line records.
Invalid markers, addresses outside the function, mismatched pointers
and overlapping regions fail before publication.

The original Clink writes zeroes for both line fields in `main.c`.
The native implementation follows the six-byte layout in
`upstream/epep/epep.h` and the line relocation and PE symbol rules in
`contrib/toolchain/binutils/bfd/cofflink.c`. This handles the classic
COFF table separately from modern CodeView or DWARF section contents.

The input files together may total 64 MiB. The output workspace also
holds 64 MiB, including space for symbols before coalescing. Up to 256
modules, 262,144 input sections, and 1,048,576 input symbol records
including auxiliaries are supported. Names are limited to 4,095 bytes.
The linker reserves private address space and touches pages on demand.
Publishing uses one filesystem transaction. A failed link leaves the
previous destination intact. Input paths and the destination are compared
with ASCII case folding and dot-component removal. Avoid filesystem aliases
such as a long name and its 8.3 spelling.

Objects and selected library members must be relocatable COFF.
PE executables, short import records, anonymous metadata, i386 line tables,
and auxiliary types other than file, section, function definition,
AMD64 function markers and weak external remain unsupported.

## Build and verify

Regenerate Clink from C, run the fasm2 application build
and execute the guest checks from the project root.

```sh
python3 -B tools/gen-coff-tools.py --tool clink
python3 -B tools/gen-coff-tools.py --tool clink --check
python3.12 -Bu tests/stage2-desktop/check-ktcc-clink.py --bin-dir build/fasm2 --require-upstream
python3.12 -Bu tests/stage2-desktop/check-clink.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-clink-i386.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3.12 -Bu tests/stage2-desktop/check-clink-archive.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3.12 -Bu tests/stage2-desktop/check-obj2def.py --bin-dir build/fasm2
```

The KTCC test compiles the installed original source on a private FAT32
volume. It checks the three upstream i386 examples and a pair of fasm2
objects with code and data relocations, long names and `_EXPORTS`.
It also checks duplicate and unresolved symbols. Omit `--require-upstream`
to allow Clang to build equivalent C fixtures without a reference checkout.

The dedicated test runs Clink and archive tools in a private QEMU guest. It checks a
data section over 9 MiB, high symbol and section indices, mixed COFF
formats, cross-object references and failure protection. It also follows
AMD64 objects through `ar rPcS`, ranlib, objcopy symbol renaming and
strip, checking path preservation, duplicate providers and relocations.
The same test links thin archives made by the guest ar and, if available,
by `llvm-ar`. It covers absent dormant objects, changed file sizes,
nested ordinary archives and output protection.
It checks AMD64 line tables after repeated links, mixing ordinary
objects and BigObj, archive extraction and COMDAT selection. The
boundary cases include 65,535 records and a rejected merged overflow.
Set `LLVM_BIN` to run additional host checks with `llvm-readobj` and
compare the final AMD64 code with a direct link using `lld-link`.

The i386 test links the original `programs/develop/clink/test` objects,
indexes a library in the guest, and compares the final x86 code produced
by `lld-link` with a direct link. Omit `--require-upstream` to allow
equivalent Clang-generated fixtures when the original tree is absent.

The archive test assembles the original SDK sound wrappers with fasm2,
builds indexed and unindexed GNU archives and a Windows library in the
guest, and reads BSD and Darwin archives produced by `llvm-ar` when
available. LLD checks the final linked code against explicit object
inputs. Additional cases cover
AMD64, BigObj, circular dependencies, backward references, long names,
search order, malformed indices and destination protection.

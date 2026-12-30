# Clink on KolibriOS64

This C port of `programs/develop/clink` combines i386 or AMD64 COFF
objects into one relocatable object for the same machine. Run `/PROGRAMS/CLINK.BIN` or
`/SYS/DEVELOP/CLINK`. The default destination is `a.out.obj`.

```text
clink -v /refs.obj /defs.obj -o /joined.obj
clink --no-undefined /joined.obj /other.obj -o /ready.obj
ar rcs /example.a /ready.obj
```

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

Thin archives and member paths containing directories are unsupported.
Each archive may contain up to 4,096 members with names up to 255 bytes
and 1,048,576 index entries. The input byte budget includes the complete
archives. Only selected members count toward the module limit.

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
PE executables, short import records, anonymous metadata, line number tables,
and auxiliary types other than file, section, function definition and weak
external remain unsupported.

## Build and verify

Regenerate Clink from C, run the fasm2 application build
and execute the guest checks from the project root.

```sh
python3 -B tools/gen-coff-tools.py --tool clink
python3 -B tools/gen-coff-tools.py --tool clink --check
python3.12 -Bu tests/stage2-desktop/check-clink.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-clink-i386.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3.12 -Bu tests/stage2-desktop/check-clink-archive.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3.12 -Bu tests/stage2-desktop/check-obj2def.py --bin-dir build/fasm2
```

The dedicated test runs Clink and ar in a private QEMU guest. It checks a
data section over 9 MiB, high symbol and section indices, mixed COFF
formats, cross-object references and failure protection. Set `LLVM_BIN`
to run an additional host check with `llvm-readobj`.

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

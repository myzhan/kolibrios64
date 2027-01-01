# ar and ranlib for KolibriOS64

The original KolibriOS tree ships the console version of `ar` in
`programs/develop/binutils/bin`. Its README identifies a separate binutils-kex
fork as the source of those binaries. This native implementation covers the
archive operations needed by the x86-64 toolchain. It creates System V
archives, supports GNU thin archives and Windows COFF libraries, and can
edit existing BSD and Darwin archives.

## Guest commands

Run `ar` from Run or a terminal. The desktop image installs
`/PROGRAMS/AR.BIN` and `/SYS/DEVELOP/AR`.

```text
tcc -c /seed.c /very_long_answer_name.c
ar rcs /lib/libproof.a /seed.o /very_long_answer_name.o
ar tv /lib/libproof.a
tcc /main.c -L/lib -lproof -o /test.bin
term --exec /test.bin
```

The operation may start with a dash. Combine modifiers with it or use
separate dashed options before the archive name. Use double quotes for
paths with spaces.

| Operation | Effect |
| --- | --- |
| `r` | Replace members in place by basename, appending new names. |
| `q` | Append every input, including duplicate names. |
| `m` | Move existing members to the end in command-line order. |
| `d` | Delete the requested occurrences. Missing members cancel the update. |
| `t` | List names in archive order. The verbose listing adds byte counts. |
| `p` | Write the selected members' bytes to the attached console. |
| `x` | Extract to stored relative names below the working directory. |
| `s` | Rebuild the symbol map from the object members. |

For `t`, `p` and `x`, omitting names selects every member. Each explicit
name selects the first remaining occurrence by basename, or full name with `P`.
Repeated names select successive occurrences. The modifiers are `v` for
verbose output, `c` for quiet creation, `s` for indexing, `S` to omit the
index on write and `D` for deterministic headers. Updates rebuild the map
by default. The default deterministic mode stores zero timestamps and
owner IDs and uses mode 100644.

## Incremental updates and extraction dates

```text
ar rUc /lib.a /a/item.o
ar ru /lib.a /b/item.o
ar xo /lib.a item.o
```

`U` records modification times as Unix seconds using a UTC calendar.
New members have owner and group IDs zero and mode 100644. On rebuild,
retained members keep their stored time, IDs and mode. Use `sU` to retain
these fields while reindexing. The `ar` command gives index headers zero timestamps.
MRI scripts use deterministic output.

`ru` enables `U` and replaces a matching member only if its input is
strictly newer. An absent input is skipped only when the member already
exists in an ordinary archive. An update that skips all inputs leaves
the archive untouched unless an index change was requested. Use `u`
with `r` and omit `D`.

`xo` restores the modification time and access date of extracted members.
The FAT clock covers 1980 through 2107 and rounds odd seconds down.
A zero timestamp indicates an unspecified date. The extractor checks
all selected timestamps before writing any files. A filesystem error
while setting a date leaves the newly extracted contents in place.

## Windows COFF libraries

```text
ar --target=pe-x86-64 rcs /demo.lib /main.obj /implementation.obj
ar --target=pe-i386 rcs /legacy.lib /a.obj /b.obj
ar r /demo.lib /main.obj
ar s --target pe-x86-64 /existing.a
ranlib -tU /demo.lib
```

Use `--target=pe-i386` or `--target=pe-x86-64` with `r`, `q` or `s` to create a Windows
library or convert an ordinary 32-bit System V archive directory to the
two COFF linker members. The option changes the archive container and
leaves the format of the input objects intact. It requires an index and
cannot be combined with thin, BSD or 64-bit archive directories.

The first linker member lists big-endian header offsets in archive order.
The second stores little-endian offsets for all members, then one-based
member numbers sorted by symbol name. Duplicate names retain their input
order. Both directories are checked against each other before updates or
extraction. Long filenames in Windows libraries are NUL-terminated.
The usual archive naming rules apply. Use forward slashes for subdirectories.
Drive-qualified names and backslashes are rejected.

Existing Windows libraries retain both maps on update, including with
MRI `OPEN` and ranlib. The `S` modifier drops both maps. If all remaining
names fit inline, supply the target again when reindexing because the
unindexed archive has no Windows format marker.

## ranlib

The separate `ranlib` command follows `ranlib_main` in the original
`contrib/toolchain/binutils/binutils/ar.c`. It uses the same C archive
reader and index writer as `ar`.

```text
ranlib /first.a /second.a
ranlib -U @/libraries.rsp
ranlib -tU /first.a
ranlib -tD /second.a
```

By default, rebuild the map and set its timestamp to zero (`-D`). Use
`-U` for the guest RTC time in Unix seconds. The last setting wins.
Both settings retain the dates, owners and modes of ordinary members.
`-t` validates the existing directory and changes only the 12-byte
map timestamp in each linker member. This works even if the members of a thin archive are
offline. A full rebuild needs those files. Missing or invalid maps
fail in touch mode. A normal rebuild accepts an unindexed archive.

Response files and `--` are supported. A bad archive stays unchanged,
and the command continues with the other files. The process returns 1
if any archive failed or the command line was invalid, otherwise 0.

## Full member paths

By default, `r` and `q` store basenames. Add `P` to keep the supplied path
and compare the complete spelling, including case and any `./` components.
The modifier also applies to selection, occurrence counting and position
anchors. For example, these commands keep two distinct objects called
`unit.o` and move the second one ahead of the first.

```text
ar rPc lib.a a/unit.o b/unit.o
ar mPb a/unit.o lib.a b/unit.o
ar tP lib.a b/unit.o
ar xP lib.a a/unit.o
```

GNU archives use the `//` table for all paths, even short ones. BSD and
Darwin updates use extended names. Replacing a path member without `P`
stores the new input's basename. Ordinary archives can store absolute
paths for listing, printing and linking. Volume prefixes, backslashes,
empty components and parent references are rejected.
Use relative paths when the entire archive must pass through objcopy
or strip. Both tools keep relative paths and rebuild the symbol map
after rewriting the members.

Both `x` and MRI `EXTRACT` use the stored name even when selected by
basename. Parent directories must already exist. Before writing any
selected member, the tool checks for absolute paths, root device and
system aliases, symbolic links, missing directories and conflicting
names after ASCII case folding and dot removal. Repeated identical names
retain the usual extraction order. Use `xNP` to select an occurrence.
An extraction can replace an existing regular file. Choose a separate
working directory to keep the original inputs.

## Traditional System V member names

Use `f` for an archive consumer that only understands names stored in
the 16-byte member header. As in the original GNU binutils
`binutils/ar.c` and `bfd/elf64-target.h`, the first 15 bytes of the
basename precede the slash. The suffix can be lost. The host input path,
ELF bytes and symbol names stay intact.

```text
ar --target=elf64-x86-64 rcfS /fixed.a /a/native_dispatch_first.o
ar qfS /fixed.a /b/native_dispatch_second.o
ranlib /fixed.a
ar t /fixed.a
ar xfN 2 /fixed.a native_dispatch_second.o
```

Both entries are named `native_dispatch`. Their symbol map references
distinct member headers. Use `N` to extract or delete a particular copy.
`rf` compares the first 15 bytes of both basenames when replacing
members. For listing, printing, extraction, moves and deletion, `f`
shortens the requested name and compares it to the stored name. Use
`ar sf /archive.a` to convert all existing names and rebuild the map.
Every rewrite with `f` also shortens the retained names.

`--target=elf64-x86-64` explicitly selects the GNU archive format and
does not convert member bytes. The traditional name option requires a
regular GNU archive of basenames. Thin references, full paths, `P`,
BSD/Darwin and Windows formats are incompatible. A cut inside a UTF-8
character, a trailing space or dot, or a reserved name that would need
the GNU long-name table stops the update before commit.

## Response files

Use `@file` anywhere in the argument list to expand options and filenames
before parsing the operation. For example, the command `ar @/build.rsp`
can read the following text.

```text
rcs /lib/app.a
"/src/first module.o" /src/second.o
@/more.rsp
```

Separate words with whitespace. Single and double quotes group words,
and a backslash escapes the next byte. Nested files are resolved from
the working directory. As in GNU ar, an absent file leaves `@name` as
a literal operand. Cycles, unmatched quotes, dangling escapes, embedded
NUL bytes and empty arguments are errors. Archive writes, extractions
and MRI listings cannot replace a loaded response file.

The expanded command may contain 2048 arguments, each up to 4095 bytes.
Response files share a 1 MiB input limit, with up to 1999 expansions
and 32 levels of nesting. This allows lists larger than the guest
command-line buffer without a second shell or a generated script.

## Member order and duplicates

With `m` or `r`, give the position member before the archive path. Use
`a` to place operands after that member and `b` or `i` to place them
before it. This also moves an existing member during replacement.

```text
ar mb seed.o /lib/libproof.a very_long_answer_name.o
ar ra seed.o /lib/libproof.a /more.o /last.o
ar m /lib/libproof.a seed.o
```

Like the GNU binutils source in the original tree, each step looks up
the first matching position again. In the second command, `last.o`
ends up directly after `seed.o`, followed by `more.o`. The `b` and `i`
modifiers preserve argument order. A missing position means append. A missing
member to move or unreadable replacement cancels the entire update.

For `x` or `d`, the `N` modifier takes a positive decimal occurrence
number before the archive path. Provide one or more names. Each name
counts from one among its remaining matches in archive order. Repeating
the name with `N 2` selects the original second and third copies.

```text
ar q /notes.a /alt/info.txt /doc/info.txt
ar xN 2 /notes.a info.txt
ar dN 2 /notes.a info.txt
```

The tool checks every requested occurrence before extracting or deleting.
An invalid count, absent occurrence or conflicting position modifier
leaves the archive and extraction targets unchanged.

## GNU thin archives

Use `T` or `--thin` with `r` or `q` to create or update a thin archive.
As in the original binutils tree, switching formats on a nonempty archive
with these operations is an error. Other operations detect the format.

```text
ar rcsT lib/rel.a unit.o seed.o
ar t lib/rel.a
ar s lib/rel.a
ar rcs /normal.a /unit.o /seed.o
ar rcsT /nested.a /normal.a
```

- A thin archive stores a GNU directory, a `//` reference table and a
  header for each external member. `S` omits the directory. Relative
  arguments are rebased to the archive's directory, so the first example
  stores `../unit.o` and `../seed.o`. Absolute paths stay absolute.
- Adding a regular archive records each member's header offset in a
  `/nameOffset:headerOffset` proxy. Adding an existing thin archive
  flattens and rebases its references. Keep the original files and
  containing archives available. Rebuild the thin archive if a containing
  archive changes its member offsets. Use `s` to refresh the sizes and
  symbols of updated external objects.
- Member selection normally matches basenames. `P` matches full stored
  paths, e.g. `ar dP lib/rel.a ../unit.o`. `p` reads external bytes.
  Both `x` and MRI `EXTRACT` reject thin inputs. MRI `ADDLIB` copies
  the referenced bytes into ordinary members by basename. As in
  binutils `arsup.c`, `OPEN` followed by `SAVE` materializes a thin
  archive as a regular archive.
- Paths in the reference table are limited to 255 bytes and use forward
  slashes. The archive must not refer to itself. Missing inputs, invalid
  paths or invalid nested offsets abort the operation before commit.
  External member snapshots and temporary names share a 64 MiB
  staging area, including duplicates and replaced members.

## MRI librarian scripts

Run `ar -M` for an interactive console. Run `ar -M /build.mri` or
`ar -M </build.mri` to read a file directly. Commands are case
insensitive. Use spaces or commas to separate names, double quotes
around paths containing spaces, and a trailing `+` to continue a line.
An unquoted `*` or `;` starts a comment.

```text
CREATE /lib/app.a
ADDMOD /seed.o, /very_long_answer_name.o
ADDLIB /lib/support.a (helper.o, worker.o)
LIST
SAVE
OPEN /lib/app.a
REPLACE /alt/seed.o
DELETE helper.o
SAVE
DIRECTORY /lib/app.a /members.txt
END
```

- `CREATE` starts an empty archive and `OPEN` loads an existing one.
  `CLEAR` removes all staged members. `SAVE` builds the index, commits
  the archive and closes it. Another `OPEN` or `CREATE`, `END`, Esc and
  end of input discard any pending edits.
- `ADDMOD` prepends its files in the order written. A whole-library
  `ADDLIB` prepends each member in turn, reversing archive order. With a
  parenthesized list it prepends groups in the order written, reversing
  duplicate copies within each group.
- `DELETE` removes all matching copies. `REPLACE` updates every match
  by basename and appends a file when no match exists. `EXTRACT`
  writes the first matching member under its stored relative name.
- `LIST` shows the current staged archive and turns on verbose listing.
  `VERBOSE` toggles byte counts. `DIRECTORY archive [(members)] [file]`
  lists a saved archive on the console or writes the listing immediately.
  Selected groups are listed in reverse argument order, as in GNU MRI.
- The script and each archive are limited to 64 MiB each.
  A logical command line is limited to 4095 bytes. On error the process
  exits with status 1. Earlier saves, extractions and directory files
  remain in place.

## Format and limits

- Ordinary System V archives use two-byte member alignment, GNU long
  names in `//` and a big-endian 32-bit symbol directory in `/`.
  Editing a GNU archive with a 64-bit `/SYM64/` directory preserves its width.
- BSD and Darwin archives can have inline names or extended `#1/length`
  names. Updates write extended names with zero padding so each payload
  starts on an eight-byte boundary. The `__.SYMDEF` and `__.SYMDEF_64`
  directories retain their byte order, width and optional `SORTED` suffix.
  Sorted maps use bytewise symbol order and keep duplicates in archive
  order. The four directory names are reserved on BSD and Darwin.
- BSD ranlib has no byte-order marker. The reader checks both table
  lengths, every string offset and the corresponding member header
  positions in one byte order at a time. If both orders are valid,
  including an all-zero empty index, the writer uses little endian.
  The index byte order does not change the format of the object members.
- Darwin and BSD share an archive signature. When every record has an
  extended name and its payload starts and ends on an eight-byte boundary,
  the writer assumes Darwin. This includes some naturally aligned BSD
  archives. Darwin counts trailing newline padding as member data, so
  extracted bytes can include up to seven extra line feeds.
- MRI `OPEN` preserves the destination format, including across `CLEAR`.
  `ADDLIB` takes members from any supported format. `CREATE` starts a new
  System V archive. Removing an index with `S` also removes its byte order,
  width and sort information. Reindexing then uses an unsorted 32-bit map.
  An empty unindexed archive has no format marker beyond the signature
  and defaults to System V.
- Indexing accepts little-endian i386 ELF32 and x86-64 ELF64
  relocatable objects with ordinary or extended section numbers.
  Both architectures also support COFF, BigObj and short import
  objects. They can share an archive. The map contains defined external,
  weak, absolute and COMMON
  symbols. Local names, undefined references, unresolved weak aliases and
  auxiliary records are omitted. This follows the original GNU BFD rule
  for undefined `SEARCH_ALIAS` weak externals. LLVM 18 also indexes
  the alias itself. Plain data members contribute no symbols.
- For ELF32 and ELF64, section zero supplies extended section counts and section
  name table indices. The optional `SHT_SYMTAB_SHNDX` must link to the
  symbol table and contain one 32-bit word per symbol. Only symbols
  marked `SHN_XINDEX` can have a nonzero word. The word must name a
  real section at or above 0xff00, even for section numbers 0xfff1
  and 0xfff2. Direct 16-bit values at those two numbers still mean
  ABS and COMMON. Rebuilding validates all entries before publication.
- Standard COFF uses a 20-byte header and 18-byte records. BigObj v2
  uses a 56-byte header, 20-byte records and 32-bit section numbers.
  The reader validates the BigObj class ID, section ranges, long names,
  relocation targets, overflow counts and weak fallback chains.
  The relocation widths follow each member's machine type. For example,
  the original i386 Clink fixtures use four-byte DIR32 and REL32 fields.
  GNU i386 byte and word relocations are accepted. A decorated i386
  function such as `_copy@8` keeps that spelling in both linker members.
- Short imports contribute `__imp_name` to the archive map. Code
  and constant imports also contribute `name`. The public spelling is
  preserved for ordinal, name, no-prefix, undecorate and EXPORTAS
  records. Reindexing does not change the DLL name or export metadata.
- The indexer checks REL and RELA entries using the member's ELF
  class and preserves the original object bytes. It accepts relocatable
  i386 members for use with a 32-bit toolchain. It does not convert
  them into native code.
- PE executables, anonymous objects with additional metadata and Mach-O
  symbol indexing are outside this implementation.
- KTCC can selectively load ELF64 members from a mixed indexed archive.
  Keep its required symbols in ELF64 members and avoid `--whole-archive`
  on mixed input. Extract individual COFF objects before using Clink.
- The complete archive, including its index and headers, may be up to
  64 MiB, matching KTCC's object input limit. An archive can contain 4096
  members with stored names up to 255 bytes including directory components. A large member can participate
  in a partial link with `tcc -r`. The K64APP01 executable limits still
  apply to final links.
- The writer reserves a sparse layout for headers, symbol and name tables
  and padding. It streams member bytes directly from input snapshots
  into a single filesystem transaction. The destination volume needs
  free space for the new archive until commit. Inputs are read as raw
  bytes, including files with the KPCK signature.
- The reader checks member lengths, padding, long-name references, symbol
  strings and index targets before extraction or editing. An invalid map
  causes an error even with `s`. Updating a library stages the complete
  replacement before commit.
  Extraction commits each output separately and rejects an output with
  the archive's own basename.

## Build and check

`ar.c` is the source of the archive operations. `tools/gen-ar.py` uses
Clang and the shared native C conversion tool to produce `core.inc`.
The fasm2 build assembles it together with the console entry and syscall
adapter in `ar.asm`. The `ranlib.asm` entry selects the index command.
Regenerate the include after editing C, then run the
normal desktop build before the guest regression.

```sh
python3 -B tools/gen-ar.py
python3 -B tools/gen-ar.py --check
python3.12 -Bu tests/stage2-desktop/check-ar.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-large.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-xindex.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-mri.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-coff.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-i386.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3.12 -Bu tests/stage2-desktop/check-ar-windows.py --bin-dir build/fasm2 --require-llvm
python3.12 -Bu tests/stage2-desktop/check-ar-bsd.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-thin.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-paths.py --bin-dir build/fasm2
python3.12 -Bu tests/stage2-desktop/check-ar-times.py --bin-dir build/fasm2 --require-llvm
python3.12 -Bu tests/stage2-desktop/check-ranlib.py --bin-dir build/fasm2 --require-llvm
```

The regression compiles two dependent objects inside the guest, builds an
unindexed library, generates its index and runs a KTCC program linked with
`-L` and `-l`. It also checks relative moves and replacements, physical
header offsets in the updated symbol map, numbered extraction and
deletion, and protection of existing files on invalid input.
The large-object regression archives a KTCC object over 9 MiB via
nested response files, checks the guest's partial link, runs a program
linked to another member, and compares the extracted bytes in the
guest and on the host. It also checks that an oversized update leaves
the prior archive intact.
The extended-index regression archives a Clang object with more than
65,536 sections, reindexes its KTCC partial link, runs the linked client
and checks that malformed updates leave the old library intact. Use
`CLANG` to choose the host compiler and `--require-llvm` to require
independent `llvm-ar` and `llvm-nm` comparisons.
The i386 regression can read the three original objects under
`../kolibrios/programs/develop/clink/test/`. It verifies their bytes and
public definitions, both Windows maps, BigObj sections, GNU relocation
widths and import libraries. With LLVM installed, lld-link resolves a
32-bit caller using the guest-reindexed library.

The COFF regression also builds fasm2 objects and runs Clink and KTCC
in the guest. It covers 65,536 BigObj sections and all five short import
name modes. Set `K64_COFF_CLANG`, `K64_COFF_DLLTOOL`, `K64_COFF_AR`
or `K64_COFF_LLD` to the corresponding Clang, llvm-dlltool, llvm-ar
or lld-link executable for additional interoperability checks on the host.

The Windows library test checks both maps independently and covers stale
indices, duplicate definitions, corrupt owner tables and MRI operations.
With `LLVM_BIN` set it also reindexes a real `llvm-lib` archive and checks
the regenerated maps with LLVM. When that directory includes Clang,
`lld-link` and `llvm-readobj`, the test links a client and verifies its imports.

The BSD regression runs the guest tools against mixed ELF and COFF archives,
checks both byte orders and links the edited archives with KTCC. It verifies
the big-endian words independently, including a byte count that fits either
order. It uses `llvm-ar` and `llvm-nm` for the native-order and GNU fixtures
when available. Set `LLVM_BIN` to their
directory and pass `--require-llvm` to require host interoperability checks,
or pass `--no-llvm` to use synthetic fixtures alone.
The thin regression accepts the same LLVM options and checks proxy offsets,
external file changes, cross-archive MRI operations, invalid inputs and
preservation of existing outputs.

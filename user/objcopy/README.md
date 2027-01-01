# Native objcopy and strip

The 32-bit distribution ships the console tools in
`programs/develop/binutils/bin`. Its README identifies the binutils-kex
fork. The C implementation here follows the option and section handling
in `contrib/toolchain/binutils/binutils/objcopy.c` for the native object
formats. It uses the KolibriOS64 console, demand-paged memory and transactional file API.
Both commands share one C core. The fasm2 entry files select the command.

## Use in the guest

Enter these commands in Run on a writable disk. Given a file `/asset`,
the first command creates an ELF64 relocatable object. The next two
commands change its section name and extract the bytes again.

```text
objcopy -I binary -O elf64-x86-64 /asset /asset.o
objcopy --rename-section .data=.rodata,alloc,load,readonly,data /asset.o /const.o
objcopy -O binary -j .rodata /const.o /out
```

The binary input path becomes part of the symbol name. Each character
outside the ASCII alphanumeric set becomes an underscore. Link `/asset.o`
with a C source file using `tcc /main.c /asset.o -o /main.bin`.

```c
extern const unsigned char _binary__asset_start[], _binary__asset_end[];
int main(void) {
    return _binary__asset_end == &_binary__asset_start[0];
}
```

The exported absolute symbol `_binary__asset_size` also holds the size.
When the input path is relative, the leading slash and its corresponding
underscore are absent.

## Target selection

Use `--info` to list the formats accepted by each command. `-F` or
`--target` sets the input and output together. A later `-I` or `-O`
overrides one side. The older names `--format`, `--input-format` and
`--output-format` select the same targets. For example,

```text
objcopy -F binary --output-target elf64-x86-64 /asset /asset.o
strip --target elf64-x86-64 -g --output-file /small.o /unit.o
objcopy -F pe-x86-64 --long-section-names=disable /wide.obj /short.obj
```

## Original i386 ELF32 objects

Both commands detect little-endian i386 ELF relocatables. Use
`-F elf32-i386` to require this format. A binary import can select it
with `-B i386` or `-O elf32-i386`. When both are given they must agree.

```text
objcopy -I binary -B i386 -O elf32-i386 /asset /asset32.o
strip -g -o /lean.o /old.o
objcopy --rename-section .text=.code /lean.o /code.o
ar rcs /lib.a /code.o /asset32.o
objcopy --redefine-sym legacy32=moved32 /lib.a /new.a
ranlib /new.a
```

For i386, the tools remap the upper 24 bits of each relocation's
`r_info` and keep implicit REL addends in the target bytes. RELA records
keep their explicit addends. Renaming a section also updates the names
of its relocation tables. Symbols and section addresses must fit in
32 bits. The normalized workspaces allow up to 1,048,576 sections and
2,796,202 symbols per object, including additions.

An archive can contain both i386 and x86-64 objects. The tools preserve
each member's architecture and rebuild an existing archive directory.
KTCC can pick native x86-64 definitions from such a library. It cannot
link i386 machine code into a native application. ELF class conversion
is unsupported.

## Linked i386 and x86-64 ELF images

The original Kobra build uses an i386 linker script to place its
`MENUET01` header at address zero. Use the following commands after
linking to produce the flat image and inspect the original debug data.

```text
objcopy -O binary /kobra.elf /kobra.kex
objcopy --dump-section .debug_info=/debug /kobra.elf
objcopy --extract-symbol /kobra.elf /map.elf
strip -g -o /lean.elf /kobra.elf
objcopy -S /lean.elf /release.elf
objcopy -O binary /release.elf /release.kex
```

Binary and firmware extraction use the load address of each selected
allocated section. Objcopy decodes ELF32 `PT_LOAD` records, applies the
section's displacement within its segment, and skips uninitialized BSS.
If all physical addresses in a multi-segment image are zero, it uses
the virtual addresses. Overlapping or out-of-range mappings fail before
writing. Shared images can be flattened without resolving dynamic
references.

Standalone i386 ELF32 and x86-64 ELF64 executables, position-independent
executables and shared objects support plain copies, DWARF compression
and decompression, debug stripping and full stripping. The entry address,
program headers and allocated section contents stay at their original
locations. Only the ELF header fields that locate and count the rebuilt
section headers change inside the preserved file prefix. Debug stripping
keeps static relocations
from a link with `--emit-relocs`, remapping the symbol indices while
preserving their absolute addresses. Full stripping drops static symbols
and relocations. Both modes retain the mapped dynamic symbol, string, hash,
version and relocation tables.

For an AMD64 executable and its library, use the same ELF64 target for
both. The first command keeps static link information. The second
retains the library's dynamic exports while dropping its static table.

```text
strip -F elf64-x86-64 -g -o /lean /program
objcopy -S /library.so /release.so
```

AMD64 accepts RELA and packed RELR dynamic relocations. The tools check
64-bit relocation sites against loadable segments, including BSS.
For a dynamic COPY relocation the symbol size determines the extent.
RELR address and bitmap records stay packed, and the original dynamic
symbol indices are preserved. Unsupported dynamic relocation widths and
AMD64 REL records stop the operation before a destination is replaced.

To distribute a linked i386 or AMD64 executable separately from its DWARF,
save the debug file first. Use the same steps for a PIE or a shared object.

```text
objcopy --only-keep-debug /program /program.dbg
objcopy -S --add-gnu-debuglink=/program.dbg /program /release
```

`strip --only-keep-debug -o /program.dbg /program` writes the same debug
file. Its program headers retain virtual addresses and memory sizes.
Allocated notes such as the build ID keep their contents. Other mapped
sections become NOBITS placeholders. The file stores symbols, DWARF and
static relocations for source lookups and is not an executable release.
The debug writer starts from a cleared buffer so discarded bytes do not
survive in segment padding. A note near the end of an image can still
leave a large zero-filled gap.

The release keeps its loaded contents and gains a non-allocated
`.gnu_debuglink` section. Use `--strip-debug` instead of `-S` to retain
ordinary symbols, or add the link to an already stripped image. Keep the
debug file beside the release under its original basename for lookups
with `llvm-addr2line`. A missing debug file, duplicate link or output
path colliding with the debug file stops the operation before writing.

To combine splitting and compression, compress the debug file before
computing the release's debug link. Recompressing the separate file
afterward would invalidate the checksum stored in the release.

```text
objcopy --only-keep-debug --compress-debug-sections /program /small.dbg
objcopy -S --add-gnu-debuglink=/small.dbg /program /release
objcopy --decompress-debug-sections /small.dbg /expanded.dbg
```

For Kobra, keep the release ELF with its debug file for address lookups.
The flat `MENUET01` output contains only the loaded bytes, so it excludes
the debug link and the ELF metadata.

```text
strip --only-keep-debug -o /kobra.dbg /kobra.elf
objcopy -S --add-gnu-debuglink=/kobra.dbg /kobra.elf /release.elf
objcopy -O binary /release.elf /kobra.kex
```

The program headers and segment data must precede the non-allocated file
contents and section header table. Load ranges must be ordered and
non-overlapping in both address spaces, except for the all-zero physical
address convention. Each allocated section must fit its load segment.
The tools reject changes to mapped symbol indices, address edits, arbitrary
section edits, byte transforms and archive-member rewrites of linked
images. Use `--dump-section` to save individual debug sections before
stripping.

The Kobra check assembles the original startup with fasm2 after translating
the data directives, then links a C probe using the original linker script.
Pass `--full-upstream` to link the original Kobra and framework C sources
instead. That fixture places read-only data after the startup text in a
temporary LLD script. Both links bind `end` to the script's `hEnd`.
The guest checks both stripping modes, static and dynamic relocations,
section contents and the flat image against LLVM without running i386 code.
The test also checks ELF32 program-header flags, DWARF verification and
source locations resolved by LLVM through the GNU debug link.

## Original i386 COFF objects

Both tools recognize Clink's 32-bit COFF objects and i386 BigObj v2.
Use `pe-i386` for relocatable inputs and `pei-i386` for linked PE32
images. The following commands rename a definition and its callers in
the original Clink test library.

```text
ar --target=pe-i386 rcs /clink.lib /a.obj /b.obj
objcopy -F pe-i386 --redefine-sym _f=_helper /clink.lib /edited.lib
strip -g -o /release.lib /edited.lib
```

Each member keeps its machine type and its original calling convention.
Use decorated spellings such as `_copy@4` for stdcall symbols. The tools
update the indices in i386 DIR32 and REL32 relocations, GNU byte and
word relocations, and Clang's `.llvm_addrsig` records. A byte transform
requires removing that metadata section first. Short import members
retain their original payload. Link i386 output with a 32-bit linker.

## SDK sound library conversion

The original `contrib/sdk/sources/sound/Makefile.tcc` assembles the
sound service wrappers as i386 MS COFF, archives them, then converts
the archive in place for the 32-bit ELF toolchain. With all the object
files and the upstream `symbols` map in the working directory, use
the original objcopy command.

```text
objcopy -O elf32-i386 --redefine-syms=symbols libsound.a
objcopy -I pe-i386 -O elf32-i386 --redefine-syms=symbols client.obj client.o
```

The converter accepts ordinary i386 MS COFF and i386 BigObj inputs.
It preserves section alignment, code, initialized data, zero-fill storage,
local and external symbols, absolute definitions and section references.
DIR32 maps to R_386_32. REL32 maps to R_386_PC32 after subtracting four
from the implicit addend to account for the different PC conventions.
The rename map applies to both definitions and references. An indexed
archive receives a new symbol directory with the converted offsets.
The operation preserves i386 instructions and calling conventions.
The result is intended for a 32-bit linker.

The intermediate image must fit 64 MiB and have fewer than 65,280
sections including relocation and string tables. PE images, COMDAT,
TLS, weak and common symbols, imports, CodeView, linker directives,
overlapping fixups and relocation kinds other than DIR32, REL32 and
padding are rejected. Perform section-file operations, byte transforms
and address edits separately. Use Objconv for x86-64 conversions.

The sound regression uses fasm2's proc32 macros with the original
18 assembly sources. It checks all 24 renamed functions and four handle
aliases, then links a probe with LLD and verifies the resolved addresses
without executing the original i386 code.

## COFF section names

For i386 and AMD64 COFF objects and BigObj, `--long-section-names=keep` (the
default) and `enable` store names longer than eight bytes in the string
table. The `disable` setting stores only the first eight bytes of the
final name, after renaming and prefixing. A leading slash cannot be
written in this mode because it denotes a string table reference.
Section definitions follow their headers, while independent symbol names
retain their full spelling. Truncation can produce duplicate section
names. References still use section indices. The switch belongs to
objcopy and has no effect on ELF members in mixed archives.

## PE executable headers

Objcopy can copy a linked x86 PE32 or PE32+ image or edit its subsystem,
stack and heap. The targets are `pei-i386` and `pei-x86-64` respectively.
Without an explicit target the input determines the output format.

```text
objcopy --subsystem windows:6.2 /console.exe /gui.exe
objcopy --stack 0x800000,0x2000 --heap 0x100000 /gui.exe
objcopy -F pei-x86-64 --subsystem efi-app:5.1 /loader.efi /new.efi
```

The subsystem accepts a number or its binutils spelling. The supported
values are `native` (1), `windows` (2), `console` (3), `posix` (7),
`wince` (9), `efi-app` (10), `efi-bsd` (11), `efi-rtd` (12), `sal-rtd`
(13) and `xbox` (14). The optional version sets a 16-bit major number
and optionally a 16-bit minor number. Stack and heap sizes are in bytes,
with the reserve first and optional commit second. Decimal, hexadecimal
and octal sizes are accepted. Each edited pair must fit the image word
size and commit must not exceed reserve. Omitted fields keep their values.

A plain copy preserves every byte. Header edits refresh the PE checksum
over the complete file, including any overlay. Editing an image with a
certificate table is rejected to protect its signature. These switches
apply only to standalone PE images with objcopy. Run header edits and
stripping as separate commands. Arbitrary section and symbol edits,
image rebasing and alignment changes are unsupported for linked PE output.

## AMD64 COFF line numbers

Ordinary AMD64 objects and BigObj can carry six-byte line records.
The zero-line records point into the symbol table, while the associated
function auxiliary contains a file offset back to the line table.
Following `bfd/coffgen.c`, both commands recalculate those references,
the section line count and the auxiliary indices after filtering or
inserting symbols. This also applies to members of static libraries.

```text
clink /caller.obj /functions.obj -o /joined.obj
objcopy --add-symbol alias=.text:6,global,function,before=need /joined.obj /named.obj
strip --strip-debug /named.obj -o /lean.obj
clink --no-undefined /lean.obj -o /ready.obj
```

Removing a function drops its own group of lines. As in the PE backend
of `bfd/coffcode.h`, `.bf`, `.lf` and `.ef` are debug symbols.
`-x` retains them for surviving functions, including a static function
kept with `-K`. Their names stay intact under `--prefix-symbols` even
when the input uses the string table for these short names. If a function
auxiliary has a zero tag and an immediately following `.bf` in the same
section, the writer records the association explicitly so that inserted
symbols cannot break it.

`-N .lf` removes just the count markers. `-N .bf` clears the function
tags and removes dependent `.lf` and `.ef` markers while preserving
the six-byte line records for each retained function.
Explicitly renaming these markers or transforming bytes with retained
line records is unsupported. `--strip-debug`, `--strip-unneeded`,
`--strip-all` and `--extract-symbol` remove the line records, function
debug auxiliaries and markers. The remaining relocations follow the new
symbol indices. Malformed references and overlapping line tables are
rejected before the output file is replaced, including when stripping.

## Stripping linked PE images

The original SDL tests use `strip -s` before extracting a flat program.
TinyPy and the SDK SQLite shell use `strip -S` in the same build step.

```text
strip -s /sdltest -o /sdltest
objcopy /sdltest -O binary
strip -S /tinypy
objcopy /tinypy -O binary
```

On unsigned i386 PE32 and AMD64 PE32+ images, `strip -S` and
`objcopy --strip-debug` drop DWARF and other debug sections, file records
and function debug auxiliaries. The remaining COFF definitions follow
the new section numbers. Full stripping (`strip -s`, `objcopy -S`) and
`--strip-unneeded` also remove the COFF symbols. Long live section names
such as `.eh_frame` still require a string table.

The tools preserve live section RVAs, file offsets and contents, including
PE imports, exports and base relocations. They clear holes from interior
debug sections and reclaim trailing debug data. The output retains the
overlay and gets a new checksum. Raw section data must be in file order,
followed by the COFF symbol and string tables when present. The tools
reject signed images, nonempty PE debug directories, COFF link fixups
and line tables, and edits that would remove the entry point or part of
a live data directory.

## Response files

Both commands expand `@file` before parsing options, including operands
following `--`. For example, `objcopy @/build.rsp /answer.o` accepts a
response file containing

```text
--redefine-sym origin=answer
"/objects/first build.o"
```

Use whitespace between arguments, single or double quotes for grouping,
and a backslash to quote the next byte. A quoted empty string supplies an
empty argument. Blank files supply none. Nested files are read relative
to the current working directory. If a named file is absent, the original
`@name` remains an operand.

Expansion accepts 1 MiB of combined input, 1,999 files, 32 levels of
nesting and 2,048 final arguments of at most 4,095 bytes each. Unclosed
quotes, dangling escapes, NUL bytes and inclusion cycles fail before
conversion. Primary outputs and section dumps cannot replace a response
file, including in a multi-input strip.

## Preserving file dates

```text
objcopy -pg /unit.o /slim.o
strip --preserve-dates -S /first.o /second.o
objcopy -pD /lib.a /clean.a
```

Both tools accept `-p` or `--preserve-dates`. Each primary output inherits
its input's access date and modification timestamp, including in-place
updates. The native filesystem interface provides one day of access
date precision and two seconds of modification time precision. This
option leaves creation times, attributes and separate section dumps
alone. Archive member metadata still follows `-D` or `-U`.

The tools read dates before consuming each input. They apply the saved
dates after committing its output. A failure to set the dates returns
an error and leaves the completed output in place.

## Reversing bytes and splitting ROM images

To reverse the byte order of each four-byte word, then keep its first
two bytes, run

```text
objcopy -I binary -O binary --reverse-bytes=4 -i4 -b0 --interleave-width=2 /rom /high
objcopy -I binary -O elf64-x86-64 -i4 -b2 --interleave-width=2 /rom /lane.o
```

The second command packages bytes 2 and 3 of each word without reversing
them. The generated resource end and size symbols reflect the extracted
length. Each selected section starts a new group. `--reverse-bytes` takes
a positive even decimal count that divides every selected section size.
Reversal takes place before extraction regardless of option order.

`-i N` or `--interleave=N` sets the stride. Bare `--interleave` defaults
to four. Supply the zero-based `-b N` or `--byte=N` within the stride.
`--interleave-width=N` defaults to one and must fit between this byte and
the end of the stride. An incomplete final stride yields only the bytes
present. When extracting a linked PE or ELF image to binary, the tool
divides each section's load address by the stride, fills gaps with zeros
and rejects overlapping slices.

Object output transforms ELF PROGBITS or initialized x86 COFF data.
Use `-S` to discard relocations and symbols before interleaving an
existing object. Retained relocations block both transforms, and retained
symbols block interleaving because their offsets may change. Short import
records, section additions or updates, and debug splitting cannot be
combined with byte transforms. A simultaneous `--dump-section` saves the
original bytes.

## Filling gaps and padding a ROM

```text
objcopy -O binary --gap-fill 0xff --pad-to 0x810000 /firmware.elf /rom
objcopy -I binary -O elf64-x86-64 --gap-fill 0xff --pad-to 4096 /asset /page.o
```

`--pad-to` is an exclusive end address. If the first selected byte in
the firmware loads at `0x800000`, the first command produces at least
64 KiB. It never truncates data. `--gap-fill` supplies one byte for both
internal gaps and trailing padding. It defaults to zero. A larger value
is truncated to its low byte with a warning. Decimal, octal and hexadecimal
arguments are accepted.

For padded binary output the tool resolves ELF64 load addresses from
`PT_LOAD` physical addresses and file offsets as in `bfd/elf.c`. It keeps
virtual addresses if multiple segments all have zero physical addresses.
It rejects ambiguous overlapping virtual segments, inconsistent file
ranges, overlapping output data, wrapping addresses and output over
64 MiB. PE images use ImageBase plus the section RVA. Interleaving
divides the load addresses first, so `--pad-to` refers to the output
address space. Relocatable input with all addresses zero uses the
existing aligned section order and starts at zero.

Padding an ELF resource built with `-I binary` adjusts both the end and
size symbols. The second command above makes the resource at least one
page long. Padding is limited to binary output and wrapping binary input
as an ELF resource. Apply section additions and updates separately.

## Placing sections

```text
objcopy --change-addresses 0x1000 --change-start 0 /tables.o /offset.o
objcopy --set-start 0x400000 --adjust-start 0x20 /tables.o /entry.o
objcopy -I ihex -O srec --adjust-vma -0x10000 /firmware.hex /low.s
objcopy --change-section-vma .data=0x2000 /tables.o /moved.o
objcopy -O binary --change-section-lma .boot=0x1000 --change-section-address .run=0x1800 --gap-fill 0xff /firmware.elf /rom
```

`--change-addresses` (alias `--adjust-vma`) adds a signed offset to the
input sections and the entry address. A matching section-specific rule
overrides the global adjustment for that section. `--change-start` (alias
`--adjust-start`) changes only the entry adjustment. As in the original
binutils source, each option replaces the adjustment it controls. The
last entry adjustment applies to the value from `--set-start`, or to
the original entry when no base was specified.

ELF64 relocatable objects and members can carry 64-bit entry addresses.
Intel HEX and S-record conversions require all data and entry addresses
to fit 32 bits. Binary output carries only bytes, so a global offset
affects placement and padding there. Neither command relocates code
or rewrites embedded pointers. An addition or subtraction that would
wrap is an error.

`--change-section-address` and its alias `--adjust-section-vma` change the
virtual address in ELF relocatable output or the load address when
extracting a binary. The more specific `--change-section-vma` requires
ELF output and `--change-section-lma` requires binary output. Use
`name=value` to place a section or `name+value` and `name-value` to move it
relative to its input address. Symbol values and relocation offsets stay
relative to the section. COFF and PE address edits require binary output.

Match the original section name even when also renaming it. Section
patterns support wildcards. Later patterns take priority. Setting and
adjusting the same pattern in one invocation is an error. A rule that
matches no retained section prints a warning unless disabled with
`--no-change-warnings` or `--no-adjust-warnings`. Address overflow,
underflow and overlapping binary slices stop the write. No relocation
is applied to raw bytes. Link code before making a ROM image.

## Intel HEX firmware

```text
objcopy -I binary -O ihex --change-section-lma .data=0x80000 --set-start 0x80000 /rom /rom.hex
objcopy -O ihex -j .text -j .data /firmware.elf /code.hex
objcopy -I ihex -O binary --gap-fill 0xff /rom.hex /restored
```

The HEX writer uses the binary section filters, load addresses and byte
transforms. It sorts nonempty sections, rejects overlaps and addresses
outside 32 bits, and leaves gaps sparse unless `--gap-fill` is present.
Give each section of an unlinked object a distinct load address. The
writer follows `bfd/ihex.c` for 16-byte lines, 64 KiB boundaries, type
02 segment and type 04 linear bases, types 03 and 05 for entry points
and CRLF line endings. A nonzero ELF or PE entry is carried over.
`--set-start` overrides it for HEX output, with zero suppressing it.
LLVM 18 rejects the BFD type 03 CS:IP encoding for some nonzero CS
values. Use `--set-start 0` when exchanging only data with that reader.

Explicit `-I ihex -O binary` accepts records 00 through 05, CRLF or LF
and either hex case. The lowest data address becomes file offset zero.
Missing bytes default to zero. `--gap-fill` and absolute `--pad-to` apply
when decoding. Each line must fit its 64 KiB window and pass the checksum.
Overlaps, duplicate start records, missing EOF and data after EOF are
errors. The 64 MiB file limit applies to the encoded file and to the
decoded binary. A sparse HEX file can describe a much wider address span.

## Motorola S-record firmware

```text
objcopy -I binary -O srec --change-section-lma .data=0x80000 --set-start 0x80000 /rom /rom.s28
objcopy -O srec --srec-forceS3 --srec-len 32 /firmware.elf /code.s37
objcopy -I srec -O binary --gap-fill 0xff /rom.s28 /restored
objcopy -I srec -O ihex /code.s37 /code.hex
objcopy -I ihex -O srec /code.hex /again.s37
```

The writer follows `bfd/srec.c` for the S0 header (up to 40 bytes of
the destination path), uppercase hexadecimal, CRLF and the ones'
complement checksum. The highest data address selects S1, S2 or S3,
with an S9, S8 or S7 entry record. A higher entry point widens both
records to preserve its address. Use `--srec-forceS3` to choose four
address bytes unconditionally. The default is 16 data bytes per line.
`--srec-len` clamps zero to one and large values to 252, 251 or 250
bytes for S1, S2 or S3 respectively.

The reader accepts an optional S0 header and optional S5 or S6 data
record count. It requires one termination record. It checks counts,
lengths, checksums, address bounds and overlapping ranges. S4 and
vendor symbol extensions are unsupported. Direct conversions between
Intel HEX and S-record sort the data by address and preserve sparse
gaps and entry addresses without materializing a flat image. Use
`--set-start` to override the entry. Text-to-text conversions support
up to 4,194,304 disjoint input runs within the 64 MiB file limit.

## Section files

These objcopy commands attach a resource to an object, save the old
contents while replacing them, then extract the new bytes.

```text
objcopy --add-section .extra=/asset --set-section-flags .extra=alloc,readonly /main.o /packed.o
objcopy --dump-section .extra=/old --update-section .extra=/patch /packed.o
objcopy --dump-section=.extra=/new /packed.o
```

Use the source section name for updates and dumps, including when using
`--rename-section`. A dump reads the unmodified input, even if the same
command updates or removes that section. With only dumps and no object
destination the input is left untouched. An explicit destination gets
a byte-for-byte copy in this case. Multiple dumps may use distinct paths.

New ELF sections default to non-allocated, read-only PROGBITS with byte
alignment. Use `alloc` for sections you plan to link with KTCC. Updates
preserve section identity, alignment, symbols and retained relocations.
They do not recalculate symbol sizes, offsets or addends. A replacement
must still cover each retained relocation field.

For AMD64 COFF and BigObj, new sections default to byte-aligned,
read-only initialized data. For example, attach bytes and publish a
section-relative symbol that other objects can reference.

```text
objcopy --add-section .resource.bytes=/asset --add-symbol asset=.resource.bytes:0,global /unit.obj /packed.obj
objcopy --update-section .resource.bytes=/patch --dump-section .resource.bytes=/old /packed.obj
```

Use `alloc,load,readonly,data` to request initialized read-only data
explicitly. `alloc` without `load` requests BSS and cannot carry a file.
Added names must be unique after prefixing or renaming existing sections
and applying any eight-byte truncation. The replacement must cover
retained symbol offsets, function ranges and relocation fields. Section
definitions get the new size and their stale checksum is cleared. Keep
the same length when replacing code or sections with line numbers.
BSS has no file contents. COMDAT and LLVM address-significance sections
can be dumped but cannot be replaced. Extract individual archive members
before dumping. Adds and updates apply to each supported member.

## Section name prefixes

Use `--prefix-sections` for the general prefix and `--prefix-alloc-sections`
to give allocated input sections their own prefix. For example, with
ELF64 input, this command emits `.run.code`, `.rela.run.code`,
`.run.bss` and `.meta.debug_info` if the corresponding sections exist.

```text
objcopy --prefix-sections=.meta --prefix-alloc-sections=.run --rename-section .text=.code /main.o /out.o
```

Selection, dumps and allocation checks use the input name and flags.
The prefix goes before the renamed section. An explicit empty
`--prefix-alloc-sections=` leaves allocated names alone. ELF symbol
and name tables retain their names, and an added section keeps the
name supplied to `--add-section`. ELF group membership, relocations
and symbols follow section indices even when names repeat. x86 COFF
static section definitions follow their headers unless the command
explicitly renames their symbols. Use `--prefix-symbols` separately
to change external names. Both section prefix options apply to
archive members and are exclusive to objcopy.

## COFF section flags

Use `--set-section-flags` on a COFF or BigObj object, or supply flags
after the new name in `--rename-section`. Both forms match the input
name. An explicit flag rule overrides a rename's flags.

```text
objcopy --rename-section .data=.rodata,alloc,load,data,readonly /data.obj /const.obj
objcopy --set-section-flags .text*=alloc,load,code,readonly /app.obj /code.obj
strip -g --set-section-flags .bss=alloc,readonly -o /lean.obj /app.obj
```

Use `alloc,load` for initialized sections and `alloc` alone for
uninitialized storage. The tools reject changes that would discard
bytes or require inventing contents for a nonempty BSS section. Edited
sections are readable and writable unless `readonly` removes write
access. `code` enables execution and `data` marks initialized data.
The COFF options `debug`, `share` and `noload` mark discardable
initialized data, shared memory and linker removal respectively.
Alignment, COMDAT ownership and retained relocations survive the edit.

## Adding ELF and COFF symbols

`--add-symbol name=[section:]value[,flags]` defines a zero-size symbol in
an ELF or x86 COFF relocatable output, including ELF objects created from
binary files.
Repeat the option to define several names. For example, publish a data
field eight bytes into the section and a constant representing its size.

```text
objcopy --add-symbol answer=.data:8,global,object --add-symbol word_bytes=8 /data.o /named.o
objcopy --add-symbol cursor=.data:0,local,before=answer /named.o /out.o
```

Omit the section for an absolute symbol. Values accept decimal, octal and
hexadecimal notation. Section offsets can reach the end of the section.
Use its final name after any renaming or prefixing. The added name is
literal. `before=identifier` refers to an original input symbol. ELF local
symbols always precede all nonlocals, so insertion order is preserved
within each binding partition.

With no flags, a symbol is global. With flags, it defaults to local unless
`global`, `export` or `weak` is present. The supported types are `function`
and `object`. Objcopy rejects duplicate definitions, unknown flags, missing
anchors and absent or ambiguous target sections. It builds symbol tables
for stripped inputs and creates an ELF extended section-index table when
the first high section gains a definition. In a library the same rules
apply to each member and an existing index is rebuilt.

For i386 and AMD64 COFF, including BigObj, absolute values range from
-2147483648 to 4294967295. Section names match the final spelling, even
when `--long-section-names=disable` truncates a name to eight bytes.
`function` sets the COFF function type. A weak definition uses a weak
external with an alias auxiliary pointing at a static `.weak.<name>`
fallback. Insertions preserve relocation targets, weak references and
LLVM address-significance entries, including references that need more
bytes after renumbering. Linked PE images and compact import records
cannot receive additional definitions.

## Symbol names

For an ELF or x86 COFF object, rename definitions and external
references together. For example, save these two lines in `/names`.

```text
total     entry      # function defined in this object
external  dependency
```

```text
objcopy --redefine-syms /names --redefine-sym slot=value --prefix-symbols p_ /unit.o /named.o
```

The resulting names include `p_entry`, `p_dependency` and `p_value`.
The prefix applies to every nonempty symbol name after the rename step
and before binding or strip rules. Relocations still point to the original
records. Anonymous records keep their zero string index in ELF.

Use two whitespace-separated names per line. Blank lines, `#` comments,
LF or CRLF line endings, a UTF-8 BOM and an unterminated final line are
accepted. Multiple map files may total up to 64 KiB. File and command
line pairs share the 128-rule limit. They apply simultaneously, so two
names can be swapped. Duplicate source names, duplicate targets and a
new name already held by a retained unchanged symbol cause an error.
An object or section dump cannot overwrite a map file.

## Pattern matching and symbol files

Section selectors `-j`, `-R` and `--set-section-flags` take patterns.
The last applicable flag rule wins. Copying and removing the same
section is an error, including when different patterns overlap.
Section renames, updates, dumps and symbol renames use literal names.

Symbol selectors use literal names by default. Add `-w` or `--wildcard`
to enable patterns throughout the command, including symbol files.
A leading `!` excludes a match from that selector regardless of order.
For example, these guest commands keep all exports except private
definitions, then remove unneeded temporary symbols outside the API.

```text
objcopy -w -G * -G !private_* /unit.o /exports.o
objcopy -w --strip-unneeded-symbols /temps /exports.o /lean.o
strip -w -N scratch_? -o /done.o /lean.o
```

A sample `/temps` file could contain

```text
tmp_*       # candidate names
!tmp_api_*  # preserve the public subset
```

Patterns match the entire name, case sensitively, one byte at a time.
`*` matches zero or more bytes, `?` matches one, and `[a-z]` matches
a range. Use `[!0-9]` or `[^0-9]` to invert a set and a backslash to
escape a special character. Bracket expressions use byte ranges with
no locale-specific classes.

Objcopy accepts `--strip-symbols`, `--keep-symbols`,
`--strip-unneeded-symbols`, `--keep-global-symbols`,
`--globalize-symbols`, `--localize-symbols` and `--weaken-symbols`.
Each takes a file containing one name per line. Blank lines and
`#` comments are ignored. Extra fields on a line produce a warning.
These files and rename maps share the 64 KiB total and output path
protection. The 128-rule limit includes command-line rules.

## Symbol binding

Use objcopy to change which definitions the linker can resolve from
other objects. This example exports a local symbol, makes a helper
private and provides a weak default that a strong definition can override.

```text
objcopy --globalize-symbol slot -L helper -W fallback /unit.o /bind.o
strip --strip-unneeded -o /lean.o /bind.o
```

For ELF, symbol rules match the final output name.
For example, `--redefine-sym fallback=choice -W choice` makes `choice`
weak. Stripping checks references and the original binding first.
Localization takes precedence over weakening. Globalization applies
only to input locals. Undefined and COMMON references, file records
and section records retain their original binding.

The rebuilt ELF symbol table places all locals before nonlocals, retaining
the input order within each group. Its `sh_info` points to the first
nonlocal entry. Each retained RELA reference follows its target symbol.

For AMD64 COFF and BigObj, objcopy can change a definition between
`C_EXT` and `C_STAT` with `-L`, `-G` and `--globalize-symbol`. It keeps
the symbol order and function auxiliaries and rebuilds existing library
indexes. Rules match final symbol names and accept the list and wildcard
forms above.

```text
objcopy -G start --globalize-symbol private_value /unit.obj /public.obj
objcopy --strip-unneeded-symbols /names /public.obj /small.obj
objcopy -W leaf /merged.obj /default.obj
clink --no-undefined /default.obj /custom.obj -o /override.obj
```

On AMD64 COFF and BigObj, `-W`, `--weaken-symbols` and `--weaken` create a
weak external with a `SEARCH_ALIAS` auxiliary and a private
`.weak.<name>` definition. A retained relocation to `leaf` can therefore
bind to a strong definition in `custom.obj`. References encoded directly
in machine code without a relocation cannot be redirected. Line numbers
remain attached to the default body. Localization takes precedence.
Library indexes list strong definitions. Link the object directly if
only the weak default would select a member.

Undefined symbols, COMMON, weak aliases and section records retain their
binding. `--strip-unneeded-symbol` preserves relocation targets, weak
fallbacks, section definitions and COMDAT members. Binding changes inside
COMDAT sections and duplicate external definitions after promotion fail
before publication. Short imports, PE images and i386 COFF do not support
these binding edits. Hidden visibility still requires ELF.

## Split DWARF

For an ELF64 object built with Clang `-g -gsplit-dwarf=single`, extract
the self-contained DWARF sections and keep the skeleton in the object.

```
objcopy --extract-dwo /unit.o /unit.dwo
strip --strip-dwo -o /outline.o /unit.o
```

Extraction copies sections ending in `.dwo` without the original symbols
or relocations. Stripping removes only debug sections with that suffix.
On archives the same rules apply to each ELF object. Stripping rebuilds
an existing symbol index. The extracted archive has no index.

## Extracting symbols

```text
objcopy --extract-symbol /unit.o /symbols.o
objcopy --extract-symbol /library.a /symbols.a
objcopy --extract-symbol -S -K _binary__asset_size -I binary -O elf64-x86-64 /asset /size.o
```

This objcopy option clears input section contents, sizes and relocations
while preserving symbol values, sizes, bindings and section associations.
The last command provides an absolute `_binary__asset_size` symbol without
embedding the asset. KTCC checks definitions against the section size.
Use `-S -K` as above to exclude the end symbol past the now empty section.
Layout tables, ELF groups, COFF section definitions
and archive indexes are rebuilt. An explicit `--add-section` still supplies
its own data. A `--dump-section` reads the original contents.

Inputs may be ELF relocatables, static i386 or x86-64 ELF executables, x86
COFF objects (including BigObj), or archives of such objects. Static
executables retain absolute addresses and lose the entry point and
program headers. Dynamic images, short imports and raw output are
unsupported. Use a separate invocation for byte transforms, padding,
section updates, debug splitting or compression.

## Clang and separate debug information

Compress DWARF in an ELF object, static library, standalone linked image
or separate debug file, convert between GNU and gABI headers, or expand
it again. In a linked image, objcopy transforms only non-allocated
debug sections outside the loaded file prefix. Static REL and RELA
offsets refer to the expanded bytes in either format.

```text
objcopy --compress-debug-sections /plain.o /compressed.o
objcopy --compress-debug-sections=zlib-gnu /compressed.o /legacy.o
objcopy --compress-debug-sections=zlib-gabi /plain.a /compressed.a
objcopy --decompress-debug-sections /compressed.o /plain.o
objcopy --compress-debug-sections=none /compressed.a /plain.a
```

The default, `zlib` and `zlib-gabi` use `SHF_COMPRESSED` with a
12-byte ELF32 or 24-byte ELF64 header.
`zlib-gnu` uses the older `.zdebug_*` names. The C encoder uses a 32 KiB
LZ77 window and fixed Huffman codes. It leaves a plain section unchanged
when the new bytes including the header would not save space. Converting
headers reuses the validated zlib data whenever it still fits.

Use gABI for direct lookups with LLVM 18. For older GNU files with
`.zdebug_*` names, run `objcopy --decompress-debug-sections` first or
convert them to gABI with `--compress-debug-sections=zlib-gabi`.

The reader restores gABI alignment, converts GNU section
and relocation names and checks each zlib stream against its declared
length and Adler-32 checksum. Expanded bytes and converted names share
a 64 MiB workspace per object, reused between archive members.
The encoder uses another demand-paged buffer of the same size.
Use a separate pass for section updates or byte transformations.
Do not prefix compressed section names. Zstandard is unsupported. Stripping debug
sections directly does not require a decompression pass.

For a freestanding, position-independent x86-64 ELF object, save its
debug information before stripping. The `/dbg` directory must already
exist.

```text
objcopy --only-keep-debug /unit.o /dbg/unit.dbg
objcopy --strip-debug --add-gnu-debuglink=/dbg/unit.dbg /unit.o /lean.o
tcc /main.c /lean.o -o /go.bin
```

`strip --only-keep-debug -o /dbg/unit.dbg /unit.o` also produces the
separate debug object. It preserves DWARF, symbols, notes and relocation
records. Allocated code, data and unwind sections become NOBITS
placeholders of their original sizes. Link the stripped object.
Its `.gnu_debuglink` stores the basename, NUL padding to a four-byte
boundary and the little-endian CRC32 of the complete debug file.

Clang's `.eh_frame` keeps its original x86-64 unwind type and PC-relative
relocations when stripping debug information. GOTPCRELX and REX_GOTPCRELX
references retain their types and addends. The tools decode and rebuild
LLVM's ULEB128 address-significance table after symbol reordering or
removal. Stripping the entire symbol table also removes that metadata.

## ELF section groups

Both commands preserve ordinary SHT_GROUP records and COMDAT groups
in x86-64 relocatable objects. Each group tracks its signature through
symbol renaming, binding changes and stripping. Members are tracked by
index so repeated section names stay distinct. A group signature is
retained even when it is a local symbol with no relocation references.

```text
strip --strip-unneeded -o /small.o /unit.o
objcopy --only-keep-debug /unit.o /unit.dbg
objcopy -R .group /unit.o /flat.o
```

The first two commands keep the group records. Removing a member
shortens its group. Removing the last member, deleting the signature
or removing the group itself clears SHF_GROUP on any surviving
members. A relocation to a discarded symbol still prevents the write.
The third command turns all members of sections named `.group` into
ordinary sections. This loses linker deduplication, so use it only when
one definition is needed. It does not supply a profiling runtime or
resolve duplicate definitions across objects.

## Static libraries

Both commands accept ordinary System V, Windows, BSD and Darwin archives. For example, if
`/in.a` provides `answer` and refers to it from other members, the first
command changes the definition and all those references. The second
command keeps enough information for the linker.

```text
objcopy --redefine-sym answer=calculate /in.a /edit.a
strip --strip-unneeded -o /lib/libproof.a /edit.a
tcc /main.c -L/lib -lproof -o /go.bin
```

The tools apply the options independently to each ELF or x86 COFF
object. Member order, duplicate names, GNU and BSD long names and plain data
members are preserved. Existing symbol directories are rebuilt using
the final definitions and member offsets. An unindexed library stays
unindexed. Use `ar s` to add a directory. Stripping all symbols normally
removes the directory and prevents subsequent linking.

Relative member paths from `ar P` survive the rewrite. For example, a
library can contain two files named `unit.o` with different definitions.
The symbol map still identifies each member by its new header offset.

```text
ar rcP /units.a frontend/unit.o backend/unit.o
objcopy --prefix-symbols packaged_ /units.a /renamed.a
strip --strip-unneeded -o /release.a /renamed.a
ar tP /release.a backend/unit.o
```

The tools keep the original spelling, including embedded spaces and
`./` components. These names stay inside the archive. No member is
extracted to disk. GNU headers with an inline path move the name to
the `//` table so readers that stop at the first slash see the full
path. Absolute paths, parent references, empty components, volume
prefixes, backslashes and components ending in a space or a dot are
rejected, except for single-dot directory components.

GNU thin archives may refer to x86-64 ELF relocatables, AMD64 COFF,
BigObj or AMD64 short imports. Both tools produce an ordinary library
with the transformed bytes stored inside. An in-place operation replaces
the thin archive itself. It leaves the external files unchanged.

```text
ar rcsTP /lib/refs.a frontend/unit.o backend/unit.o
objcopy --prefix-symbols packaged_ /lib/refs.a /lib/full.a
strip --strip-unneeded -o /lib/lean.a /lib/refs.a
```

Relative references start at the archive's directory. Absolute paths and
parent components are accepted for locating inputs within the volume.
Ordinary output labels preserve safe relative names. For example, an
external `../frontend/unit.o` is stored as `frontend/unit.o`. A GNU
`/nameOffset:headerOffset` reference must identify an actual object
header in an ordinary library. Its original member name is preserved.
Thin archives referring to another thin archive are unsupported.

All referenced files must exist. Repeated references share a snapshot
using the current file size. Both GNU index widths are validated against
the proxy headers, then rebuilt using the transformed objects. Output
paths may not name an external object or its containing library. A
multi-file strip checks all its output names against thin references
before writing the first file. Each output is published separately.

Windows libraries may mix ordinary i386 and AMD64 COFF objects, BigObj v2 and
short imports. Both tools validate the big-endian symbol directory and
the optional sorted little-endian directory against member boundaries
and each other. They preserve NUL-terminated long names and repeated
DLL member names. Rewritten directories use the new offsets, including
the offsets of members without public symbols.

```text
objcopy --redefine-sym helper=public_helper /mixed.lib /new.lib
strip -S -o /release.lib /new.lib
```

Short import records retain their exact DLL, name, hint or ordinal,
type and optional export alias. CODE and CONST records supply the public
name and its `__imp_` symbol. DATA records supply only the latter. Even
`strip -s` retains these records and their index entries. Use `strip -S`
to keep ordinary linkable objects. Objcopy rejects renaming, prefixing
or explicitly stripping an import name. Use Objconv to rename imports.

The output keeps the input's directory type. System V supports `/` and
`/SYM64/` with big-endian member offsets. BSD and Darwin support inline
names and `#1/length` fields with optional NUL padding. Both little-endian
and big-endian `__.SYMDEF` and `__.SYMDEF_64` tables can carry the
` SORTED` suffix. Both commands preserve the directory byte order,
independently of the object format. Since ranlib tables have no
byte-order tag, the tools check all lengths, names and member offsets
before choosing an interpretation. Like KTCC they prefer little endian
if both are valid, including empty all-zero directories.
Sorted directories order definitions by the final symbol spelling and
retain member order for ties. The tools write classic inline BSD names
as aligned `#1/length` records so LLVM recognizes the directory and
can read each object. When all extended names and data boundaries are
eight-byte aligned, rewritten objects also receive Darwin newline padding.
Plain data retains all bytes counted in the member size.

Use `-D` or `--enable-deterministic-archives` to zero member timestamps,
UIDs and GIDs and normalize modes to 100644. The default `-U` or
`--disable-deterministic-archives` preserves member metadata. The
archive is written only after every member has been processed.

## Operations

| Option | Effect |
| --- | --- |
| `-I binary`, `-O binary` | Embed bytes in an ELF object or extract initialized sections. |
| `-p`, `--preserve-dates` | Copy the access date and modification timestamp to the primary output. |
| `--set-start value`, `--change-start delta` | Set or adjust the entry address for ELF, Intel HEX and S-record outputs. |
| `--change-addresses delta` | Shift section addresses and the entry point together. |
| `--gap-fill byte`, `--pad-to address` | Fill gaps and extend the last selected range. |
| `-j name`, `-R name` | Select or remove sections by pattern. Repeat for additional patterns. |
| `--add-section name=file` | Append a section to an ELF or AMD64 COFF object. The final name must be unused. |
| `--update-section name=file` | Replace one retained input section, including growing or shrinking it. |
| `--dump-section name=file` | Write a nonempty input section verbatim, without applying relocations. |
| `--extract-dwo` | Copy only split DWARF sections with objcopy. |
| `--extract-symbol` | Keep symbols and section identities while clearing the input data, relocations and entry point. |
| `--strip-dwo` | Remove split DWARF with objcopy or strip. |
| `--only-keep-debug` | Save a separate ELF debug object with objcopy or strip. |
| `--add-gnu-debuglink file` | Attach the separate file's basename and checksum using objcopy. |
| `--rename-section old=new` | Rename a section. ELF and COFF accept a trailing comma-separated flag list. |
| `--prefix-sections prefix` | Prefix input section names after renaming. |
| `--prefix-alloc-sections prefix` | Override the general prefix for allocated input sections. |
| `--set-section-flags name=flags` | Set ELF or COFF section attributes using alloc, data, readonly and code. The contents and load markers are accepted. |
| `--redefine-sym old=new` | Rename a symbol. The relocation targets follow the rebuilt symbol table. |
| `--add-symbol name=[section:]value[,flags]` | Add an absolute or section-relative ELF or COFF definition. |
| `--redefine-syms file` | Read pairs of old and new names from a file. |
| `--prefix-symbols prefix` | Prepend the prefix to all named symbols after renaming. |
| `-L name`, `--localize-symbol name` | Make a global ELF or AMD64 COFF definition local. Also supports weak ELF definitions. |
| `--globalize-symbol name` | Export a local ELF or AMD64 COFF definition. |
| `-G name`, `--keep-global-symbol name` | Localize unlisted ELF or AMD64 COFF definitions. Repeat for multiple exports. |
| `--localize-hidden` | Localize ELF definitions with hidden or internal visibility. |
| `-W name`, `--weaken-symbol name`, `--weaken` | Weaken named or all global ELF or AMD64 COFF definitions. |
| `--strip-unneeded-symbol name` | Remove an unneeded ELF or AMD64 COFF symbol. |
| `--keep-file-symbols` | Retain file records during stripping. Available with both objcopy and strip. |
| `-w`, `--wildcard` | Enable patterns for symbol selection in both tools. |
| `-N name`, `-K name` | Remove or retain a symbol. Removal fails if a retained relocation requires it. |
| `-x`, `-X` | Drop unreferenced local symbols or temporary local labels. |
| `-g`, `--strip-debug` | Remove debug sections, file symbols and KTCC source line labels. |
| `--strip-unneeded` | Also drop unused locals and unreferenced undefined symbols. |

`strip -S` removes debug information. A bare `strip`, `strip -s` or
`objcopy -S` removes the symbol and relocation tables. This discards
link information. Use `strip -S -o /lean.o /debug.o` to keep the original
and produce an object for a subsequent KTCC link.

With no destination, each input is replaced after processing succeeds.
`strip` can process multiple files. The commit boundary is one file.
A failed transformation or write leaves the previous destination intact.
Section-file operations validate the transformation and check for
conflicting output paths before writing. Paths are compared with ASCII
case folding and dot-component removal. Avoid filesystem aliases such
as a long filename and its short FAT name. Commits are atomic per file.
An I/O error on a later output leaves earlier completed dumps in place.

## Limits and checks

- The file limit is 64 MiB, with up to 128 rules. ELF uses section zero
  for counts at or above 65,280 and for name-table indices that require
  `SHN_XINDEX`. The tools validate the linked `SHT_SYMTAB_SHNDX` table
  and rebuild it in output symbol order when any retained symbol needs a
  32-bit section index. Compaction can bring all symbols back into the
  ordinary range and drop the table. Actual high-numbered sections remain
  distinct from `SHN_ABS` and `SHN_COMMON`.
- The demand-paged section workspace uses 161 bytes per ELF slot and
  101 bytes per COFF or PE slot. The tools reuse it across files and
  archive members. Larger ELF and BigObj tables share a separate
  demand-paged reservation. For large inputs,
  allow RAM for the active section table, source, rebuilt object,
  archive staging and enough disk space for atomic replacement.
  Added and updated payloads share a separate 64 MiB limit. Use these
  options with AMD64 COFF or ELF relocatables, including ELF binary imports. Dumps also
  accept linked ELF32 and ELF64 inputs. ELF section edits and dumps target PROGBITS,
  NOTE and x86-64 unwind contents. NOBITS and ELF bookkeeping tables are
  excluded. Separate debug objects and debug links require ELF output.
  Target-specific BFD extensions are outside this implementation.
- An archive may have up to 4096 ordinary members with names up to 255
  bytes including directory components. The 64 MiB limit applies to the
  complete archive. For thin archives the input and distinct external
  files together, expanded member records and output must each fit
  64 MiB. Editing Mach-O objects is unsupported. Extract individual members before using
  `--dump-section` or `-O binary`.
- Rewriting supports i386 and x86-64 ELF relocatable files with ordinary or
  extended section indices, one optional symbol table and RELA relocations.
  i386 also supports REL. Both tools accept ordinary
  i386 and AMD64 COFF objects up to [65,279 addressable sections](https://learn.microsoft.com/en-us/cpp/build/reference/bigobj-increase-number-of-sections-in-dot-obj-file).
  BigObj v2 also supports 32-bit section numbers and 20-byte symbols
  within the file and memory limits. Rewrites preserve the input format,
  including in mixed archives. Section definitions, associative COMDAT
  parents, weak external fallbacks and relocations follow the new indices.
  Section, file and weak external auxiliaries are supported, as are
  AMD64 function definitions and their line markers. Anonymous
  metadata and short import objects cannot be rewritten. ELF group records
  support flag words zero and GRP_COMDAT. Use Objconv
  for conversions between ELF64 and COFF64.
- Binary extraction also accepts linked i386 and x86-64 ELF and x86 PE/COFF data.
  PE32 and PE32+ extraction reads all 16 bits of the section count.
  The [Windows loader limit](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#coff-file-header-object-and-image)
  of 96 sections applies to loading images. Extraction only reads data.
  PE sections use their virtual addresses. Relocatable sections
  use file order with alignment padding. No linking occurs during extraction.
  Native K64APP01 executables and K64LIB02 modules have their own layouts.

Regenerate the C core after editing `objcopy.c`. Use Clang 18 for a
byte-for-byte comparison with the checked-in include. The normal build
assembles both entry points with fasm2.

```sh
python3 -B tools/gen-objcopy.py --clang clang-18
./build_fasm2.sh
python3 -B tests/stage2-desktop/check-objcopy.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-elf32.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-kobra.py --bin-dir build/fasm2 --require-llvm --require-upstream
python3 -B tests/stage2-desktop/check-objcopy-elf64-image.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-sound.py --bin-dir build/fasm2 --require-llvm --require-upstream
python3 -B tests/stage2-desktop/check-objcopy-dates.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-symbols.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-add-symbol.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-coff-symbol.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-patterns.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-archive.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-paths.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-imports.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-interleave.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-padding.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-address.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-ihex.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-srec.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-bsd.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-clang.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-zlib.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-large.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-group.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-prefix.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-extract.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-response.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-target.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-pe.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-pe-strip.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-sections.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-coff.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-i386.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-xindex.py --bin-dir build/fasm2
```

The COFF test also runs CLINK before and after rewriting AMD64 function
records, checks the 65,535-line boundary and exercises stripping and
symbol insertion. When available, LLVM reads the symbols and LLD checks
the final machine code against a direct link of the original objects.

The archive test builds a thin library with native AR, compares member
bytes with standalone transformations and links a cross-member KTCC
client. Pass `--require-llvm` to require an additional `llvm-ar` thin
input and an independent `llvm-nm` check of the rebuilt symbol map.

The BSD test links and executes programs with KTCC using rewritten
archives in both byte orders. An independent parser checks the big-endian
maps and their member offsets against the little-endian results. It also
checks little-endian BSD and GNU output with `llvm-ar` and `llvm-nm`
when available. Set `LLVM_BIN` to their directory and pass
`--require-llvm` to require this comparison. The Clang and group tests
accept the same option for `llvm-readelf` and `llvm-dwarfdump`. The group
test uses C coverage mapping and sanitizer coverage instrumentation
to generate COMDAT groups, grouped relocation tables and initialization
arrays. It also keeps groups through a KTCC partial link, renames their
signatures and executes the final linked program. This link omits profile
metadata requiring R_X86_64_PC64. Use `CLANG` to select the host compiler
that produces the test inputs. The prefix test compares allocated
section names with `llvm-objcopy` and checks group and relocation
tables with `llvm-readelf` when available. Pass `--require-llvm` to
require both checks.

The COFF test uses a real Clang object, a 65,279-section object, a
104,865-section BigObj and PE32/PE32+ inputs. It verifies section and
symbol renumbering, mixed archives and rejection of malformed tables
on a 128 MiB guest. Pass `--require-llvm` for an additional check of the
output with `llvm-readobj`.

The ELF section-count test uses Clang function and data sections, moves 400
COMDAT groups into high-numbered slots, fills the last ordinary slot, and
links and runs the compacted objects with KTCC. It also checks malformed
indices, output protection and mixed-size archive members on a 128 MiB guest.

The extended-index test uses a Clang object and a KTCC partial link on a
256 MiB guest. It reorders local and global symbols, compacts high COMDAT
groups, checks malformed tables and links the rewritten files and archive.
Use `--require-llvm` to require an additional `llvm-readelf` check.

The large-file test runs on a 128 MiB guest. It checks a Clang object
and a GNU archive larger than 9 MiB, compares the retained sections and
the extracted DWARF with their source bytes, then links and runs a small
client after removing the large resource. Use `--require-llvm` to require
independent verification of the extracted file with `llvm-dwarfdump`.

# Obj2Def

The C port of `programs/develop/obj2def/main.c` generates one import
definition per input, replacing its extension with `.def`. It follows
the named `EXPORTS` or `_EXPORTS` table in declaration order. Each entry
is a pair of pointers to a name and a value. The last pair is zero.
Constant values such as a version number are also accepted.

```text
obj2def -v /demo.obj /lib/unicode.k64
obj2def --library /lib/unicode.k64 /api.o
tcc /client.c /api.def -o /client.bin
```

The default `LIBRARY` line contains the input path just as in the original.
Use `--library` when one or more object tables describe an installed
native module with a different path. KTCC can then import the named
functions from that module. Names containing DEF syntax and reserved
words are quoted. Quoted command-line paths may contain spaces.

- Original i386 COFF uses DIR32 references and 32-bit pairs. The optional
  `START` initializer may be zero in the first row, as in the original
  packed iconv and kmenu libraries. The converter also accepts a single
  zero DWORD at the end of the section or immediately before the referenced
  name strings, as emitted by the original FASM export macro.
  Reading an old library extracts metadata
  only. A runnable client still requires a compatible native implementation.
- AMD64 COFF uses ADDR64 references and 64-bit pairs. Both COFF formats
  support auxiliary symbol records and extended relocation counts.
  i386 and AMD64 BigObj v2 also support 32-bit section numbers and 20-byte symbol
  records. Name and table references can cross the 65,535-section boundary.
  The reader checks the BigObj identifier and file ranges, including
  relocation overflow markers. Short imports and anonymous metadata are
  unsupported.
- ELF32 i386 relocatables use R_386_32 with inline REL or explicit RELA
  addends. KTCC and Clang ELF64 x86-64 relocatables use R_X86_64_64 with
  explicit RELA addends. The converter accepts extended section counts and
  section-name table indices. It resolves SHN_XINDEX on both the table
  and the name pointers through the linked SHT_SYMTAB_SHNDX section.
  Absolute and common symbols cannot supply name bytes, even when the
  object has real sections numbered 0xfff1 and 0xfff2. Name pointers must
  resolve to bytes in the same object. Linked executables and archives are outside this interface.
- Native `.k64` modules use the system loader's named export enumeration.
  Anonymous slots are skipped. A module with no named exports is rejected.

The system file loader handles KPCK. Decoded `.o` and `.obj` files and
resulting definitions each have a 64 MiB limit. Workspaces are demand
paged. Malformed tables and failed conversions leave the corresponding
output intact. Other input files are processed independently.

## Build and verify

Run from the repository root to regenerate only Obj2Def's C core.

```sh
python3 -B tools/gen-coff-tools.py --tool obj2def
mkdir -p build/user-obj2def
INCLUDE=../fasm2/include ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64 "-iInclude 'fasm2.inc'" user/obj2def/obj2def.asm build/user-obj2def/obj2def.bin
python3 -B tests/stage2-desktop/check-obj2def-objects.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-obj2def-xindex.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-obj2def-bigobj.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-obj2def-i386.py --bin-dir build/fasm2 --require-upstream --require-llvm
python3 -B tests/stage2-desktop/check-obj2def.py --bin-dir build/fasm2
```

The first test checks the four original KPCK objects under
`../kolibrios/data/common/lib/`. Without `--require-upstream` it also
runs on checkouts missing those fixtures. It creates large ELF and COFF
objects with a host Clang, then runs the converter, compiler, linker
and clients inside a 128 MiB guest.

The extended-index test runs in a 256 MiB guest. It reads a Clang
object and a KTCC partial link with EXPORTS above section 65,535.
Clients linked with both definitions call the installed Unicode module.
Malformed index tables must leave writable definitions intact.

The BigObj test uses a Clang-generated AMD64 object, a table in section
65,536 and a separate 65,536-relocation object on a 128 MiB guest.
It links and runs two KTCC clients and checks that malformed inputs
preserve the preceding successful conversion.

The i386 test combines the original Clink `a.obj` with a C export table,
checks both COFF formats and ELF32 tables above section 65,535, then
executes two native clients through the resulting definitions. Omit
`--require-upstream` to use a Clang equivalent if the original is absent.

## Compile the original converter in K64

The SDK directory `/KOLIBRIOS/DEVELOP/TCC/OBJ2DEF/` contains byte copies
of `programs/develop/obj2def/main.c`, `epep/epep.h` and the EPEP license.
KTCC finds the quoted header relative to `MAIN.C`. No C edits, generated
adapter or extra library are required. Use a writable destination for the
executable and for the definition next to each input.

```text
tcc /kolibrios/develop/tcc/obj2def/main.c -o /original.bin
/original.bin --help
/original.bin /demo.obj /second.obj
```

Use plain i386 COFF objects and short paths ending in `.obj` for this build.
The original constructs the output in a 256-byte buffer by dropping the
last four characters of the input path. It opens the destination before
validating the input, so run it on disposable copies. It does not unpack
KPCK. Avoid combining `-v` with inputs because the original argument loop
calls `strlen` on the cleared flag slot.

The original stops when **either raw word** of an export pair is zero,
before resolving relocations. A valid name or function at section offset
zero can therefore stop the scan early. The installed
`/SYS/DEVELOP/OBJ2DEF` resolves these cases and supports the additional
object formats and output safeguards described above. For example, the
original emits two names from the original i386 libunicode build. The
installed converter also emits the third, `utf8.is_valid_char`.

```sh
python3 -B tests/stage2-desktop/check-ktcc-obj2def.py --bin-dir build/fasm2 --require-upstream
```

This QEMU check compiles the SDK source, captures each generated definition
before the installed tool rewrites it, and checks both outputs in declaration
order. It also links a client against the native Unicode implementation.
With the original repository present it assembles libunicode in the guest,
reads ImgF's unmodified dither.obj and compares four unpacked libraries
from `data/common/lib`. Omit `--require-upstream` to exercise the two
fasm2-built i386 tables when the optional upstream fixtures are unavailable.

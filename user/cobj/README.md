# cObj

Run `cobj <path>` from the terminal or the desktop Run dialog. Quote
a path containing spaces. The original installation path is
`/SYS/DEVELOP/COBJ`.

```text
cobj /lib/unicode.k64
cobj "/Dither test.obj"
/SYS/DEVELOP/COBJ /unicode.obj
/KOLIBRIOS/DEVELOP/UTILS/OBJCONV -dsr /unicode.obj
```

For a native K64 library, cObj opens the module and enumerates names
through the process API. An unnamed entry prints its zero-based ordinal.

For a KolibriOS COFF object, cObj reads the file through the KPCK-aware
whole-file service. It follows the original kernel lookup order for the
`EXPORTS` and `_EXPORTS` symbols. Each row contains a name pointer and
a value. A null name alone ends the table. A zero value is valid, for
example when the `START` initializer is absent. Names keep their original
order and duplicates. cObj resolves the name addresses without running
the object's code. Objconv's `-dsr` displays the underlying symbols and
relocations for comparison.

Supported objects include ordinary i386 and AMD64 COFF and BigObj v2
without optional metadata. Name references use i386 DIR32 or AMD64
ADDR64 relocations, with signed inline addends. The reader checks the
table and referenced name ranges before printing. The decoded file and
the total name bytes including terminators each have a 256 MiB limit.
The reader does not link the library or validate unrelated instructions
and sections. It does not read PE images, ELF objects or static archives.

## Build and check

```sh
mkdir -p build/user-cobj
INCLUDE="$PWD/../fasm2/include" ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64 "-iInclude 'fasm2.inc'" user/cobj/cobj.asm build/user-cobj/cobj.bin
python3 -B tests/stage2-desktop/check-cobj-coff.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-cobj-startmus.py --bin-dir build/fasm2
```

The COFF check uses the original dither object, packed iconv, kmenu,
pixlib and string libraries and the original libunicode assembly source
from the adjacent KolibriOS checkout. It builds libunicode inside K64
and checks both its export listing and Objconv's relocation dump.
Without `--require-upstream` a missing checkout skips those inputs.

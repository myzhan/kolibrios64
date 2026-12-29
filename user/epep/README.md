# EPEP

The native C port of the original Clink utility
[Embeddable PE Parser](../../../kolibrios/programs/develop/clink/epep/example.c)
prints COFF and PE structures in the terminal. The program reads one file
per invocation. The kernel file loader handles KPCK compression.

Run these examples on a volume containing the specified inputs.

~~~text
epep /a.obj
epep --symbols --relocations "/work/test file.obj"
epep --headers --sections /loader.efi
epep --imports --exports /api.dll
epep --lines /legacy.obj
~~~

With no selector the report follows the original ordering. Objects include
section headers, primary symbols, relocation records and line numbers. The
indices include skipped auxiliary records. Linked images include optional
headers, data directories, import lookups, export ordinals and base
relocations. Both i386 and AMD64 are supported. The port also handles
BigObj v2, relocation overflow counts, ordinal imports, aliases, forwarded
exports and full-width PE32+ pointers.

The tool never loads an input as executable code or writes it back.
Reports are assembled in demand-paged memory before printing. Input and
report each have a 64 MiB limit. Select fewer tables for large objects.
Names must fit in 4096 bytes including the terminator. Exports support up
to 1,048,576 addresses and as many names. PE sections must be in increasing
RVA order without overlaps. Directory data and strings must each fit within
the raw bytes of one section. Extract archive members first. Short import
records and ELF input are unsupported.

## Build and verify

Run from the project root. The generated core is checked in. Clang 18
reproduces it, and the normal executable build uses fasm2.

~~~sh
python3 -B user/epep/generate.py --clang clang-18
python3 -B user/epep/generate.py --clang clang-18 --check
mkdir -p build/user-epep
INCLUDE=../fasm2/include ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64 "-iInclude 'fasm2.inc'" user/epep/epep.asm build/user-epep/epep.bin
python3 -B tests/stage2-desktop/check-epep.py --bin-dir build/fasm2 --tool build/user-epep/epep.bin --require-upstream --require-llvm
~~~

The QEMU test compares the original C viewer's output on all three Clink
objects byte for byte. It also inspects DLLs and programs linked by LLD
for both targets, and malformed inputs. Set HOST_CC to select a native
compiler for the original viewer. Without --require-upstream, the test can
generate substitute COFF objects from C. Set LLVM_BIN to the LLVM bin directory.

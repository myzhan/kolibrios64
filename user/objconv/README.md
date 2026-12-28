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
```

The AMD64 COFF reader handles extended relocation counts in conversion,
disassembly and dumps. ELF64 to COFF emits the overflow flag and count record
for sections with over 65,535 relocations. The guest regression checks all
65,536 target names, offsets and 64-bit addends across a round trip.

For standalone AMD64 COFF and BigObj v2 inputs, `-felf64` supports section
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

Wide conversion requires no optional BigObj metadata, at most 64 MiB each
for input and output, and sufficient guest memory for intermediate tables.
Other operations retain the original signed 16-bit section model. Small
BigObj files with trailing symbols are compacted in memory for those paths.
Auxiliary records that would lose nonzero payload are rejected. COFF output
uses ordinary headers.

The large tests use 512 MiB of RAM and disposable FAT volumes. The BigObj
test generates a real Windows AMD64 object with Clang, converts it in the
guest, and runs two KTCC clients. The function in the Clang fixture takes no
arguments and returns an integer. Conversion does not adapt calling
conventions. Set `LLVM_BIN` to the directory containing `llvm-readelf` and
`llvm-nm` if needed. Omit `--require-llvm` to permit runs without these tools.

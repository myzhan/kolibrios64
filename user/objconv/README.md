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
```

The AMD64 COFF reader handles extended relocation counts in conversion,
disassembly and dumps. ELF64 to COFF emits the overflow flag and count record
for sections with over 65,535 relocations. The guest regression checks all
65,536 target names, offsets and 64-bit addends across a round trip.

Objconv accepts AMD64 BigObj v2 inputs with up to 32,767 sections, trailing
symbols and no optional metadata. It compacts these in memory to the original
converter's signed 16-bit section model. Auxiliary records that would lose
nonzero payload are rejected. COFF output uses ordinary headers. Large input
and output buffers must fit guest memory. The large test uses 512 MiB of RAM
and a disposable FAT volume, including Clink and KTCC for the link test.

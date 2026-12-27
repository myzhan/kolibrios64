# Free Pascal tools and examples for KolibriOS64

The upstream `programs/develop/fp` tree contains a converter, a library and examples.
The converter and [two examples](examples/README.md) here use Pascal source and
the native [XD Pascal compiler](../xdpk/README.md). This does not install FPC
or its full RTL. Regenerate the fasm2 inputs with `python3 tools/gen-ktcc.py`.
The generator assembles each program and compares it byte for byte with the
native backend output. Ordinary image builds use the checked-in fasm2 inputs.

## EXE2KOS

Run these commands from the desktop Run dialog.

```
term --exec /programs/exe2kos.bin /sample.exe /sample.kex
term --exec /programs/exe2kos.bin /sample.exe
```

The second form drops the last extension. Use paths without spaces. A
missing extension requires an explicit output path. Conversion reads and
validates the whole input before creating the output. To avoid overwriting
the input via a FAT alias, a byte-identical existing destination is refused
as well. A device write failure can still leave a partial output file.

* **i386 PE32** follows the original converter in
  `programs/develop/fp/utils/exe2kos`. Each raw section starts at its
  image base plus RVA in the flat file. The highest virtual end includes
  BSS. It is followed in memory by the argument buffer, path buffer
  (512 bytes each) and reserved stack. The result has a 36-byte MENUET01
  header and is intended for the 32-bit OS.
* **AMD64 PE32+** requires a static K64 program linked at `0x100400000`.
  The entry must be backed by executable bytes. Reserve RVAs below 160
  for [START64.BIN](exe2kos/start64.asm). Place code and read-only data
  below RVA `0x200000`, writable sections in `[0x200000,0x3e0000)`.
  The conversion appends one 16-byte descriptor per writable section
  and its initial data to the code image. The startup code copies these
  sections, clears their virtual tails and preserves the K64 argument
  pointer in RDI. The OS supplies the stack. Keep
  `/KOLIBRIOS/DEVELOP/FP/BIN/START64.BIN` installed during conversion.

Both targets require Kolibri-compatible code. The tool does not resolve
Windows imports, apply relocations, execute TLS callbacks or load DLLs.
It accepts up to 96 sections, inputs and PE32 files up to 16 MiB, and
K64 output up to 2 MiB. The native [test](../../tests/stage2-desktop/check-exe2kos.py)
constructs both PE formats, runs the converted K64 program in QEMU and
checks every byte of the 32-bit file.

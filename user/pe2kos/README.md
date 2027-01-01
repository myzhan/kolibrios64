# PE2KOS

This K64 console tool packages programs already written for a KolibriOS
ABI. Importing Windows libraries, DLL loading, TLS, delayed imports and
CLR execution are unsupported.

```text
/SYS/DEVELOP/PE2KOS xonix.exe xonix
/SYS/DEVELOP/PE2KOS --path input.exe output
/SYS/DEVELOP/PE2KOS "Native Example.exe" demo.kex
```

## Input contracts

* **PE32** requires an i386 executable linked at zero with the standard
  224-byte optional header. The original program copies sections whose
  characteristics low byte is 20h or 40h to their RVAs. It trims trailing
  zeros and sets the stack top to the untrimmed length plus 4096. The
  result is a classic `MENUET01` cross-build. Use `--path` for the
  upstream `TARGET_USES_PATH` variant with a further 2048 bytes reserved
  for the executable path. Other sections including pure BSS are skipped
  according to the original filter.
* **PE32+** requires a static AMD64 program linked at 0x100400000 using
  K64 system calls. The first 160 bytes are reserved for the K64APP01
  initializer from `user/fp/exe2kos/start64.asm`. RX and read-only
  sections, the RW descriptors and packed initializers must fit in 2 MiB.
  Writable sections must lie within RVA [0x200000, 0x3e0000) and cannot
  be executable. Startup copies initialized data and clears virtual tails
  and BSS before jumping to the entry point. The initializer is embedded
  in the converter. No external startup file is required at runtime.

Both modes bound input to 16 MiB and 96 sections. The adapter checks the
entry point, ranges and overlaps before publishing a file. It zero-fills
virtual section tails, bounds the backwards trim loop and rejects an empty
result. To guard against FAT aliases, a destination already identical to
the input is also rejected. A failed conversion returns status 1.

## Source and verification

`upstream/` contains the original C++ source and both readmes by Rabid
Rabbit and diamond from KolibriOS `contrib/sdk/sources/pe2kos/` at
`8d5545ae78b17a01ba5580f8ea35e7a8e899e357`, byte for byte.
`port.cpp` compiles the upstream source twice under separate namespaces.
`k64/` provides its checked memory streams and the freestanding CRT
functions it uses. Native PE32+ layout is handled in C++ separately.

Regenerate the checked-in `core.inc` with LLVM 18, or add `--check` to
compare without writing. The normal application build uses fasm2.

```sh
python3 tools/gen-pe2kos.py --clang clang-18
python3 tests/stage2-desktop/check-pe2kos.py --bin-dir build/fasm2
```

The QEMU test uses only the full installation path. It compares both
classic headers and section data, executes two converted AMD64 programs,
and checks that failed conversions preserve the input and earlier output.

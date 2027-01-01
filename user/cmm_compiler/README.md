# C-- on KolibriOS64

The original path `/KOLIBRIOS/DEVELOP/C--/C--` and `/PROGRAMS/CMM.BIN`
load one x86-64 program. [target.cpp](target.cpp) selects the compiler
before either runtime initializes its private writable data.

```text
/kolibrios/develop/c--/c-- -o /native.bin /demo.c
/kolibrios/develop/c--/c-- /B32 /OPATH=/raw.bin /demo.c
/kolibrios/develop/c--/c-- /MEOS /OPATH=/demo.kex /demo.c
/kolibrios/develop/c--/c-- /COFF /OPATH=/demo.obj /demo.c
```

* Native builds use the [C frontend](frontend.c), K64 bindings and KTCC
  backend. The dialect covers a subset of SPHINX. Using only `/OPATH`
  retains the native default.
* Explicit SPHINX format switches use the original C++ compiler. This
  restores the i386 cross compiler. It has no x86-64 code generator.
  B32, Menuet and i386 COFF output have guest tests. Other original
  formats, debug extensions and resource libraries still need coverage.
  Use `/IP=/path` for additional header directories. Legacy options and
  filenames are limited to 240 bytes per argument in this port.

## Build inputs

[upstream](upstream) preserves 20 C++ units, 14 headers, the original
build rules, README, configuration and manual from KolibriOS
`programs/develop/cmm`, pinned at
`4aeaee3386dac12fc4ef57ad531b632890df5425`.
The generator stages changes in a temporary directory. Compiler-owned pointers
are 64-bit, including deferred variable references. Target integers remain
32-bit. Compile-time checks cover the COFF header, symbol and relocation
widths. The SDK supplies C linkage and the native calling convention.

With LLVM 18, a sibling KolibriOS checkout and previously built K64
`libc.a`, `libm.a` and `libtcc1.a`, run from the repository root

```sh
python3 -B tools/gen-sphinx.py --clang clang-18 --lld ld.lld-18 --check
python3 -B tests/stage2-desktop/check-sphinx.py --bin-dir build/fasm2
```

Omit `--check` to regenerate both includes. Clang builds ELF64 objects,
LLD combines them, and the development build of KTCC links the runtime.
The normal fasm2 build assembles the checked-in includes without rebuilding
the C++ compiler. The combined image retains the console loader and
demand-paged compiler stack.

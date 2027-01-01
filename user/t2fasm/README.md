# T2FASM for KolibriOS64

T2FASM converts the TASM syntax emitted by Borland tools into source for
the FASM macro set. The output contains directives such as `segment`,
`define`, `nextdef` and `endseg`. It requires the corresponding macros
when assembled.

Run `/SYS/DEVELOP/T2FASM [input.asm|-] [output.asm|-]`. Double-quote paths
containing spaces. Each missing argument or `-` selects the console for
that stream. Finish interactive input with Ctrl+D. For example, running
`t2fasm "/my code.asm" /out.asm` writes the conversion to `/out.asm`.

## Source and build

`upstream/t2fasm.cpp` is a byte-for-byte copy of
`programs/bcc32/t2fasm/t2fasm.cpp` from KolibriOS revision
`8d5545ae78b17a01ba5580f8ea35e7a8e899e357`. The generator normalizes the
line endings in a temporary copy, applies `k64/guards.patch` with zero
fuzz and compiles that file as C++17. The patch preserves quoted strings,
skips nested macro bodies, delegates comment and x87 handling to the line
reader and checks the original fixed-size tables. The filter accepts up
to 99 tokens per line and 50 levels of segment nesting. It rejects NUL
bytes, oversized lines and exhausted tables before writing output.

The private headers in `k64/` provide only the interfaces this program
uses. Each original `CSegment` owns a C++ string with a growable buffer.
The process reclaims the buffers on exit. `runtime.c` handles the K64
console, file streams, command line and allocation. `t2fasm.asm` restores
initialized data and invokes the compiler-generated C++ constructors.

Use Python 3, patch and LLVM 18 from the repository root to regenerate
the checked-in `core.inc` or to verify it without writing files.

```sh
python3 user/t2fasm/generate.py --clang clang-18
python3 user/t2fasm/generate.py --clang clang-18 --check
```

The normal fasm2 build uses the checked-in include. To assemble this tool
alone with the same fasm2 bootstrap and include directory, set `FASMG`
and `FASM2_DIR` and run

```sh
mkdir -p build/user-t2fasm
INCLUDE="$FASM2_DIR/include" "$FASMG" -e100 "-iInclude 'fasm2.inc'" \
    "-iInclude '$PWD/user/common/check-layout.inc'" \
    "$PWD/user/t2fasm/t2fasm.asm" build/user-t2fasm/t2fasm.bin
```

With the desktop binaries installed, run
`python3 tests/stage2-desktop/check-t2fasm.py --bin-dir "$BIN_DIR"`,
where `BIN_DIR` contains the boot loader and kernel. The QEMU test checks
the original path and short command, console input and output, complete
output bytes after repeated segment growth and preservation of existing
files on rejected input.

# UDCLI

Run `udcli -64 -s 24 -c 16 /programs/udcli.bin` from Run, or use
`run -c /programs/udcli.bin -64 -s 24 -c 16 /programs/udcli.bin` in TERM.
The original installation path is `/KOLIBRIOS/DEVELOP/UDCLI`.

Use `-16`, `-32` (default) or `-64` for the instruction set. The tool runs
in x86-64 mode. Use `-intel`, `-att`, `-v intel|amd`, `-noff`, `-nohex`,
`-o HEX_PC`, `-s SKIP` and `-c COUNT` for vendor, syntax, layout and range.
Skip and count refer to decoded input bytes. See `-h` and `--version`.

The input can be one binary file or whitespace-separated hex bytes (`-x`).
Omit the file to read stdin in a console. For example, start
`run -c /kolibrios/develop/udcli -64 -x` in TERM, enter `48 89 d8 c3`
and press Ctrl+D. The console uses byte 04 as EOF, so use hex mode or
a binary file for data containing that byte. The terminal owns its title.

File input must be smaller than 768 KiB. Listings have a 1 MiB buffer.
Each successful decoding run replaces `disasm.out` in the working
directory. Invalid options, malformed hex files and oversized listings
leave the previous file in place. The console wraps instruction bytes
after eight bytes. The file keeps all the bytes on one line per instruction.

## Sources and build

`upstream/` retains the original KolibriOS `contrib/other/udcli` C and header
files, including the command-line tool and libudis86 1.7 (Copyright 2002–2007
Vivek Mohan). The decoder retains that version's instruction coverage.
`k64/app.c` provides the freestanding C runtime, console and file adapters,
and the native argument vector. It includes the original CLI with `main`
renamed to `udcli_original_main`. The build applies `k64/udcli.patch` only
to a temporary copy for K64 status returns, validation, help, output
formatting and delaying file replacement. It also bounds the library's
formatting buffers and adapts 32-bit operand formatting to LP64.

Regenerate the checked-in `udcli.inc` with LLVM 18. The normal fasm2 build
assembles `udcli.asm` with that include. The optional `--source` checks the
bundled originals against an adjacent KolibriOS checkout.

```sh
python3 -B user/udcli/generate.py --clang clang-18
python3 -B user/udcli/generate.py --clang clang-18 --source ../kolibrios --check
python3 -B user/udcli/check-console.py --bin-dir build/fasm2
```

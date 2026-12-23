# UDCLI

Run `udcli -64 -s 24 -c 16 /programs/udcli.bin` from Run, or use
`run -c /programs/udcli.bin -64 -s 24 -c 16 /programs/udcli.bin` in TERM.
Each successful invocation replaces `disasm.out` in the current directory.
TERM also displays the listing.

The native frontend accepts one binary file or a whitespace-separated hex
file (`-x`). Use `-16`, `-32` (default), or `-64` for the input instruction
set. The executable itself always runs in x86-64 mode. Other switches include
`-intel`, `-att`, `-v intel|amd`, `-noff`, `-nohex`, `-o HEX_PC`,
`-s SKIP` and `-c COUNT`. Skip and count refer to decoded input bytes.
The input must be smaller than 768 KiB. Listings have a 1 MiB buffer.
There is no stdin mode.

The decoder and both formatters come from KolibriOS
`contrib/other/udcli/libudis86` (udis86 1.7, Copyright 2002–2007
Vivek Mohan). The decoder retains that version's instruction coverage.
Regenerate with `python3 -B user/udcli/generate.py --source ../kolibrios`.
The generator bounds the formatter output and sizes the hexadecimal buffer
for the decoder's instruction session. The regular build uses the generated
include directly.

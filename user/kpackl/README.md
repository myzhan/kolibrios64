# KPACKL

Run `/SYS/DEVELOP/KPACKL "my program.bin"` to compress a writable file
in place. The path can be relative to the inherited working directory.
As in the original Linux utility, the native command runs silently and
exits with status zero. A missing input, an invalid command, an output
that would grow, or a failed staged write leaves the original intact.
The desktop application `/SYS/KPACK` also offers decompression.

The two front ends use the same C LZMA encoder and branch filters.
The input and scratch area use separate native memory blocks. A 256 MiB
file limit matches the whole-file loader. Available memory and space to
stage the replacement also constrain practical sizes.

Regenerate the assembly includes with `python3 tools/gen-kpack.py` using
the adjacent KolibriOS source tree. Assemble the native programs with
fasm2. Run `python3 tests/stage2-desktop/check-kpackl.py --bin-dir build/fasm2`
to verify silent operation, a 12 MiB segmented executable and failed writes.

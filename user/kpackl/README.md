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

## Classic BIOS kernel

A case-insensitive basename of `kernel.mnt` selects KERNPACK. The
compressor preserves the original setup through the B32 stack switch,
filters calls and branches, and writes the relocated LZMA extractor
and KERNPACK trailer. The extractor is i386 code embedded as output
data. KPACKL itself runs as a native 64-bit application. This format
is specific to classic KolibriOS and does not apply to KERNEL64.BIN.

The original 300 KiB input bound is enforced without truncation. The
loader plus compressed stream must fit between 0x280000 and 0x2c0000.
Missing setup, a KERNPACK trailer or a result at least as large as
the input leaves the file intact.

Run `python3 tests/stage2-desktop/check-kernpack.py --bin-dir build/fasm2`
for two self-extracting BIOS tests and invalid inputs. Add
`--classic-image path/to/kolibri.img` for a full boot check. This needs
mtools and a FAT12 debug floppy with an unpacked kernel and debug output
on port 0xe9. The test replaces KERNEL.MNT in a temporary copy and waits
for the panel, desktop icons and completion of AUTORUN.DAT.

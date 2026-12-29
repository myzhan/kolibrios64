# AVRA 1.3.0

AVRA assembles Atmel AVR firmware from the KolibriOS64 console. The C
modules in src/ come from KolibriOS contrib/toolchain/avra/src, written by
Jon Anders Haugum, Tobias Weber and contributors. The upstream modules
retain their GPL-2.0-or-later notices. The combined native application is
available under GPL-3.0-or-later. Source files are normalized to UTF-8
and LF and included together from avra.c.

## Usage

On a writable disk run

    avra --devices
    avra -I /avr -D BAUD=9600 -l /demo.lst -m /demo.map /demo.asm

For example, a small demo.asm for the ATmega328P is

    .device ATmega328P
    .cseg
    start:
        ldi r16, 42
        rjmp start
    .eseg
        .db 1, 2, 3, 4

The default program, EEPROM and AVR Studio object names are demo.hex,
demo.eep.hex and demo.obj. Use -o and -e to override the two Intel HEX
paths. The listing includes an RTC timestamp. Source includes are read
from the current directory, explicit -I directories and the main source
directory. Supply the device register definitions used by your source.
The device table and instruction limits are built in.

## Native port

The original two-pass expression, instruction, macro and segment handling
runs against a small C runtime. Source files use immutable snapshots across
both passes. Parser and output buffers grow within a 64 MiB demand-paged
arena. All output stays in memory until assembly succeeds. Each file is
then written separately. A disk failure during a later write may leave
earlier files published.

The port corrects mismatched string comparison prototypes, aliasing in
the old prefix removal code, .ifndef selection, skipped .elif handling
and the lifetime of an included file's last listing line. It checks
macro expansion, segment ranges, input/output aliases and output errors.
Logical input lines and expanded macro lines are limited to 255 bytes.
The limits are 32 active source files, 255 source records, 65535 lines per
source, 64 nested macro calls and 10 arguments per macro.

The optional COFF/STABS debugger backend uses 32-bit host structures
upstream and is omitted. AVRA rejects --coff, -d, -w and alternate program
formats. The AVR .obj records use the original nine-byte record layout.

## Build and regression

The checked-in core.inc is generated from C. Reproduce it with LLVM 18
from the repository root and assemble avra.asm with fasm2.

    python3 -B user/avra/generate.py --clang clang-18 --check
    python3 -B tests/stage2-desktop/check-avra.py --bin-dir build/fasm2

With a sibling kolibrios checkout, the test builds the original assembler
on the host and compares the original ATmega328P and throttle examples.
Two host compatibility edits define overlapping copies and the listing
separator after an include. Only the timestamp header is excluded from
the listing comparison. Use --require-upstream to require this checkout.
The standalone guest fixtures also check HEX checksums and addresses,
AVR object records, symbols, listings, diagnostics and output protection.

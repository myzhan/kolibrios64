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
    avra --coff -I /avr -D BAUD=9600 -l /demo.lst -m /demo.map /demo.asm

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
directory. The desktop includes 45 original register definition files. For
example, use `.include "m16def.inc"` and pass the directory on the
command line.

    avra -I /kolibrios/develop/avra/include /demo.asm

Run `avra --devices` to check the built-in device list. Both builds
assemble RAMEND loads for 31 of these files. The original device table
lacks ATmega165, 169, 2560, 2561, 3250, 325, 3290, 329, 406, 649, 64,
8535 and AT90PWM2 and 3. Their .device directives report an error.

## Rebuild from the original C files

    tcc @/kolibrios/develop/tcc/build/avra.rsp -o /tmp0/1/avra.bin

The SDK uses the 12 C files and five headers under upstream/ byte for
byte. Separate C bindings in k64/ adapt file buffering, comparison
prototypes, parser state and the 32-bit AVR Studio COFF disk layout.
This build retains the original 255-byte input buffer limit. It can
skip excess text after a semicolon on simple unquoted lines. Use a
separate output directory as the original program can create output
files before the assembly succeeds.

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
Logical input lines and expanded macro lines are limited to 511 bytes.
The limits are 32 active source files, 255 source records, 65535 lines per
source, 64 nested macro calls and 10 arguments per macro.

The AVR .obj records use the original nine-byte record layout. AVRA
rejects -w and alternate program formats.

## AVR Studio COFF

Use --coff for demo.cof or -d /folder/output.cof to enable COFF with a
custom name. Output includes the .text program image with erased flash
bytes in the gaps, and a .bss header. EEPROM stays in the EEPROM HEX file.
The C writer in src/coff.c adapts Bob Harris's original AVRA backend.
It writes fixed-width little-endian headers, six-byte line records and
18-byte symbol and auxiliary entries. AVR code labels are converted from
word to byte addresses. Data labels already use byte addresses.

For source debugging, include LCC-style .stabs and .stabn records.

    .device ATmega328P
    .stabs "demo.c",100,0,0,start
    .stabs "loop:F15",36,0,0,start
    .stabn 68,0,12,start-start
    start: rjmp start

Supported records include source names, function boundaries, line
numbers, nested blocks, global and static data, local variables, arguments
and AVR register ranges. Types can be integer ranges, floating-point
ranges, pointers, aliases and arrays of up to four dimensions. Type 15
defaults to void. Named and anonymous structure, union and enumeration
tags use the original compact LCC syntax.

    .stabs "byte:t1=r1;0;255;",128,0,0,0
    .stabs "state:T2=eidle:0,busy:1,;",128,0,0,0
    .stabs "payload:T3=u1raw:1,0,8;mode:2,0,8;;",128,0,0,0
    .stabs "node:T4=s3next:5=*4,0,16;\\",128,0,0,0
    .stabs "value:3,16,8;;",128,0,0,0

The aggregate size counts bytes. STABS member offsets and widths count
bits. COFF stores ordinary member offsets in bytes and bit-field offsets
and widths in bits. Enums occupy one byte as in AVRA's AVR Studio backend.
Define types before using them. Pointers may refer to the enclosing tag.
References are resolved after the final function and local symbols are
known. Two trailing backslashes inside the quotes continue an N_LSYM
string in the next .stabs record, up to 65535 bytes total. Inline type
assignments can nest up to 16 levels.

Compiler options, include-file markers and local common records are ignored
as in the original backend. Without COFF output the two STABS directives
are skipped. The COFF line table holds up to 65535 records including
function entries, with up to 64 nested blocks.

## Build and regression

The checked-in core.inc is generated from C. Reproduce it with LLVM 18
from the repository root and assemble avra.asm with fasm2.

    python3 -B user/avra/generate.py --clang clang-18 --check
    python3 -B tests/stage2-desktop/check-avra.py --bin-dir build/fasm2

With a sibling kolibrios checkout, the test builds the original assembler
on the host and compares the original ATmega328P and throttle examples
and the structure and union examples from the original COFF writer.
Temporary host compatibility edits define overlapping copies, use the
actual directive name, clear the listing separator after an include and
restore the external COFF field widths on LP64 hosts. The comparison
skips the COFF timestamp and the dated listing header. An independent
decoder checks offsets, line entries, symbol references, register values,
tag indices, member locations, split declarations and a 64-function
fixture ending at the flash limit. Use --require-upstream
to require this checkout.
The standalone guest fixtures also check HEX checksums and addresses,
AVR object records, symbols, listings, diagnostics and output protection.

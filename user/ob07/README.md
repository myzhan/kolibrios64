# Akron Oberon-07 for KolibriOS64

The native compiler uses 64-bit INTEGER, pointer and SET values. It accepts
the original command line. Select kos64exe to generate a K64APP01 program.
The compiler and its output run under TERM.

```text
term --exec /programs/ob07.bin /kolibrios/develop/oberon07/samples/Hello.ob07 kos64exe -out /hello.bin
term --exec /hello.bin "two words" tail
term --exec /programs/ob07.bin /kolibrios/develop/oberon07/source/Compiler.ob07 kos64exe -out /compiler.bin -stk 4
```

Keep the compiler's lib directory alongside it or leave the installed SDK
in place. Rebuilding with the same output basename gives deterministic
images. The compiler embeds that name for diagnostics. Native applications
have a private, growable heap. File.Open uses the KolibriOS one-argument
interface. Use File.OpenMode for an explicit mode. The new target supports
standalone programs. The original i386 system libraries and drivers cannot
be loaded by a K64 process.

Source reference is Anton Krotov's compiler version 1.69, KolibriOS submodule
[07f0da0](https://git.kolibrios.org/KolibriOS/oberon-07-compiler/tree/07f0da001b2c509928456de5dca4bfc601aa16d0).
See LICENSE and the individual module notices, including the LGPL modules.

For a host rebuild on x86-64 Linux, set FASMG to the fasm2 bootstrap
assembler and FASM2_DIR to the fasm2 checkout. From the repository root run
`python3 tools/gen-ob07.py --compiler /path/to/oberon-07-compiler/compiler`.
Keep the upstream compiler next to its original lib directory. The host
compiler first builds the extended Linux compiler. That compiler then
builds the K64 seed. The standard build uses fasm2 to assemble this seed.
The guest test compiles the same sources twice and compares all three
executables.

## Original record layouts

`File.ReadInt` and `File.WriteInt` use four little-endian bytes for i386
files. Reads sign-extend the stored value. Writes store the low 32 bits.
`File.ReadChar`, `File.WriteChar`, `File.ReadBool` and `File.WriteBool` use
one byte each. These six functions report success as a BOOLEAN. Readers
leave the destination unchanged after a short read. The native `Read.Int`
and `Write.Int` continue to use eight bytes.

The SDK's `FB2/Book.ob07` example imports the original FB2 XML parser.
Use `-upper` for its case-sensitive keywords. The [FB2 source notes](../fb2read/README.md)
describe the port and the outstanding graphical work.

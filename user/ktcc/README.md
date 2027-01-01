# TinyCC 0.9.26 for KolibriOS64

Build and run the supplied example in the guest terminal.

```text
tcc -DLIMIT=20 -o /test.bin /kolibrios/develop/tcc/hello.c
/test.bin guest
```

To inspect the two stages separately, compile to an AMD64 ELF64
relocatable object (`ET_REL`) and link it into a native program.

```text
tcc -DLIMIT=20 -c /kolibrios/develop/tcc/hello.c -o /hello.o
tcc /hello.o -o /hello.bin
/hello.bin guest
```

Only the linked `K64APP01` file is ready to launch. Linux x86-64
executables use a different loader and system call ABI. When porting a
Linux program, build its sources against the K64 SDK and adapt any
Linux-specific calls.

The compiler accepts C sources, ELF64 objects, include paths (`-I`), macro definitions
(`-D` and `-U`) and an output name (`-o`). By default it links the sources
into a native x86-64 K64APP01 executable. The target uses 64-bit pointers
and longs. Its header set and C runtime cover a subset of the C library.
See `include/` for the available calls. The runtime formats integers,
characters, pointers, strings, binary64 values (`%f`, `%e`, `%g`, `%a`) and x87
long doubles (`%Lf`, `%Le`, `%Lg`, `%La`), including uppercase variants.
Hexadecimal formatting preserves all significant bits by default. Explicit
precision rounds to nearest with ties to even. Field widths above 4096 and precisions above
1074 return an error. Shared ELF libraries and the original 32-bit KX format
are unsupported. The `%C` and `%S` conversions and their `%lc` and `%ls`
equivalents encode Unicode scalars as UTF-8. A string precision counts bytes
and stops before a partial character. GNU `%Ld`, `%Lu` and `%Lx` read
64-bit integer arguments.

## Compile original KolibriOS projects

Use a writable volume such as `/tmp0/1` for output. These commands read the
unmodified C files installed on the desktop volume.

```text
tcc @/kolibrios/develop/tinybasic/build.txt -o /tmp0/1/tb.bin
tcc /kolibrios/develop/tcc/tinybasic.c -o /tmp0/1/il.bin
tcc -I/kolibrios/develop/tcc/kmatrix /kolibrios/develop/tcc/kmatrix/main.c -o /tmp0/1/k.bin
```

The first command compiles all twelve Tiny BASIC 1.0.4 source files in
the original build order. Its `-Oexe` mode writes C beside the BASIC input
and starts KTCC asynchronously. Use short, simple paths on a writable
volume because the original code has fixed 256-byte filename buffers.
KTCC accepts the original `-nobss` flag. Native K64 executables already
reserve zero-initialized storage without writing those bytes to disk.

The second command builds the separate interactive IL interpreter.
KMatrix uses its project headers for console and fullscreen graphics.
See [man2html](../man2html/PORTING.md) for a four-file build and its
output file precautions.

## Build UnZip and QR Tool

```text
tcc @/kolibrios/develop/tcc/build/unzip60.rsp -o /tmp0/1/uz
/tmp0/1/uz -l /kolibrios/develop/tcc/sqlite.zip
tcc @/kolibrios/develop/tcc/build/qrtool.rsp -o /tmp0/1/qr
/tmp0/1/qr
```

UnZip 6.0 includes the original Kolibri file handling code. It maps
spaces in extracted filenames to underscores. Use unencrypted archives.
See `UNZIP60/LICENSE` for the Info-ZIP license.

The original QR Tool and quirc sources use private headers for the 64-bit
GUI, OpenDialog and image interfaces. Use Ctrl+O to select an image or
pass the image path as the first argument.

## Build the JPEG tools from the KolibriOS SDK

This software is based in part on the work of the Independent JPEG Group.
The unmodified IJG 6b library sources, original Makefile and license in
`LIBJPEG/README` accompany the tools in `JPEG/`. The four public headers
are in `INCLUDE/`. Include `stddef.h` and `stdio.h` before `jpeglib.h`.
Link C clients with `-ljpeg`. The library uses the upstream `jmemnobs`
memory manager and `NO_GETENV`. All working data must fit in memory.

```text
tcc @/kolibrios/develop/tcc/build/cjpeg.rsp -o /tmp0/1/cjpeg
tcc @/kolibrios/develop/tcc/build/djpeg.rsp -o /tmp0/1/djpeg
tcc @/kolibrios/develop/tcc/build/jpegtran.rsp -o /tmp0/1/jpegtran
tcc @/kolibrios/develop/tcc/build/wrjpgcom.rsp -o /tmp0/1/wrjpgcom
tcc @/kolibrios/develop/tcc/build/rdjpgcom.rsp -o /tmp0/1/rdjpgcom
/tmp0/1/cjpeg -progressive /tmp0/1/in.ppm /tmp0/1/a.jpg
/tmp0/1/jpegtran -rotate 90 /tmp0/1/a.jpg /tmp0/1/b.jpg
/tmp0/1/djpeg -bmp /tmp0/1/b.jpg /tmp0/1/b.bmp
/tmp0/1/wrjpgcom -comment K64 /tmp0/1/b.jpg /tmp0/1/c.jpg
/tmp0/1/rdjpgcom /tmp0/1/c.jpg
```

Supply an input PPM and unused output names. The private tool headers
select IJG's two-file command line, buffer I/O and refuse to overwrite
existing output. Use `tcc @/kolibrios/develop/tcc/libjpeg/build.rsp -o /tmp0/1/jpeg.o`
to rebuild all 46 library units as one relocatable ELF64 object. The object
can replace `-ljpeg` at link time.

## Read and write Ogg packets

The SDK supplies the original libogg 1.3.5 sources, `<ogg/ogg.h>` and
`-logg`. The upstream checkout omits the license file, so `LIBOGG/COPYING`
comes from the Homebrew libogg 1.3.5 distribution. Build and run the
packet example on a writable volume with an unused output name.

```text
tcc /kolibrios/develop/tcc/libogg/selftest.c -logg -o /tmp0/1/ot
/tmp0/1/ot write /tmp0/1/data.ogg
/tmp0/1/ot read /tmp0/1/data.ogg
tcc @/kolibrios/develop/tcc/libogg/build.rsp -o /tmp0/1/ogg.o
```

The sample contains synthetic packets and requires no audio codec.
The last command rebuilds both library units into a single relocatable
ELF64 object that can replace `-logg` when linking a program.

## Build and test jbig2dec 0.11

Include `<stddef.h>` and `<stdint.h>` before `<jbig2.h>` and
`<jbig2_image.h>`. Link the decoder with `-ljbig2dec`. The first command
rebuilds a relocatable object from 16 original C sources. The second
builds a client that compares decoded pages with a raw PBM reference.

```text
tcc @/kolibrios/develop/tcc/libjbig2dec/build.rsp -o /tmp0/1/jbig2.o
tcc /kolibrios/develop/tcc/libjbig2dec/selftest.c -ljbig2dec -o /tmp0/1/verify
/tmp0/1/verify /tmp0/1/in.jb2 /tmp0/1/ref.pbm /tmp0/1/out.pbm
```

Use trusted test documents with this historical decoder. The 40 files
under `libjbig2dec/upstream` retain the original KolibriOS bytes.
[LICENSE](libjbig2dec/LICENSE) and [COPYING](libjbig2dec/COPYING) come
from the [original jbig2dec 0.11 archive](https://archive.debian.org/debian/pool/main/j/jbig2dec/jbig2dec_0.11.orig.tar.gz)
(SHA-256 `7e2d8330b36f2765da22043d174827bee0f30db8d78c330904f363275c7dd0b9`).
Its `jbig2dec.c` matches the KolibriOS file byte for byte. See LICENSE
for the GPL version 2 or later terms and exceptions for separately
marked portability files.

To run the original command line decoder, choose a new output path.
PNG stores one page. PBM can hold a sequence of pages. Use `-q -o -`
for binary PBM on standard output, or give separate global and page
streams as the two input arguments. The original `--dump` is a stub.

```text
tcc @/kolibrios/develop/tcc/build/jbig2dec.rsp -o /tmp0/1/jb
/tmp0/1/jb -o /tmp0/1/page.png /tmp0/1/in.jb2
/tmp0/1/jb --hash -o /tmp0/1/pages.pbm /tmp0/1/multi.jb2
```

## Build and test OpenJPEG 1.4.0

Include `<openjpeg.h>` and link with `-lopenjpeg -lm`. The SDK contains
a small test client that creates and verifies synthetic 79×53 images.
Use a writable directory and a new output name.

```text
tcc /kolibrios/develop/tcc/libopenjpeg/selftest.c -lopenjpeg -lm -o /tmp0/1/jp
/tmp0/1/jp write rgb /tmp0/1/image.jp2
/tmp0/1/jp read rgb /tmp0/1/image.jp2
tcc @/kolibrios/develop/tcc/libopenjpeg/build.rsp -o /tmp0/1/openjpeg.o
```

The last command builds a relocatable object that can replace
`-lopenjpeg`. The test client also accepts `gray` for signed 12-bit
samples and `lossy` for the irreversible 9/7 transform, both in J2K
codestreams. The port uses the native C clock and rounds with libm.
KTCC and the installed archive use the original SSE inverse color and
9/7 wavelet transforms. The separate TinyCC frontend builds the scalar
paths from the same sources. The guest regression checks both selections
and cross-decodes the results against an independent scalar build.

To regenerate the seven Tier-1 tables, build OPJLUTS from the original
`t1_generate_luts.c`. Choose a fresh filename. Omit it or pass `-` for
standard output.

```text
tcc @/kolibrios/develop/tcc/build/opjluts.rsp -o /tmp0/1/opjluts
/tmp0/1/opjluts /tmp0/1/t1_luts.h
```

## Build and test Vorbis

Use `-lvorbisfile` for file decoding or `-lvorbisenc` for encoding, followed
by `-lvorbis -logg -lm`. The SDK carries the original 1.3.7 library sources
and headers. This sample writes and verifies a synthetic mono stream.

```text
tcc /kolibrios/develop/tcc/libvorbis/selftest.c -lvorbisfile -lvorbisenc -lvorbis -logg -lm -o /tmp0/1/vt
/tmp0/1/vt write /tmp0/1/test.ogg
/tmp0/1/vt read /tmp0/1/test.ogg
```

Use `@/kolibrios/develop/tcc/libvorbis/build.rsp`, `file.rsp` and `enc.rsp`
in that directory to rebuild the three libraries as relocatable ELF64
objects. Supply a separate `-o` path for each.

The five original Xiph examples take filenames through a shared C entry
point. Supply a plain stereo 44100 Hz, 16-bit PCM WAV file with a 44-byte
header. Choose unused output names. Both decoders produce interleaved
signed 16-bit little-endian PCM without a WAV header.

```text
tcc @/kolibrios/develop/tcc/build/vencode.rsp -o /tmp0/1/vencode
tcc @/kolibrios/develop/tcc/build/vdecode.rsp -o /tmp0/1/vdecode
tcc @/kolibrios/develop/tcc/build/vchain.rsp -o /tmp0/1/vchain
tcc @/kolibrios/develop/tcc/build/vfile.rsp -o /tmp0/1/vfile
tcc @/kolibrios/develop/tcc/build/vseek.rsp -o /tmp0/1/vseek
/tmp0/1/vencode /tmp0/1/input.wav /tmp0/1/test1.ogg
/tmp0/1/vchain /tmp0/1/test1.ogg
/tmp0/1/vdecode /tmp0/1/test1.ogg /tmp0/1/direct.pcm
/tmp0/1/vfile /tmp0/1/test1.ogg /tmp0/1/file.pcm
/tmp0/1/vseek /tmp0/1/test1.ogg /tmp0/1/seek.log
```

`vchain` reports the logical streams and their lengths. `vseek` checks
5000 positions against an in-memory reference. Use a short stereo file
for this test. Omit the last argument to print its progress in the terminal.
For chained files, `vfile` and `vseek` return to sample zero when the initial
libvorbisfile scan has advanced past a short first stream.

## Build the original TinyCC 0.9.26 driver

The SDK ships two installed compilers built from the KolibriOS TinyCC
C sources in `TINYCC/`. Use `/sys/develop/tinycc` for native K64 and
ELF64 output or `/sys/develop/tcc-i386` for ELF32 cross compilation.
The `tcc` command still selects KTCC. The i386 output requires a
separate target environment.

```text
/sys/develop/tinycc -run /kolibrios/develop/tcc/examples/ex3.c 12
/sys/develop/tcc-i386 -c /width.c -o /width32.o
```

The installed `/sys/develop/opjluts` uses the original OpenJPEG generator.
It prints the Tier-1 lookup tables by default or creates a new C header
when given an output path. Existing files are protected.

Run `python3 -B tools/gen-ktcc.py --tool-clients-only` on the host to
regenerate the fasm2 inputs for these three commands, Tiny Libmaker
and Tiny Impdef. The compiler and lookup table builds use the same
response files as the guest with the SDK prefix mapped to a staging
directory. For an in-guest bootstrap, use the commands below. Both compilers
run in 64-bit processes. Use a writable volume such as `/tmp0/1` for output.

```text
tcc @/kolibrios/develop/tcc/build/tinycc.rsp -o /tmp0/1/cc64
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/tinycc.rsp -o /tmp0/1/cc2
/tmp0/1/cc2 -run /kolibrios/develop/tcc/examples/ex3.c 12
/tmp0/1/cc2 /kolibrios/develop/tcc/examples/ex3.c -o /tmp0/1/fib
/tmp0/1/fib 12
```

Both runs print `fib(12) = 144`. The first build uses the installed KTCC.
The resulting compiler can rebuild itself, produce K64APP01 executables
using the static SDK archives, and run a C source with arguments. Use
`-c` for ELF64 objects and `-nostdlib -static` for freestanding ELF.
The self-built x86-64 compiler also links native K64LIB03 modules.
The following commands build a counter and import its function and writable
data. The last command checks unloading and reloading the same module.

```text
/tmp0/1/cc2 -shared -MD -o /counter.k64 /kolibrios/develop/tcc/module/counter.c -lunicode
/tmp0/1/cc2 /kolibrios/develop/tcc/module/client.c /counter.def -o /client
/client
/tmp0/1/cc2 -run /kolibrios/develop/tcc/module/dynamic.c
```

A native shared link writes the module and its sibling `.def` together.
Use `-soname` to specify a different loader path. The driver searches
static archives first, then `name.def` and `libname.def` on the library
paths. Use `-nostdlib -shared` for a freestanding ELF shared object.

An SDK response file contains one argument per line. Blank lines and
lines starting with a semicolon are ignored. Up to 16 levels of nested
files are supported. Each `-include` applies to every C input in order.

KTCC and libtcc support the original 32 levels of nested C headers.
When four kernel file handles are in use, the compiler buffers deeper
inputs and releases their handles before processing child includes.
The Vorbis encoder can include `<vorbis/vorbisenc.h>` directly.

The x86-64 compiler can build all 55 SDK programs. Try these with the
same response files used by the installed compiler.

```text
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/clink.rsp -o /tmp0/1/clink
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/scc.rsp -o /tmp0/1/scc
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/kobra.rsp -o /tmp0/1/kobra
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/gears.rsp -o /tmp0/1/gears
```

Clink uses a same-type variable in a nested aggregate initializer. SCC
opts into `-fimplicit-long` so implicit calls can return 64-bit addresses.
Explicit `int` results keep their usual width. Kobra's transport uses
a locked 64-bit increment when the compiler lacks C11 atomics.

Pass a module's `.def` file with the C inputs for native links or `-run`.
Gears imports 25 TinyGL functions this way. The drawing adapter recognizes
the original input-only `int $0x40` register forms for pixel, text,
rectangle and line drawing. Other services in this form produce an error.

Both compilers can build the original Expat 2.1.0 parser and its two
examples. Use a trusted XML file, or omit the file and type a document
followed by Ctrl+D. Use a file for binary encodings such as UTF-16.
`elements` prints the element hierarchy and `outline` includes attributes.

```text
tcc @/kolibrios/develop/tcc/build/elements.rsp -o /tmp0/1/elements
tcc @/kolibrios/develop/tcc/build/outline.rsp -o /tmp0/1/outline
/tmp0/1/elements /tmp0/1/input.xml
/tmp0/1/outline -
```

For Lua, the font converter and the Info-ZIP stream filter, build from
the terminal on a writable volume. These commands work with `tcc` or
the guest-built `cc64`.

```text
tcc @/kolibrios/develop/tcc/build/lua.rsp -o /tmp0/1/lua
tcc @/kolibrios/develop/tcc/build/luac.rsp -o /tmp0/1/luac
/tmp0/1/luac -o /tmp0/1/demo.luac /kolibrios/develop/lua/console.lua
/tmp0/1/lua /tmp0/1/demo.luac
tcc @/kolibrios/develop/tcc/build/fontconv.rsp -o /tmp0/1/fontconv
/tmp0/1/fontconv /kolibrios/develop/tcc/fontconv/char2.txt /tmp0/1/char2.mt -1
tcc @/kolibrios/develop/tcc/build/funzip.rsp -o /tmp0/1/funzip
/tmp0/1/funzip -o /tmp0/1/first.c /kolibrios/develop/tcc/sqlite.zip
```

Run Lua console scripts from Terminal. Start graphical scripts such as
`/tmp0/1/lua /kolibrios/develop/lua/calc.lua` from Run. Lua 5.2 bytecode
uses 64-bit sizes. Load bytecode only from trusted sources. The font
converter takes `-0` for the fixed-width sheet and `-1` for variable widths.
FunZip reads the first ZIP member or a single gzip member. Pass `-` to read
stdin. The optional `-o` requires a new file and keeps warnings out of the
binary output. Encrypted input is unsupported.

Build the i386 cross compiler with
`tcc @/kolibrios/develop/tcc/build/i386.rsp -o /tmp0/1/cc32`.
Supply matching headers and libraries for that target. K64 cannot run
i386 ELF files. The original version banner reports Linux for the ELF
targets. Select the compiler explicitly since neither driver dispatches
to a companion with `-m32` or `-m64`.

Private `TINYCC/K64` files handle timing, target selection, native
startup, linking and execution. The original compiler sources remain
unchanged. The x86-64 build returns zero on fallthrough from `int main`.

## Build and use the COFF tools

KTCC compiles both original utilities without source changes. The resulting
64-bit executables process i386 object files. See [Clink](../clink/README.md)
and [Obj2Def](../obj2def/README.md) for their input and output constraints.

```text
tcc -Werror /kolibrios/develop/tcc/clink/main.c -o /tmp0/1/link32
tcc -Werror /kolibrios/develop/tcc/obj2def/main.c -o /tmp0/1/def32
```

The SDK also includes a native example in `/KOLIBRIOS/DEVELOP/TCC/COFF`.
The following shell commands assume an empty writable working directory.
The installed tools handle the two 64-bit pointers in each export record.

```text
run -c tcc -Werror -c /kolibrios/develop/tcc/coff/wide.c -o impl.o
run -c tcc -Werror -c /kolibrios/develop/tcc/coff/table.c -o exports.o
run -c /kolibrios/develop/utils/objconv -fcoff64 impl.o impl.obj
run -c /kolibrios/develop/utils/objconv -fcoff64 exports.o exports.obj
run -c /sys/develop/clink --no-undefined impl.obj exports.obj -o joined.obj
run -c /kolibrios/develop/utils/objconv -felf64 joined.obj round.o
run -c tcc -shared round.o -o wide.k64
run -c /sys/develop/obj2def --library /tmp0/1/wide.k64 joined.obj
run -c tcc /kolibrios/develop/tcc/coff/client.c joined.def -o client.bin
run -c ./client.bin
```

Use the actual absolute path of `wide.k64` for `--library` if working
outside `/tmp0/1`. The client prints `wide_add returned 8589934599`.
For a static link, replace `joined.def` with `round.o`.

## Embedding TinyCC

The SDK ships `libtcc.h`, `libtcc.a` and the original C example.

```text
tcc /kolibrios/develop/tcc/libtcc_test.c -ltcc -o /libtest.bin
term --exec /libtest.bin
```

The example compiles a string, registers an application function with
`tcc_add_symbol`, calls `tcc_relocate(s, TCC_RELOCATE_AUTO)` and looks up
`foo`. The output includes `fib(32) = 2178309` and `add(32, 64) = 96`.
Release the context with `tcc_delete` after the last call into the module.

One compiler context can be live per process. Use it from one thread.
Choose the output type before submitting source code.

- `TCC_OUTPUT_EXE` builds a K64APP01 executable. Call `tcc_output_file`
  after adding source files, strings, objects or libraries. Use `-nostdlib`
  with a custom `_start` to omit the C runtime.
- `TCC_OUTPUT_OBJ` writes ELF64. `TCC_OUTPUT_DLL` writes a K64LIB03 module.
- `TCC_OUTPUT_PREPROCESS` writes directly to standard output during each
  `tcc_add_file` or `tcc_compile_string` call. Use `-P` to omit line markers.
- `TCC_OUTPUT_MEMORY` loads the code into the caller's process.

Memory output uses SYS_PROCESS 90 and the same size limits as file modules. The kernel assigns the base and separates RX from RW/NX.
A NULL relocation argument reports the memory span. Caller-supplied
addresses are unsupported. Memory code runs in the calling process and
can use its full privileges. Only compile trusted inputs.

The adapter binds common C functions such as `printf` and `malloc`.
Register other callbacks explicitly. Pass space-separated options to
`tcc_set_options`. Double quotes group paths with spaces. The compiler
accepts joined and separate operands for `-D`, `-U`, `-B`, `-I`, `-L`,
`-l`, `-isystem`, `-iwithprefix` and `-MF`. Configure the search paths
and `-nostdinc` before choosing the output type. Source dialect, warning,
`-f`, `-O`, `-P` and `-C` switches follow the driver rules below.

Use `-static`, `-nostdlib`, `-u`, `-e` and `-Wl,` with the applicable output
types. The library queues `-l` until final link and remembers the
whole-archive setting at each request. The API call `tcc_add_library`
resolves references immediately, so submit callers first. For a DLL,
`-soname` requests a sibling definition file naming the installed module.
Use `-g` with objects or executables and `-MD` with file outputs. The
compiler restores previous debug, dependency and definition files if
the final output fails to commit. A storage failure during restoration
can still prevent recovery.

`<stdlib.h>` declares `alloca`. Its fasm2 implementation in `libtcc1.a`
aligns stack allocations to 16 bytes. The executable linker pulls it in
on demand. For memory output, call `tcc_add_library(s,"tcc1")` if needed.

## Running C source

```text
tcc -run /kolibrios/develop/tcc/hello.c guest
```

The first input after `-run` becomes `argv[0]`. The remaining words are
program arguments, including empty strings and literal `@names`. Put extra
translation units before `-run`. The encoded argument block must fit in
4096 bytes with at most 129 entries including the source name. File output
options conflict with this mode.

Interpreter options may follow `-run` or share one quoted argument with it.
For example, `tcc "-run -I/inc -L/lib -lfoo" /main.c hello` compiles the
script before selecting members of libfoo.a. It passes `hello` to main.
Libraries specified before `-run` retain their original link order.

The compiler exclusively creates a temporary KTxxxxxx.TMP in the working
directory. This requires a writable directory. It waits for the foreground
child, removes the file and returns the child's 32-bit exit status. Use
`-bench` for compilation statistics and `-Wname` or `-Wno-name` to select
individual TinyCC warnings.

### Standard input

Use `-` for one source stream in place of an input file, as in
`tcc -run -`, `tcc -E -P -` or `tcc -c -o /part.o -`. Type or paste
the source and press Ctrl+D to end it. The compiler reads raw text
without line editing or echo. Bytes after the delimiter are left for
the foreground program. For `-run -`, the program sees `-` as
`argv[0]`. An unnamed first source defaults to `a.out` for file
output. Dependency rules list actual headers and other files.

In libtcc, `tcc_add_file(s, "-", TCC_FILETYPE_C)` reads the caller's
standard input, including redirection by `freopen`. Each call consumes
one stream up to EOF or Ctrl+D. Binary objects require a pathname.

### TinyCC examples and tcclib.h

The compiler examples live in `/KOLIBRIOS/DEVELOP/TCC/EXAMPLES`.
In Shell, run `/kolibrios/develop/tcc/examples/ex1.c` directly.
The Shell recognizes the original `#!/usr/local/bin/tcc -run` header
and `#!/usr/bin/env tcc -run`. It invokes the installed compiler on
the foreground console, preserving arguments and reporting the child's
exit status. A header can supply include paths, macros, library search
paths, libraries and selected language, warning and optimization flags.
For example, `#!/usr/local/bin/tcc -run -I"/inc dir" -D OFFSET=2 -L/lib -lfoo`
links the script with libfoo.a. The Shell rejects extra sources, output
options, response files, missing operands and unmatched quotes in the header.
A literal `@name` after the script path still goes to the program.

Use the guest compiler directly from Run or the terminal.

```text
tcc -run /kolibrios/develop/tcc/examples/ex1.c
tcc -run /kolibrios/develop/tcc/examples/ex2.c 42 6 7
tcc -run /kolibrios/develop/tcc/examples/ex3.c 12
tcc -run /kolibrios/develop/tcc/examples/ex4.c
tcc -run /kolibrios/develop/tcc/examples/ex5.c
```

EX1 and EX5 print a greeting through different headers. EX2 searches for
an arithmetic expression using at most 20 numbers. EX3 computes Fibonacci
numbers recursively. EX4 queries the logical desktop size and pixel depth
through system function 175. The port uses the native desktop in place of
the X11 display connection in the upstream example.

`<tcclib.h>` includes the native stdlib, stdio, string, stdarg and dlfcn
interfaces. The implicit CRT and the explicit `-lc` archive both supply
the C entry points. The generator checks all 47 function names against
the upstream TinyCC header.

## Language and linking options

`-std=c99` and `-std=c9x` disable TinyCC and GNU extensions and define
`__STRICT_ANSI__`. Use `-std=gnu99` or `-std=gnu9x` to enable extensions.
These switches control the TinyCC 0.9.26 parser. They do not check every
ISO C constraint.

KTCC also accepts the C11 type queries `_Generic` and `_Alignof(type)`,
and `_Static_assert(condition, "message")` at file scope, in blocks and
inside structs or unions. The `static_assert` macro in `<assert.h>` is
available even when `NDEBUG` disables runtime assertions. This leaves the
advertised C standard unchanged.

An expression of compatible struct or union type initializes an entire
member of an automatic object. KTCC preserves the next positional field,
including when the record occurs inside an array of inferred length.
When braces are elided and a nested member matches instead, KTCC passes
the parsed value down to that member. Calls in these expressions run once.

`<stdalign.h>` provides `alignas`, `alignof` and both C11 feature macros.
Use `_Alignas(type)` or a constant power of two up to 4096 bytes on
objects and non-bit-field members. Zero has no effect. The strongest
specifier on a declaration applies to every declarator and cannot
reduce the type's natural alignment. Explicit requests on different
declarations must agree. Local storage over 16-byte alignment uses
padded frame slots or an aligned VLA base. Aligned records retain
their stride, stack argument and return alignment across calls.
`__alignof__(object)` reports the declared object alignment while
`_Alignof(type)` queries the type itself.

For example, `_Generic((x), long: print_long, long long: print_ll)(x)`
selects a function without evaluating the controlling expression. Only
the selected expression executes. Both integer types occupy eight bytes
on this target, but a selector distinguishes them, including the `L` and
`LL` suffixes. The legacy function declaration and linker ABI are unchanged.

GNU `__builtin_choose_expr(condition, yes, no)` requires an integer
constant expression. Both arms are checked, and only the selected
arm executes. Its original type, array size and lvalue or function
designator are preserved. This supports newlib's nested `__generic`
and real-valued `tgmath` selection macros. In
`__builtin_types_compatible_p`, distinct enum tags compare unequal,
and the scalar names `float _Complex`, `double _Complex` and
`long double _Complex` are recognized for type queries only.
Complex storage, arithmetic and calls remain unsupported.

The GNU variadic builtins work without headers. Use
`__builtin_va_list`, `__builtin_va_start(ap, last)`,
`__builtin_va_copy(copy, ap)`, `__builtin_va_arg(ap, type)` and
`__builtin_va_end(ap)`. The list has the same one-element array type
as `va_list` in `<stdarg.h>`. Each copy advances independently. Request
the promoted type (`int` for small integers and `double` for `float`).
The AMD64 prologue follows the fixed arguments past six integer and
eight SSE argument registers, accounting for a hidden return pointer.
Two-double records use two SSE slots. For records of up to 16 bytes,
KTCC classifies each eightbyte independently, including nested records,
member arrays and unions. For example, both `struct { long n; double x; }`
and the reversed layout use one integer register and one XMM register.
If either bank is exhausted, the whole argument goes on the stack
and a later scalar can still use the other bank. Mixed results use
RAX and XMM0. Variadic access reconstructs the record in a private
temporary, preserving the register save area for copies of the list.
Freestanding links need the TinyCC `__va_start` and `__va_arg`
helpers and `memmove` for list copies.

GNU scalar machine modes work in typedefs, parameters, variables and
fields. For example, `typedef unsigned int Addr __attribute__((mode(pointer)));`
selects unsigned long on SysV AMD64. Integer modes `QI`/`byte`, `HI`,
`SI` and `DI`/`word`/`pointer` preserve signedness and select 1, 2, 4
and 8 bytes. Floating modes `SF`, `DF` and `XF` select float, double
and x87 long double. Either `mode(DI)` or `__mode__(__DI__)` spelling
works before the name or as a declarator suffix. KTCC diagnoses
incompatible mode classes, unsupported modes such as TI or vector
modes, and attributes applied directly to arrays, pointers or functions.

KTCC accepts GNU `packed` and `__packed__` on a structure or union
after the keyword or the closing brace. This includes the original
clayer declarations for buf2d, BoxLib and msgbox. Pointers remain 64
bits. Explicit field alignment and tail padding for an aligned record
are preserved. On AMD64, small records containing unaligned scalar
fields use the memory calling convention, including for returns and
variadic arguments. Bit fields retain TinyCC's storage-unit layout.

The GNU builtins `__builtin_memcpy`, `__builtin_memmove`,
`__builtin_memset`, `__builtin_memcmp`, `__builtin_memchr`,
`__builtin_strlen` and `__builtin_strcmp` accept calls without
`<string.h>`. They use 64-bit pointers and `size_t`. KTCC folds
comparisons, lengths and bounded byte searches on narrow string
literals, including concatenated literals and constant offsets.
Other calls link to the corresponding C functions. Freestanding
programs linking with `-nostdlib` must supply those functions.

Use `__builtin_prefetch(address[, write[, locality]])` for the cache
hints used by newlib's list iterators and FFmpeg. Both read (0, default)
and write (1) intent use baseline x86-64 instructions. Locality 0, 1,
2 and 3 (default) select PREFETCHNTA, PREFETCHT2, PREFETCHT1 and
PREFETCHT0 respectively. Intent and locality must be constants.
The address expression runs once. The hint does not read the object.

`__builtin_expect(value, expected)` and
`__builtin_expect_with_probability(value, expected, probability)` return
the value as a 64-bit signed long. The probability must be a constant
in [0, 1]. `__builtin_assume_aligned(pointer, alignment[, offset])`
returns the pointer as `void *` and evaluates the optional integer
offset. Alignment is a constant power of two in bytes. KTCC checks
these hints without reordering branches or changing memory accesses.

The preprocessor implements `__has_builtin(identifier)` in directives
and ordinary C expressions. It recognizes KTCC's builtins, including
the supported `__sync_` and `__atomic_` operations. Unknown identifiers
yield zero. A wrapper macro can expand an alias before querying it.
Clang's `__builtin_assume(condition)` checks a scalar expression
without evaluating it. KTCC does not optimize based on that promise.
`__builtin_trap()` and `__builtin_unreachable()` emit x86 UD2 when
evaluated. Reaching either instruction faults the calling program.

GNU x86 CPU dispatch works in executables, freestanding code and
libtcc. `__builtin_cpu_init()` probes the CPU and
`__builtin_cpu_supports("sse2")` queries the executing CPU each
time. Queries use string literals and return 0 or 1. Supported names
include MMX and SSE through `sse4.2`, `popcnt`, `aes`, `bmi`, `bmi2`,
`lzcnt`, `x86-64`, `x86-64-v2` and `x86-64-v3` (lowercase). For
AVX, AVX2, F16C, FMA and other YMM features, KTCC checks the CPU,
OSXSAVE and XCR0 before reporting support. A CPU without an enabled
YMM context uses the FXSAVE64 path. AVX-512 and v4 stay unavailable.
These queries can dispatch to separately assembled vector routines.
They do not enable automatic vectorization in TinyCC. For vendor
checks use `__builtin_cpu_is("intel")` or `__builtin_cpu_is("amd")`.
The compiler rejects unknown names and microarchitecture queries.

For direct feature queries, include `<cpuid.h>`. The `__cpuid` and
`__cpuid_count` macros issue the instruction directly. Use
`__get_cpuid_max`, `__get_cpuid` or `__get_cpuid_count` to check the
basic or extended leaf range. The caller checks subleaf availability
for the specific leaf. Before issuing `xgetbv` with ECX zero, check
`bit_OSXSAVE` in leaf 1 ECX. The inline assembler also accepts
`rdtscp`, `lfence`, `mfence`, `sfence`, `pause` and `vzeroupper`.

The standalone AS frontend and inline assembler accept all 16 general
registers including the byte, word and dword aliases of R8 through R15.
Use 64-bit base and index registers for native pointers. Explicit 32-bit
address registers request address-size override. Mixed widths and RSP
as index are rejected. RIP-relative references accept a label or a literal
displacement. AH, BH, CH and DH cannot share an instruction with a REX
prefix. SPL, BPL, SIL and DIL require one.

Explicit inline clobbers of R12 through R15 preserve the caller's
registers. General-purpose constraints still allocate from the original
eight registers. The extended names are available directly in the template.
The encoding test compares 485 instructions with fasm2, exercises
clobbers and indexed loads above 4 GiB and checks 25 invalid forms.

The AT&T inline assembler accepts explicit `%xmm0` through `%xmm15`
and their clobber names. Use `%%` for literal register names in
extended asm. SSE2 packed operations, aligned and unaligned moves,
streaming stores, byte masks and shuffles are available. Check CPU
support before using the SSSE3 or SSE4.1 forms or issuing AVX
instructions. General AVX assembly remains unsupported.

Use the GNU `"x"` constraint to allocate an XMM register for a 32-bit
or 64-bit scalar or a 4-, 8- or 16-byte structure or union in memory.
For example, `asm("mulsd %1,%0" : "+x"(value) : "x"(scale))` multiplies
two doubles. XMM0 through XMM15 are available. The allocator honors
explicit clobbers, named and numeric matching constraints, early
clobbers and read/write outputs. An `"xm"` input can use memory when no
register is free. Scalar moves preserve the raw bits. A 16-byte operand
uses unaligned MOVDQU, so a packed field needs no alignment padding.
KTCC defines `__SSE__` and `__SSE2__` for the x86-64 baseline.
The installed `<xmmintrin.h>`, `<emmintrin.h>`, `<tmmintrin.h>` and
`<smmintrin.h>` provide 114 operations for single and double precision,
packed integers, shuffles, streaming transfers and fences. Use
`__builtin_cpu_supports("ssse3")` or `__builtin_cpu_supports("sse4.1")`
before calling the optional instructions. Use the unaligned load and
store forms for buffers without 16-byte alignment.

The headers declare `__m128`, `__m128i` and `__m128d` as 16-byte vectors
using `__attribute__((vector_size(16)))`. A vector uses one XMM register
for both halves under the SysV AMD64 ABI, including for callbacks and
variadic arguments. A record holding two ordinary doubles still uses two
registers. Unaligned loads and stores keep packed fields usable.

Use scalar indexing, casts between vector types or binary operations
on matching vectors. Floating point lanes support +, -, * and /.
Integer lanes support +, -, &, | and ^, with multiplication for 16-bit
lanes. Other widths of vector, implicit broadcasts and the full GCC
vector expression language are outside this subset.

`tests/stage2-desktop/check-ktcc-simd.py` compares the guest compiler's
instruction bytes with fasm2 and all 114 operations with Clang's own
headers. It links KTCC and Clang callers and callees in both directions
and compares object files produced before and after self-hosting. It
checks ten vector typedefs from Mesa's OpenCL header and compiles
Mesa 10.6.0's original `sse_minmax.c`,
`streaming-load-memcpy.c`, `u_sse.h` and llvmpipe triangle mask helpers
with small platform headers. It also checks the original FFmpeg 2.8
Snow SSE2 horizontal transform against the same function compiled
independently with Clang. The scalar transform differs at two positions
in the width-128 input, where the SIMD source uses different rounding
at the start of the third lifting step.

Include `<alloca.h>` to use caller-frame `alloca(n)` without a runtime
helper. KTCC implements `__builtin_alloca(n)` and the GNU
`__builtin_alloca_with_align(n, bits)` and
`__builtin_alloca_with_align_and_max(n, bits, max_bytes)` variants.
The alignment is a constant power of two in bits, from 8 to 2^31.
The stack stays at least 16-byte aligned. The optional constant maximum
is advisory. Define `_GNU_SOURCE` before `<string.h>` for `strdupa` and
`strndupa`. Storage lasts until the function returns, including when
allocated inside a VLA scope. Repeated allocations accumulate. A zero
size or pointer arithmetic underflow returns NULL. Callers must bound
the size to the available stack. The original external `alloca` entry
in libtcc1 remains available.

`<math.h>` provides C99 `fpclassify`, `isfinite`, `isinf`, `isnan`,
`isnormal`, `signbit` and the six ordered/unordered comparison macros.
The compiler classifies binary32, binary64 and x87 extended values in
their original precision. Comparisons with a quiet NaN are unordered.
These operations and `HUGE_VAL`, `HUGE_VALF`, `HUGE_VALL`, `NAN` and
`INFINITY` work without linking libm. The five result codes passed to
`__builtin_fpclassify` must be integer constants. The `__builtin_nan`,
`__builtin_nanf` and `__builtin_nanl` constructors accept an empty string.

For naturally aligned 1, 2, 4 and 8 byte integer and pointer objects,
KTCC emits x86-64 scalar atomics directly. The GNU `__atomic_load_n`,
`__atomic_store_n`, `__atomic_exchange_n` and `__atomic_compare_exchange_n`
operations include failure writeback through the expected pointer. Both
`__atomic` and `__sync` support the fetch-before and fetch-after forms
of add, sub, and, or, xor and nand. GNU pointer increments count bytes.
The legacy lock, compare-and-swap and synchronize operations, byte flags,
thread and signal fences and the six `__ATOMIC_*` memory orders work in
the guest compiler and libtcc. Weak CAS uses the strong instruction.
The compiler may strengthen weaker orders to sequential consistency.
The legacy optional list of protected variables remains unsupported.

The installed `<stdatomic.h>` includes the C11 integer and boolean
aliases, pointer-sized aliases, `atomic_flag`, fences and explicit and
default-order operations. The compiler also accepts the `__c11_atomic_*`
operations used by the original KolibriOS newlib header.
`_Atomic(type)`, `_Atomic int` and `int * _Atomic` preserve atomicity on
lvalues. An aligned x86-64 scalar load uses a single MOV. Stores use
memory XCHG, integer and pointer increments use LOCK XADD, and other
compound assignments retry LOCK CMPXCHG with a saved address and right
operand. C11 pointer arithmetic counts elements, including negative
offsets. The lock-free query checks both size and natural alignment.

For `_Atomic(float)` and `_Atomic(double)`, loads, stores, exchange and
compare-exchange transfer the exact IEEE bits. Compare-exchange distinguishes
positive and negative zero and matches identical NaN payloads. Floating
increment, decrement, compound arithmetic and the `atomic_fetch_add` and
`atomic_fetch_sub` extensions use a CMPXCHG retry loop. The address and
operand are evaluated once. A mixed compound expression converts its result
back to the destination type after arithmetic.

GNU `__atomic_load(p,out,order)`, `__atomic_store(p,in,order)`,
`__atomic_exchange(p,in,out,order)` and
`__atomic_compare_exchange(p,expected,in,weak,success,failure)` also
accept pointers to fixed-size structures and unions. The target must be
aligned to its size of 1, 2, 4 or 8 bytes. The other buffers point to the
same object type. Comparison includes padding bytes. On failure the
observed representation is copied to `*expected`.

C11 atomic aggregates, bit-fields, 16-byte values, `long double` objects
and pointer arithmetic on variable-length array types remain unsupported.
The guest regression
`tests/stage2-desktop/check-ktcc-stdatomic.py` checks native instructions,
object equality across bootstrap stages and two competing threads.

The integer builtins `__builtin_bswap16`, `__builtin_bswap32` and
`__builtin_bswap64` return unsigned values of the indicated width.
`__builtin_clz`, `__builtin_ctz`, `__builtin_ffs`, `__builtin_popcount` and
`__builtin_parity` accept 32-bit integers. Append `l` or `ll` for 64-bit
`long` or `long long` operands. All of these accept integer constant
expressions in initializers and generate inline baseline x86-64 code for
variable operands. No POPCNT, LZCNT or BMI instructions are required.
For zero, `ffs` returns zero. KTCC returns the operand width for
`clz(0)` and `ctz(0)`, which have undefined results in GCC.

Use `__builtin_add_overflow(a, b, &result)`, `__builtin_sub_overflow`
or `__builtin_mul_overflow` for checked integer arithmetic. The generic
forms preserve mixed signedness and compare the full result against the
range of the destination. They store its low bits even on overflow and
return a `_Bool`. The result must point to a writable signed or unsigned
8-, 16-, 32- or 64-bit integer. The typed forms, e.g.
`__builtin_sadd_overflow` and `__builtin_umulll_overflow`, convert
both inputs to the selected type first. Use `s` or `u` before the operation
and append `l` or `ll` after it for the 64-bit variants.

Use `__builtin_add_overflow_p(a, b, type_expr)`,
`__builtin_sub_overflow_p` or `__builtin_mul_overflow_p` to check the
range without storing a result. The third expression supplies the
integer width and signedness, including the declared width of a bitfield.
Its side effects still run once. For example,
`__builtin_add_overflow_p(255, 1, (unsigned char)0)` is true and can
be used in a constant initializer. Boolean and enum result types are
rejected. The input types are limited to the compiler's 64-bit integers.

As in the original compiler, a nonzero numeric `-O` level defines
`__OPTIMIZE__` and `-O0` removes it. This only affects preprocessing.
Use `-iwithprefix dir` for a system include directory under the current
`-B` path.

Use `-f` or `-fno-` with `unsigned-char`, `signed-char`, `common`,
`leading-underscore`, `ms-extensions`, `old-struct-init-code`,
`dollars-in-identifiers` and `normalize-inc-dirs`. The signedness of
plain char also selects CHAR_MIN and CHAR_MAX. The native executable ABI
requires unprefixed names, so use `-fleading-underscore` only with
`-c`, `-r` or `-shared`. With `-fcommon`, partial links retain ELF COMMON
symbols, including the largest size and alignment from tentative definitions.

`-x c` selects C input regardless of suffix. `-x none` restores detection.
By default, `.s` selects raw GNU assembly and `.S` also runs the preprocessor.
Both `-x assembler` and `-x assembler-with-cpp` enable preprocessing as
in the original KTCC. These guest options use TinyCC's assembler syntax.
The operating system and native assembly applications build with fasm2.

`-nostdlib` skips automatic C runtime and library inclusion. Without an
explicit entry name, define exactly
one global function `int _start(char *raw_args)` or
`int __k64_start(char *raw_args)`. The minimal K64APP01 entry template
passes the raw argument string and exits with the returned status. The
system call stubs remain available. This mode cannot be combined with
`-run`.

## Main thread stack

Use the original KTCC option `-stack=bytes` to place the main stack in a
separate 64-bit address range. For example, `tcc -stack=33554432 -run /big.c`
reserves 32 MiB with an initial stack pointer of `0x430000000`. Decimal and
hexadecimal sizes from 1 through 134217728 round up to 4 KiB. The stack
grows down. Accessing a previously untouched page creates a zero-filled
private mapping with read and write permissions. This also applies to
system calls that write into uninitialized local buffers. The kernel
counts resident pages and releases them when the process exits.

Use `-Wl,--stack,bytes` or pass the same option to `tcc_set_options` for
`TCC_OUTPUT_EXE`. The option works with compact and segmented executables,
including imports. It leaves worker thread stacks unchanged. Omitting the
option preserves the original executable layout. Older kernels that do
not implement the stack flag reject programs that request it.

The shipped KTCC, XD Pascal and C-- drivers each reserve a 16 MiB
main stack to isolate recursive parsing from the argument and worker
pages. The three frontends require a kernel with `PROCESS_IMAGE_STACK`.
The native generator checks x87 frame slots because a split 80-bit
store on QEMU TCG corrupted an unrelated heap page during Pascal
compilation. The guest-built compiler retains its original C sources.

## Linker options

Use `-Wl,` to pass comma-separated linker options. Long names can have
one or two leading dashes. The value may follow a comma or an equals
sign. For example, `-Wl,-soname=/lib/math.k64` and
`-Wl,--soname,/lib/math.k64` select the same runtime library name.
Unsupported linker options are errors.

```text
tcc -static /app.o -L/libs -lcalc -o /app.bin
tcc -shared -soname /lib/math.k64 /math.o -o /stage/math.k64
tcc -Wl,-nostdlib,-Ttext=100402000,--section-alignment=1000 -e boot /boot.c
```

`-static` restricts every `-l` lookup to `libNAME.a` and rejects explicit
module definitions and `-shared`. The normal C runtime is still available.
For shared modules, `-soname NAME` changes the `LIBRARY` line in the generated
definition. Install the module at that location before starting its clients.

As in the original KTCC linker, `-Ttext` and `-section-alignment` take
hexadecimal values. They apply to native executables. The text address
must follow the K64APP01 startup and import tables, satisfy section
alignment and fit in the RX range from 0x100400000 to 0x1005FFFFF.
The minimum section alignment must be a power of two between 0x10 and
0x200000. The loader's RX and RW bases remain fixed.

The native linker also provides these ELF64 controls.

- `-e NAME` or `--entry=NAME` selects a global function with signature
  `int NAME(char *raw_args)`. It receives the original argument string.
  The default adapter for `main` is omitted. To run exit handlers or
  flush buffered streams, call `exit(status)` explicitly. The entry must
  be defined in executable code. This option requires an executable
  output and cannot be used with `-run`.
- `-u NAME` or `--undefined=NAME` adds an unresolved global before archive
  selection. A partial link may carry the reference to the next link.
  An explicit entry name also triggers archive extraction.
- `--whole-archive` includes all members of subsequent archives until
  `--no-whole-archive` restores selection by unresolved references.
- `--start-group -lfirst -lsecond --end-group` resolves circular references
  among the listed archives. Each group closes before the following input.
  Nested command-line groups are rejected. In libtcc, put the whole group
  of deferred `-l` requests in one call to `tcc_set_options`.
- `--defsym=NAME=EXPRESSION` defines an absolute symbol without allocating
  storage. In C, declare `extern char NAME[]` and use its address as the
  value. The assembler and partial links accept constant arithmetic.
  Native executable links can also refer to input symbols, script
  definitions and output blocks, for example `--defsym=second=table+8`.
  Use `-u` or `EXTERN` to pull a referenced symbol from an archive.

```text
tcc -r -u init -Wl,--defsym,limit=0x10000002a /libcalc.a -o /part.o
tcc -r -Wl,--whole-archive /libcalc.a -Wl,--no-whole-archive /libutil.a -o /all.o
```

### Linker scripts

The driver and libtcc accept linker scripts in `.ld`, `.lds`, text `.a`
and text `.so` files. For example, a library with circular references
can supply the following script.

```text
OUTPUT_FORMAT(elf64-x86-64)
GROUP("objects/first part.a", -lsecond)
INPUT(extra.o)
```

`INPUT` processes its files in order. `GROUP` revisits indexed archives
until no further member is needed. The linker retains the member map and
snapshot of each such archive during the group. Objects, unindexed
archives and whole archives are loaded once. Use quotes for filenames
with spaces. Relative filenames resolve against the containing script,
the current directory and then the library search paths. A `-l` name uses
the ordinary library search, with text `libNAME.so` as a final fallback
per directory for dynamic links. K64 uses native modules and definitions.
ELF shared libraries are unsupported.

As in the original KTCC, `TARGET` and `OUTPUT_FORMAT` do not change the
target and `AS_NEEDED` entries are skipped. Each top-level script allows
16 nested files, 4,096 input references and 1 MiB of script text in total.
Referenced files participate in dependency tracking and output protection.

### Native layout scripts

KTCC and LD accept `-T file`, `-Tfile`, `--script file` and `--script=file`.
With libtcc, select `TCC_OUTPUT_EXE` and pass the script to
`tcc_add_file`. A minimal script matching the original E80 layout is

```text
ENTRY(Start)
SECTIONS {
  .text 0 : { *(.text) }
  .data : { *(.data) hEnd = .; }
  .bss  : { *(.bss) }
  Memory = .;
  /DISCARD/ : { *(.comment) *(.drectve) }
}
```

For a raw C entry `int Start(char *args)`, link with
`ld -nostdlib -T kolibri.ld program.o -o program`. The input objects
must be AMD64 ELF objects. The native loader supplies the image header
and startup. A zero text origin places code after these bytes. `-e`
overrides `ENTRY`. The linker rejects `-Ttext` together with `SECTIONS`.

- `INCLUDE` reads another input relative to this script. `SEARCH_DIR`
  adds a directory relative to this script for subsequent library
  requests. `-l:filename` looks for that exact name. `EXTERN(a,b)`
  requests the symbols before archive selection.
- Output blocks follow the loader order of executable and read-only
  data (`.text`, `.rodata`, `.rdata`), writable data (`.data`) and zeroed
  storage (`.bss`). Select sections by exact name or trailing wildcard.
  The first match wins. Unmatched sections follow in their own segment.
  `COMMON` uses merged BSS. `KEEP` preserves the existing selection since
  this linker retains all sections. `/DISCARD/` accepts non-loaded metadata.
  The runtime places callback arrays separately.
- Symbol assignments and `BYTE`, `SHORT`, `LONG` and `QUAD` fields accept
  unsigned 64-bit expressions. Decimal and hexadecimal numbers may have
  a K or M suffix (1024 or 1048576). Arithmetic wraps modulo 2^64.
  Use parentheses, unary `+`, `-`, `~`, arithmetic `+ - * / %`, shifts
  `<< >>` and bitwise `& ^ |`. Division by zero and shifts outside 0..63
  fail. Stored fields are little-endian and must fit their width.
- The location counter `.` is the virtual address at the statement.
  `ADDR(.data)` and `SIZEOF(.data)` refer to the named output block,
  excluding unselected input sections placed after it. A symbol or
  field can reference a later definition. The linker resolves these
  references after the final compact or segmented placement, before
  applying ELF relocations. Cycles and unknown symbols are errors.
- `ALIGN(256)` rounds the location counter up to a power-of-two boundary.
  `ALIGN(value, 256)` rounds the given expression. To move the counter
  use `. = ALIGN(256);` or `. = . + 4K;`. The new position must be
  computable at that point and cannot move backwards. The reserved
  bytes are zero-filled. BSS reservations consume virtual space only.
  Each selected input section retains at least 16-byte alignment.
  The linker rejects repeated `SECTIONS` blocks and more than 4096
  layout operations.

For example, a native startup can read a table of pointers defined before
the objects it describes. Use `QUAD` for addresses above 4 GiB.

```text
ENTRY(start)
SECTIONS {
    .text 0 : {
        table = .;
        QUAD(start);
        QUAD(top - ADDR(.bss));
        *(.text .text.*)
    }
    .data : { *(.data) }
    .bss : { *(.bss COMMON) . = . + 4K; top = .; }
}
```

The script tests run AMD64 clients with 13 original `kolibri.ld` files
and both MenuetLibC layouts. The DLL script tests placement in a K64
executable. The UXN probe keeps its original section selections and 4K
reservation, replacing the MENUET01 header with a 64-bit pointer table
inside the native image. Direct use of the old header fails on address
overflow. COFF DLL output and the full GNU ld expression language remain
outside this subset.

## Source breakpoints in KolDbg

Use `tcc -g -o /demo.bin /main.c`. Open `/demo.bin` in KolDbg, which
loads `/demo.dbg` automatically. Set a breakpoint by function name or
by a source location such as `main.c:9`. Use `-g` on each C compilation
and on the final link. Object files and partial links retain line labels.
The text map contains relocated addresses. Static names have a source
prefix, duplicate labels get numeric suffixes and reserved names use
the `sym.` prefix. KTCC and libtcc grow the label table as needed.
Functions take priority when the map reaches 64 MiB. The command-line
driver reports the number of omitted labels at that limit. The driver rejects `-g` with `-run`, `-E`
or `-shared`. This format supplies symbols and line addresses to KolDbg.
It does not implement DWARF type or local-variable inspection.

## Separate compilation

To build the entire C sample set, enter this command in Run on a
writable desktop disk. The script writes into `/tcc_samples`, replacing
previous outputs with matching names, and opens the directory in Eolite.
It uses the guest Shell's #SHS format.

```text
term --exec /programs/shell.bin /kolibrios/develop/tcc/samples/build_all.sh
```

Compile one or more C files with `-c`. Each source gets a fresh compiler
state and a separate `.o` beside the source. A single source also accepts
`-o` to choose the destination. A batch stops on the first error and keeps
previously completed objects. Only the final link adds the startup and C
runtime. Use `-r` to combine C files, ELF64 objects and static archives
into one relocatable ELF64 object. Remaining external references are
resolved on the next link. The default output for `-r` is `a.out`.

```text
tcc -c -MD /alpha.c /beta.c
tcc -r -o /pair.o /alpha.o /beta.o
tcc /pair.o /main.c -o /pair.bin
```

To compile and run the installed example, enter the following commands.

```text
tcc -c -DLIMIT=20 -o /hello.o /kolibrios/develop/tcc/hello.c
tcc /hello.o -o /hello.bin
term --exec /hello.bin guest
```

Use `-E` to preprocess a single file. Output goes to the terminal unless
`-o` names a file. Add `-P` to omit line markers or `-C` to keep comments.
For example, run `tcc -E -P -o /hello.i /kolibrios/develop/tcc/hello.c`
and then `tcc -c /hello.i`. Add `-MD` when compiling or linking to generate a
Make dependency rule for the sources and included headers. The default
dependency file has the target's name with extension `.d`. Override it
with `-MF path`. In a batch, `-MD` writes one rule per object in separate
`.d` files. Adding `-MF path` collects all rules in a single file and
writes it after the last successful compilation.

The KTCC driver also supports dependency scans and GNU Make options.

```text
tcc -M /src/a.c /src/b.c -MF /all.mk
tcc -MM -MP -I/project/include -isystem /vendor /src/a.c
tcc -c -MMD -MP -MF /a.d -MQ "build dir/a.o" /src/a.c -o /a.o
```

`-M` and `-MM` run only the preprocessor. They write one rule per
translation unit to standard output or to the combined file selected by
`-MF` or `-o`. The default target is the source basename with an
`.o` suffix. No objects are emitted. `-MMD` writes dependencies alongside
a normal compile or link, like `-MD`. Both `-MM` and `-MMD` omit system
headers and files included from them, even for nested quoted includes.
All inputs still participate in output collision checks.

`-MP` adds an empty rule for each included header. `-MT` sets a raw Make
target and `-MQ` quotes a literal target name. Repeated targets appear
on the same rule. The embedded libtcc API accepts these three switches
with `-MD` or `-MMD` for file outputs. The separately built original
TinyCC driver retains its own `-MD` and `-MF` switches.

Use `-P1` for standard `#line` directives. Both `-P` and `-P0` suppress
line markers. The original KTCC macro reports are available with `-E`
and with libtcc's `TCC_OUTPUT_PREPROCESS`. They list the active initial
definitions, then report each definition and removal in input order
using `// #define` and `// #undef` comments. This includes headers.

- `tcc -E -dM /main.c` prints only the report. It suppresses source
  comments even with `-C`.
- `tcc -E -dD -P1 -o /main.i /main.c` interleaves the report with the
  expanded source. The output can be compiled with `tcc -c /main.i`.

Command-line `-D` and `-U` options and libtcc's `tcc_define_symbol` and
`tcc_undefine_symbol` affect application sources, including their headers.
At executable link time KTCC restores its target macro definitions before
compiling the bundled C library and startup code. This lets an application
use names such as `SHARED` even when the library uses the same identifier.

## Argument lists and search paths

With a source or link input, `-v` prints the version and the driver's
input names. Use `-vv` to trace files as they open, including nested
headers, object files and libraries. `-vvv` also prints unsuccessful
searches with an `nf` prefix. For example, try
`tcc -vvv -I/inc -L/lib -run -lfoo /main.c`. Use `-vv` alone to list
the search directories. The levels accumulate, so `-v -vv` selects the
same diagnostics as `-vvv`. The file tracing levels are also available
through `tcc_set_options` in libtcc. With `-E -o`, diagnostics stay
on the console and the file contains only the preprocessor output.

`tcc @/build.txt` reads one argument per line, as in the original KTCC.
Use separate lines for an option and its value, or the joined form such
as `-DCOUNT=20`. Leave paths containing spaces unquoted. Leading and
trailing whitespace, empty lines and lines starting with a semicolon are
ignored. Relative paths are resolved from the working directory. Lists
can reference other lists and are included in `-MD` dependencies.

The following list builds two objects with the same macro settings.

```text
-c
-MD
-DCOUNT=20
-I
/project/include files
/project/alpha.c
/project/beta.c
```

Lists are limited to eight nested levels, 128 expansions and 256 KiB in
total. The expanded command can contain 4096 arguments. Inputs, library
requests and options share this budget. The driver allocates records for
the expanded command and checks all batch output names before writing
the first object. Each source keeps its own language selection. The
embedded compiler can queue 4096 library requests across calls to
`tcc_set_options` in one context.

Use `-I` for project headers and `-isystem` for additional system
directories, which are searched after project headers. `-nostdinc` omits
the default include directory. `-B /sdk` selects `/sdk/INCLUDE` and
`/sdk/LIB` instead of the installed SDK tree. `-print-search-dirs` shows
the active paths. `-v` reports the version and input names. `-vv` lists
opened source files and headers during compilation, or prints the search
paths when used alone.

## Large private allocations

The kernel provides an 8 GiB virtual arena per process for malloc, realloc
and free. Ordinary allocations commit physical pages immediately. Available
RAM, fragmentation and the other allocations in this process limit the
largest request. The separate 1 GiB contiguous heap uses SYSTEM_HEAP_RESIZE.

Include <kolibri.h> to use k64_block_capacity(), k64_reserve(bytes) and
k64_discard(base, offset, bytes). Reservations initially consume metadata
only. The first data access commits a zeroed page and can fault if RAM is
exhausted. Discard rounds the offset down and the length up separately to
4 KiB. Use page-aligned ranges. Both free and realloc take the original
base. Growth commits the new tail. Existing holes survive relocation.

Use `k64_reserve_aligned(alignment, bytes)` for a first-touch reservation.
The alignment must be a power of two from 1 through 8 GiB. The allocator
rounds the absolute virtual address and leaves the preceding gap available
to other requests. A suitable range still has to fit in the arena.
`k64_block_size(base)` returns the virtual span rounded to 4 KiB, including
discarded pages. Interior addresses and released bases return zero.

The optional `alloc.o` provides nine functions. Include `<malloc.h>` for
`memalign`, `valloc`, `pvalloc`, `malloc_usable_size` and `cfree`. The size
query follows the same rules as `k64_block_size`. Include `<stdlib.h>`
for `aligned_alloc`, `posix_memalign`, `reallocarray` and `reallocf`.
`aligned_alloc` requires a size divisible by the alignment.
`posix_memalign` requires at least pointer alignment and leaves the output
unchanged on error. Zero-byte aligned requests produce a null pointer
except for `pvalloc(0)`, which allocates a page. A moved allocation may
lose alignment above 4 KiB. On failure for nonzero sizes, `reallocf`
frees the old block while `realloc` and `reallocarray` leave it intact.

To compile the three unmodified newlib allocation sources on K64, run
`tcc @/kolibrios/develop/tcc/newlib/heap.rsp -o /heap.o`. The private
headers in `newlib/k64` map the reentrant calls to the K64 block ABI.
The resulting relocatable object defines `malloc`, `free`, `calloc` and
`realloc`. The default CRT already provides all four symbols.

## Export definitions

Run `term --exec /programs/impdef.bin /example.dll -o /example.def -v`
to extract named exports from PE32, PE32+ or unpacked K64LIB02/03 files.
The utility reads the export table without executing the library. KTCC
can link the resulting definitions for native libraries. Input is limited
to 16 MiB and output to 4 MiB minus 32 bytes. To rebuild the C utility use
`tcc /kolibrios/develop/tcc/tiny_impdef.c -o /impdef.bin`.

## Object format

Use x86-64 ELF relocatable objects with SysV AMD64 calling conventions.
For fasm2, select `format ELF64` and explicitly declare code sections
executable and data sections writable. Supported sections contain code,
initialized data, BSS, strings, symbols and RELA relocations. The linker
accepts 64, 32, 32S, PC32, PC64, PLT32, SIZE32, SIZE64 and GOTPCREL
relocations. A partial link retains size references. Executables and
native modules use the final symbol size plus the signed RELA addend.
SIZE32 must fit an unsigned 32-bit field. A native import definition
does not carry a size, so a size reference to it is rejected. KTCC resolves
GOTPCRELX and REX_GOTPCRELX via the GOT without instruction relaxation.
Mergeable constants are concatenated. The linker keeps .eh_frame data,
drops non-allocated .debug_* sections and ignores Clang address
significance metadata. A freestanding Clang build can use
`-target x86_64-unknown-linux-gnu -fPIC -ffreestanding -c` with the K64
ABI and headers. KTCC and libtcc accept relocatable objects up to 64 MiB,
including headers and tables. Extended ELF64 numbering uses section zero
for counts from 0xff00 and for high section-name table indices. Symbols
in high sections use SHN_XINDEX with a linked SHT_SYMTAB_SHNDX array.
Partial links rebuild the array in output symbol order. The linker keeps
32-bit section numbers in memory, so actual section numbers 0xfff1 and
0xfff2 can coexist with absolute and COMMON symbols.

At final link time KTCC defines `_etext`, `_edata` and `_end` at the ends
of .text, .data and .bss. Use `__start_hooks` and `__stop_hooks` to iterate
over a registry of equal-sized, equally aligned entries declared with
`__attribute__((section("hooks")))`. This works for allocated PROGBITS
sections named with letters, digits and underscores. Use `--whole-archive`
to include entries in otherwise unreferenced archive members. Partial links
keep boundary references unresolved. Explicit definitions take precedence.
Synthetic markers stay private in shared modules and in libtcc.

Use `int api(void) __attribute__((weak, alias("fallback")));` to publish a
replaceable name for a function. For data use an extern declaration, e.g.
`extern long public_value __attribute__((alias("value")));`. The target
must have compatible type and storage in the same C translation unit.
Forward references and chains are supported. Aliases retain the target's
section, offset and size through partial links. A strong definition in a
different input overrides a weak alias in either link order.

For .preinit_array, .init_array and .fini_array the pairs are
`__preinit_array_start` and `__preinit_array_end`, and likewise for init
and fini. An absent array has equal markers. Standard C executables,
including `-run`, initialize arguments, run preinit and init in link order,
then call `main`. Returning or calling `exit` runs user `atexit` handlers
followed by fini in reverse link order. `_Exit` and `_exit` skip cleanup.
Use `__attribute__((constructor))` and `__attribute__((destructor))` on
file-scope `void` functions without parameters. KTCC accepts the alternate
`__constructor__` and `__destructor__` spellings and optional integer
constant priorities, e.g. `__attribute__((constructor(120)))`. A prototype
can supply the attributes. Only the function definition in that translation
unit emits a pointer. Static inline callbacks are retained.

The self-built x86-64 TinyCC linker also processes these arrays for
native executables and `-run`. Its K64 frontend shares the attribute
parser in `callbacks.c` with KTCC. Both generations accept callback
attributes, explicit array sections and ELF64 inputs from other compilers.

The same arrays accept Clang ELF64 callbacks and explicitly placed function
pointers. An optional decimal suffix from 0 to 65535 sets the
priority, e.g. `.init_array.120`. Numbered entries run in ascending priority
order before unnumbered entries. Equal priorities retain link order even
with leading zeros. Fini reverses the entire sequence. Partial links keep
the input subsections and their relocations for the final link.

An explicit reference to an array's start marker leaves that array under
program control. For example, code that walks `__init_array_start` itself
still gets automatic preinit and fini. Modules, custom entries and
`-nostdlib` programs must handle typed arrays explicitly.

Small K64APP01 programs keep the compact layout (2 MiB
image and 0x1ef000 writable bytes). When either limit is exceeded, KTCC
automatically selects a 48-byte header with flag 4, except when a fixed
compact address is requested with `-Ttext`. The segmented format allows
a 64 MiB file and 256 MiB of writable globals including BSS. The RX
prefix starts at 0x400000000 and ends on a 4 KiB boundary. The kernel
resolves imports, copies the read-only NX initializer into RW/NX storage
at 0x408000000, and zero-fills the remaining globals. ELF shared objects and thread-local storage are unsupported.

The linker keeps ELF section groups in partial links. For COMDAT it keeps
the first group with each signature, including data and relocations.
Clang's ordinary x86-64 frame records for discarded functions are removed
from the combined .eh_frame. This does not add a C++ frontend or runtime.

GNU thin archives keep member paths and optionally an index. KTCC resolves
relative names from the directory of the archive. Rebuild the index after
changing exported symbols. A nested reference can also select a member
inside an ordinary archive. Keep the referenced files available.

```text
tcc -c /first.c /second.c
ar rcsT /libdemo.a /first.o /second.o
tcc /client.c /libdemo.a -o /client.bin
```

## Native shared libraries

Try the following commands in the guest terminal on a writable disk.
The first command builds a counter backed by the native Unicode library.
The second links a client against the generated definition file. The
program counts seven Unicode code points across two calls.

```text
tcc -shared -o /counter.k64 /kolibrios/develop/tcc/module/counter.c -lunicode
tcc /kolibrios/develop/tcc/module/client.c /counter.def -o /counter.bin
/counter.bin
```

To reconstruct an import file, build the ported C sample and run it
against the module. The destination must be a new file.

```text
tcc -o /gen.bin /kolibrios/develop/tcc/samples/defgen.c
/gen.bin /counter.k64 /other.def
tcc /kolibrios/develop/tcc/module/client.c /other.def -o /other.bin
```

Use `-shared` to build a freestanding K64LIB03 module from C, ELF64
objects or archive members. The linker accepts `-fPIC`. There is no
implicit C runtime or startup function. Public functions and data are
exported in lexical order. Use `static` for private symbols. The linker
writes the module and then its sibling `.def` file with the absolute
module path or the name selected by `-soname`. If you move the module,
update the definition and relink
its clients. A disk error during the second write can leave the pair
out of sync.

For `-lfoo`, KTCC looks for `libfoo.a`, `foo.def` and `libfoo.def` in
each search directory in that order. Pass the full definition file
path to select a specific module. For example, the following file
declares two ways of calling the same Unicode function.

```text
LIBRARY unicode.obj
EXPORTS
utf8.count_codepoints
length=utf8.count_codepoints
```

A bare module name with an optional .obj, .dll or .k64 extension maps
to `/LIB/name.K64`. Absolute paths are used as written. KTCC also
accepts `EXPORTS prefix` to strip the module name and underscore from
the external spelling, and `local @0 NONAME` for a zero-based ordinal.
An export such as `utf8.count_codepoints` gains a C alias named
`utf8_count_codepoints`. Use explicit aliases for ambiguous names.
Declare matching LP64 types in the client. An initialized pointer to
imported data must be eight-byte aligned and have zero offset.

A module can hold up to 8 MiB of initialized bytes, including metadata
and padding. Its full memory span including zero-filled BSS can reach
64 MiB. The kernel maps only the pages covered by the span, with a
64 MiB guard after each slot. Code is RX and data is RW/NX. Identical
RX pages within the first 64 KiB can be shared across processes.
The loader supports eight distinct modules per process including indirect
dependencies. An image can have up to 256 import patches and a module
up to 256 exports. Application import metadata must fit in the first
4096 bytes. Only referenced symbols produce imports.

### Opening a module at runtime

After building `/counter.k64` above, run the dynamic client.

```text
tcc -run /kolibrios/develop/tcc/module/dynamic.c
```

This client accesses both the function and its writable counter by name.
It opens the same module twice, checks that the two handles share data,
closes the last reference and verifies that a reload resets the counter.
For a direct call to a system module, use the Unicode export as follows.

```c
#include <tcclib.h>
int main(void) {
    void *h = dlopen("unicode.k64", RTLD_NOW);
    if (!h) { puts(dlerror()); return 1; }
    unsigned long (*count)(const char *) = dlsym(h, "utf8.count_codepoints");
    if (!count) { puts(dlerror()); dlclose(h); return 1; }
    printf("%lu\n", count("Hello"));
    return dlclose(h) != 0;
}
```

Use the exact export name, including punctuation. Bare names search
`/LIB`. Include a slash for an explicit path. The kernel binds dependencies
at open time for both RTLD_NOW and RTLD_LAZY. Reopening a normalized path
shares the module and increments a reference count. Each successful open
requires a close. Do not use a function or data pointer after the last
close. RTLD_GLOBAL makes the module visible to `dlsym(RTLD_DEFAULT, name)`
and the search handle returned by `dlopen(NULL, RTLD_NOW)`. This scope
covers modules opened with this interface in load order. It excludes the
main executable and implicit imports. `dlerror()` consumes the most recent
error for the calling thread. The kernel has eight library slots including
dependencies.

## Static libraries

The desktop includes [ar](../ar/README.md) to create and index archives
directly. Use [objcopy and strip](../objcopy/README.md) to embed resources,
extract sections and remove debug information before linking.

```text
tcc -g -c /calc.c -o /calc.o
strip -S -o /lean.o /calc.o
ar rcs /libcalc.a /lean.o
tcc /main.c -L/ -lcalc -o /app.bin
```

Use the preinstalled `/sys/develop/tiny_libmaker` or rebuild its K64
C port in the guest. The port supports long names, extended indices
and transactional writes. It checks input aliases before opening an
existing destination. The following example uses a main object that
calls a function in `util.o`.

```text
/sys/develop/tiny_libmaker rcs /libdemo.a /util.o
tcc -o /ar.bin /kolibrios/develop/tcc/tiny_libmaker.c
term --exec /ar.bin rcs /libdemo.a /util.o
tcc /main.o -L/ -ldemo -o /demo.bin
```

For a separate build of the unchanged upstream archive writer use
`tcc @/kolibrios/develop/tcc/build/libmaker.rsp -o /original.bin`.
Use fresh output names with the original tool. It opens its archive
before checking input objects and uses a sibling .tmp file.

Place the archive after its callers. Use a direct path or pass `-L dir`
and `-l name` for `dir/libname.a`. The last search directory is
`/kolibrios/develop/tcc/lib`. Each archive has the same size limit as
one object. The linker reads 32-bit and 64-bit GNU symbol directories
and both byte orders of 32-bit and 64-bit BSD and Darwin ranlib tables,
including sorted tables. KTCC checks string boundaries and member header
offsets across the entire BSD directory before choosing its byte order.
If both interpretations are valid it uses little-endian order. The
indexed object files must still target x86-64.
It accepts both GNU and BSD extended member names. It extracts ELF64
objects for unresolved references and rescans for dependencies. An
archive without an index contributes all its members. The sample
`tiny_libmaker.c` accepts ELF64 extended section numbers, indexes
absolute and COMMON symbols and streams archives up to 64 MiB from the
validated snapshots. Member basenames longer than 15 bytes use a GNU
string table. Use the installed `ar P` to retain directory paths. GNU thin archives require accessible members. Mach-O objects are unsupported.

The SDK installs native ELF64 archives in that directory. Link with
`-lgb` for the eight packed BGR drawing and blit functions in
`<clayer/gb.h>`. The bitmap contains three bytes per pixel. Coordinates
are clipped and the separate alpha plane stays unchanged. The ported
source is installed as `/kolibrios/develop/tcc/lib/gb.c`.

Use `-lnetwork` for the IPv4 resolver and socket API, `-lSDL` for video,
input and audio callbacks, `-lshell` for the foreground console, and
`-ltcc1` for six unsigned 64-bit floating-point conversions. KTCC can also
compile those four units on demand when their archives are omitted.
The resolver and Shell fallback need the installed development headers.

Use `-lconsole -lm -lc` for the console, math and core C runtime
archives. The compiler still provides its built-in runtime for ordinary
programs. Define `K64_CONSOLE_EXTERNAL` before including `<conio.h>`
to request external bindings. `con_kbhit` polls the terminal without
discarding the next byte. `con_getch2` returns the Set 1 scan code
in the high byte and the character in the low byte. `con_gets2` passes
unhandled control keys to the line editing callback.

Define `K64_HTTP_EXTERNAL` before including `<clayer/http.h>` and
link with `-lhttp` to use the C archive for HTTP requests and URI
helpers. The header also supports standalone builds.

The clayer samples use the original link flags. `-lbox_lib` and `-limg`
provide C wrappers in ELF64 archives. Define `K64_LIBIMG_EXTERNAL`
before including `<clayer/libimg.h>` to use the image archive. The
default header still supports standalone builds. `-ldialog` selects
PROC_LIB.K64. `-lmsgbox` and `-lrasterworks` select the corresponding
native modules. Use their native signatures for direct imports.

For the subset shared with XD Pascal, define `K64_LIBIMG_EXTERNAL`
and link with `-llibimg`. KTCC reads `LIBIMG.DEF` and imports functions
from `/LIB/LIBIMG.K64`. The [shared library example](../../tests/stage2-desktop/ktcc-libimg-shared.c)
uses creation, layer counting, scaling, flipping, rotation, conversion,
BGR output and destruction. The module's decode and encode options use
the [Pascal ABI](../xdpk/img/bridge.c). Use the C archive for the full
clayer API and its integer codec options.

All three C interfaces support `img_is_img(data, length)` for BMP,
GIF, JPEG, PNG and PNM signatures. It checks the signature only. The
decoder still has to validate the file. The same interfaces provide
`img_crop(image, left, top, width, height)`. It replaces the selected
layer's storage, updates its dimensions and returns the image-owned
pixel pointer. Invalid rectangles and allocation failures return NULL
and leave the image intact. Indexed 8-bit images supplied by XD Pascal
retain their 256-entry palette.

All three C interfaces and XD Pascal share the same scaling code for
8-bit grayscale, BGR and BGRA images. Convert palette images first.
`LIBIMG_SCALE_INTEGER` multiplies each crop dimension by the first
parameter. `LIBIMG_SCALE_TILE` repeats the crop up to the requested
edges. For proportional scaling, `FIT_MIN` fits inside the rectangle
and `FIT_MAX` covers it. `FIT_WIDTH` and `FIT_HEIGHT` use the selected
dimension alone. For these fits and `STRETCH`, choose nearest neighbor
or bilinear interpolation. The original LibImg scale.asm dispatches
bilinear interpolation. Bicubic and Lanczos are reserved values and
return NULL.

To size a preview before allocating pixels, use the KIV geometry query
`img_get_scaled_size(width, height, mode, p1, p2)`. The LP64 C ABI returns
a `LibImgSize` with `Width` and `Height` in one eight-byte value. Both
fields are zero for invalid geometry. Pass the crop dimensions to get
the same result as `img_scale`. The query shares all seven supported
modes with the scaler and uses 64-bit products for aspect ratios.
A caller-supplied destination chain must have a matching layer count,
dimensions and formats, with disjoint source and destination buffers.

For example, this creates a new chain of frames with a maximum size of
320 by 240 pixels. It preserves frame order and delays.

```c
Image *preview = img_scale(src, 0, 0, src->Width, src->Height, NULL,
                           LIBIMG_SCALE_FIT_MIN, LIBIMG_INTER_BILINEAR, 320, 240);
if (preview) {
    img_draw(preview, 0, 0, preview->Width, preview->Height, 0, 0);
    img_destroy(preview);
}
```

Include `<clayer/ini.h>` and link with `-lini` to read, enumerate and
edit INI sections, strings, numbers, colors and keyboard shortcuts.
The compiler accepts both `ini.def` and `libini.def`.

The C archive `-lbox_lib` also supplies these controls.

| Header | Interface |
| --- | --- |
| `<clayer/tree_list.h>` | Tree traversal, node editing, undo and redo, keyboard and mouse navigation, and the original binary tree format |
| `<clayer/menubar.h>` | Direct commands and popup menus with keyboard navigation |
| `<clayer/filebrowser.h>` | Directory records, selection, file icons, search and scrolling |
| `<clayer/tooltip.h>` | Timed tooltips, multiline text and dismissal |
| `<clayer/t_edit.h>` | BoxLib 6 text editor, multiline selection, undo and redo, clipboard, search, syntax colors and F1 descriptions |

Keep the underlying window layout stable while a popup or tooltip is
visible. These controls restore a copy of the displayed pixels. A window
partly covering the saved area can affect the result.

The archive supplies all 95 names from the original KTCC `box_lib.def`,
including version constants. Recompile C clients for the native pointer
width and calling convention. TextEditor uses a contiguous CP866 buffer
with CR between lines. Pass an initially zeroed `tedit` to `ted_init`,
which returns nonzero on success. Set the window rectangle, cell size and
panel offsets before initialization. Provide `max_chars` and a nonzero
`increase_size` to control growth. The defaults allocate 4096 cells and
grow by 4096. Call `ted_delete` to free editor storage.

`ted_open_file(t, NULL, path)` accepts plain and KPCK inputs. Both open
and save return zero on success. Save writes the current uncompressed
document with CR line endings. `ted_go_to_position` takes one-based row
and column numbers. Use `TED_CHANGE_TIME | TED_MOVE_CURSOR` to insert text
as a new undoable edit and advance the cursor. Omit `TED_CHANGE_TIME`
to join the previous operation. Pass `_ksys_get_key().val` as the fourth
argument of `ted_key` in place of the original implicit register argument.

To use a table in `/KOLIBRIOS/UTILS/TEDIT/INFO`, set `syntax_file_size`
before init to reserve enough space, read into `syntax_file`, update
`syntax_file_size` to the bytes read and call `ted_init_syntax_file`.
Set `mode_color` to display colors. The clipboard uses CP866 with CRLF
and skips history entries with other encodings. The default copy buffer
has 65536 bytes, including a 12-byte header and terminator.

Use `<inttypes.h>` for LP64 formatting and scanning, and `<float.h>`
for the binary32, binary64 and x87 extended precision limits.
`<setjmp.h>` supports non-local returns within the calling thread.
The linker pulls in the fasm2-built `lib/setjmp.o` on demand. Keep
the function that saved the context active until the last jump.
The context does not include a signal mask.

The original assembly sample ships with its fasm2-built ELF64 object.
Link it against the guest C runtime to exercise variadic calls with
a double in XMM0 and integers in general registers.

```text
tcc /kolibrios/develop/tcc/samples/fasm/sprintf_test.o -o /fmt.bin
term --exec /fmt.bin
```

## Network clients and SDL

Build the C samples in the guest with the installed headers. The
network examples use DNS and TCP, so they require a configured IPv4
interface. Substitute a reachable server and domain for the examples.

```text
tcc -o /http.bin /kolibrios/develop/tcc/samples/http_tcp_demo.c -lnetwork
term --exec /http.bin example.org 80
tcc -o /who.bin /kolibrios/develop/tcc/samples/whois.c -lnetwork
term --exec /who.bin example.org -f /report.txt
tcc -o /sdl.bin /kolibrios/develop/tcc/samples/sdltest.c -lSDL -lsound
/sdl.bin
```

The HTTP demo requests `/en/` and reads through EOF. With no arguments
it uses kolibrios.org on port 80. WHOIS follows up to two referrals
from whois.iana.org and commits the report only after success.

`<clayer/network.h>` uses the installed NETWORK.K64 resolver. Keep an
asynchronous request at a stable address until completion or abort.
Release returned lists with `freeaddrinfo`. The optional socket runtime
supports IPv4 TCP, connected UDP, local duplex pairs and nonblocking
I/O. Use `htons` for port numbers. As in KolibriOS, `MSG_PEEK` returns
the unread byte count without copying. `socketpair` returns the first
descriptor and stores both in its output arguments. There are 253
socket descriptors per program. Raw sockets, IPv6 and SO_BINDTODEVICE
are unsupported. The socket API uses the C runtime's shared errno.

`<SDL.h>` exposes the native SDL 1.2 video, surface and input subset.
The KTCC demo switches to fullscreen and exits on a key press.
`<SDL_audio.h>` provides callbacks, pause, locking, mixing and PCM WAV
loading. SDL uses a native worker thread and submits PCM directly.

For shared playback, include `<sound.h>` and link with `-lsound`.
`InitSound(&version)` loads SOUND.SYS and INFINITY.SYS. Use
`PCM_STATIC` for samples, `PCM_OUT` for a FIFO fed by `WaveOut`, or
`PCM_RING` for continuous playback. Ring signals arrive on the creating
thread via `_ksys_wait_signal` in `<sys/ksys.h>`. The signal ID is
`0xff000001`, with the handle at byte 8 and the refill offset at byte 12.
`DrainBuffer` waits for queued samples to finish. Timestamps use milliseconds.
See [the guest client](../../tests/stage2-desktop/ktcc-sound.c) for examples.

The higher-level `<clayer/http.h>` wrapper uses HTTP.K64 for GET, HEAD
and POST. Supply extra fields as CRLF-terminated lines. For POST, finish
the declared body with `http_send` before receiving. The request headers
must fit the module's initial buffer. For larger bodies, the wrapper
negotiates heap storage with HTTP.K64 and buffers the complete request.
Older modules retain the fixed limit. Both `http://host/path` and
`host[:port]/path` are accepted. Define `K64_HTTP_EXTERNAL` before the
include to use `-lhttp`. Call `http_receive` until it returns
zero and check the flags for completion or failure. In streaming mode a
full 4096-byte buffer also returns zero. Consume it before continuing.
Use `http_free` to release the message. The module supports one active
connection per process. By default it closes the connection on completion.
Set `HTTP_FLAG_KEEPALIVE` and reuse the completed message for another
direct HTTP/1.1 request to the same origin. Check `HTTP_FLAG_CONNECTED`
to see whether the connection was retained. The header includes the final
status line with its reason phrase.

## Temporary disks

Compile `/kolibrios/develop/tcc/samples/tmpdisk_work.c` and launch it
in Terminal. It loads `tmpdisk.sys` and creates `/tmp5/` on a free slot.
The sample uses 33 MiB to fit the native FAT32 minimum. Open TmpDisk
to browse or remove the volume. The functions in `<sys/tmpdisk.h>`
use 512-byte sectors for sizes. Close open files before removing a disk.

Compile the original stdio sample with
`tcc -o /io.bin /kolibrios/develop/tcc/samples/stdio_test.c`.
Run `term --exec /io.bin`. After printing its own source, it reads four
lines. Enter one letter followed by Enter at each prompt. Expect
`Tests passed: 3/3`.

The compiler runs entirely inside the guest. `platform.c` hosts the original
compiler using native file, memory and console services. `main.c` assigns
the RX and RW addresses and invokes TinyCC's ELF relocator. `ktcc.asm`
contains the console entry point and includes the shared startup.inc template.
`runtime.c` is compiled in the guest alongside the input sources.

## Building the original driver example

Run `python3 -B tools/gen-ktcc.py` from the repository root to regenerate
TinyCC and the bundled DRV_TEST, Backy and BinClock applications. The host build of TinyCC
compiles `user/drv_test/drv_test.c` from the original driver examples.
The generator keeps the relocated code and data in `user/drv_test/core.inc`.
The fasm2 wrapper supplies the 224-byte startup, with the CMDIPC64 marker
at offset 24 and a direct call to the linked entry point. Run `drv_test`
in CMD and press 1 for asm_drv or 2 for c_drv.dll.

`<sys/ksys.h>` provides native driver handles and a six-field, 48-byte
IOCTL descriptor. `<stdarg.h>` uses the x86-64 SysV calling convention.
The runtime supports one byte of pushback, fgetpos/fsetpos, variadic
printf wrappers and scanf/vscanf, fscanf/vfscanf and sscanf/vsscanf for integers, pointers, byte strings,
characters, scansets and floating-point input. The `a`, `e`, `f` and `g`
families accept decimal and hexadecimal numbers, infinity and NaN,
including uppercase variants. Use `%a` for `float *`, `%la` for `double *`
and `%La` for `long double *`. A stream leaves the delimiter pending.
An incomplete exponent fails a stream conversion, while string conversions
roll back to the exponent marker.

`strtof`, `strtod`, `strtold`, `atof` and bounded `strntold` share this
parser. Hexadecimal input rounds to nearest, ties to even, at the
destination precision. A NaN payload is consumed without preserving its
bits. Decimal conversion retains 19 significant digits. Correct rounding
and range-error reporting for every decimal input are not guaranteed.
Wide fields `%lc`, `%ls`, `%l[...]`, `%C` and `%S` decode UTF-8 into
32-bit wchar_t values. Width counts Unicode scalars and `%n` counts bytes.
Whitespace follows the C locale. A scanset can contain UTF-8 ranges. An
unmatched character remains readable in full, even on a nonseekable
stream. Invalid or truncated sequences raise EILSEQ and set the stream
error indicator for file input.

Run `tcc -o /libc.bin /kolibrios/develop/tcc/samples/libc_test.c` then
`term --exec /libc.bin`. The sample prints the local time and ends with
`End testing.` when all assertions pass.

## Graphical C programs

Compile an example in the guest terminal, then launch the resulting
program from Run.

```text
tcc -o /clock.bin /kolibrios/develop/tcc/binclock.c
tcc -o /gui.bin /kolibrios/develop/tcc/basic_gui.c
tcc -o /threads.bin /kolibrios/develop/tcc/thread_work.c
```

The first example uses the original newlib BinClock drawing code with
`_ksys_get_time()` for packed BCD. The second comes from
`programs/develop/ktcc/libc.obj/samples/basic_gui.c`. It uses the native
client width and height, bounds the line buffer and consumes queued keys.
Click either button or double-click a line to change the status text.

`<sys/ksys.h>` includes the declarations in `<sys/gui.h>`. The linker
adds the window implementation once if any input needs it. Coordinates
within a window are relative to the client. Use `_ksys_get_skin_height()`
for the native caption height (24 pixels by default). The minimum client
width is 128. The runtime handles one window per thread, up to 256 buttons
per window and a subset of the original styles and event masks. Thread
records retain 64-bit addresses and report accumulated runtime cycles
in `cpu_usage`.
`debug_printf` writes up to 1024 bytes per call to the system debug log.

Window creation and title changes accept the original CP866, UTF-16LE and
UTF-8 encoding tags. Untagged text defaults to UTF-8 and falls back to CP866
on invalid input. Use `_ksys_set_window_title_enc` to disambiguate a CP866
string that also forms valid UTF-8. Captions stop at a character boundary
within 63 UTF-8 bytes.

Function 0 sets the geometry on first creation. Use `_ksys_change_window`
to resize or reposition a window. Repainting keeps its current geometry.
Style bit 4 selects a supplied caption, type 1 or bit 6 preserves the client
pixels, and bit 7 selects the original blue gradient. The native desktop
still owns the frame and caption controls.

Buttons follow the system's flat or gradient setting. Bit 30 defines an
invisible hit target and bit 29 suppresses the press outline. Several
rectangles can share a 24-bit ID. Releasing over the pressed rectangle
delivers its ID, and `_ksys_delete_button` removes every match. Callers
requesting both button and mouse events still receive secondary clicks
as mouse input. Very small buttons (width below 3 or height below 4)
use a solid fill. Run `tests/stage2-desktop/check-ktcc-drawing.py` to
compare complete client images and exercise these events with both the
embedded runtime and `libc.a`.

## Desktop and IPC notifications

The original KTCC `libc.obj/include/sys/ksys.h` defines event 5 for
background updates and event 7 for queued IPC. Select
`KSYS_EVM_BACKGROUND` or `KSYS_EVM_IPC` with `_ksys_set_event_mask`.
The return value is the previous mask. The same masks work with
`_ksys_check_event`, `_ksys_wait_event` and `_ksys_wait_event_timeout`.
A worker waiting only for these events does not need its own window.

After `KSYS_EVENT_DESKTOP`, call `_ksys_bg_get_damage(&first, &last)`
with two `ksys_pos_t` values. This native binding for function 15.8
returns one for an inclusive rectangle, zero for no pending updates
and -1 for a null output pointer. It drains the caller's accumulated
updates. A single pixel at the origin is a valid rectangle.
Simultaneous window and desktop redraw requests generate two events.

The native bindings for function 60 use an eight-byte aligned private
queue of 25 through 65536 bytes. Allocate it in static storage or
with `_ksys_alloc`. Register it on the receiving thread with
`_ksys_ipc_register(area, bytes)`. A zero result indicates success.
Pass `NULL, 0` to unregister before freeing the queue. Failed replacement
leaves the existing queue intact. `_ksys_ipc_send(tid, data, length)`
takes the full 64-bit TID from `_ksys_get_tid` or `_ksys_create_thread`.
It returns zero on success, -3 for an unknown TID, -7 for no receive
area, -10 for overflow and -12 for a locked queue.

`KSYS_EVENT_IPC` stays ready while data remains. The queue header contains
32-bit lock and used words followed by packed records. Each record has
a 64-bit thread ID, a 64-bit length and the payload. Set
`ksys_ipc_msg.data` to a separate destination buffer and call
`_ksys_ipc_receive(area, bytes, &msg, capacity)`. The result is the
payload size, zero for an empty queue, -12 for contention or -1 for
invalid arguments or a malformed record. A short buffer returns -10
and leaves the message queued. On success or a short buffer,
`msg.pid` and `msg.datalen` report the sender TID and required length.
Network, debugger and IRQ masks still require separate native interfaces.

## C worker threads

The original thread_work example opens a new window at the click location.
Each worker can create another worker. Closing the primary window withdraws
it until the last worker exits. The native limit is 16 threads per process,
including the primary. Worker windows also use a shared system pool.

`_ksys_create_thread(entry, NULL)` selects a kernel-managed 16 KiB stack.
Alternatively, pass the 8-byte aligned top of a private malloc allocation
with at least 4096 bytes below it. The caller owns this allocation and can
release it after `_ksys_get_thread_slot(tid)` returns zero. Store the return
value in a signed 64-bit long. Failure returns -1. Use `_ksys_exit()` or
return from a worker to finish it. Returning from the primary main function
or calling standard C exit ends the process.

The other two thread examples run in a terminal.

```text
tcc -o /f.bin /kolibrios/develop/tcc/futex.c
/f.bin
tcc -o /m.bin /kolibrios/develop/tcc/multithread_io.c
/m.bin
```

The futex sample checks a mismatched word, a timed wait, refusal to destroy
a busy handle, and waking a worker. Timeouts are in 10 ms ticks and zero
waits indefinitely. The console sample uses 15 workers plus the main thread.
Each worker prints 16 times and updates a shared counter with the original
atomic increment. Output from different workers may interleave.

## Dates and backups

The guest treats the hardware clock as UTC. `<time.h>` provides a signed
64-bit `time_t`, `time`, `mktime`, `difftime`, `gmtime`, `localtime` and
their reentrant conversion variants. There are no timezone or daylight
saving adjustments. For the original packed BCD layout use
`_ksys_get_time()` and `_ksys_get_date()` from `<sys/ksys.h>`.

The linker pulls in the original libc.obj C-locale `strftime` when
the program references it, `asctime`, `ctime` or their reentrant variants.
As in the original build, `%z`, `%Z` and `%s` remain literal. For elapsed
time, `clock()` counts 100 Hz system ticks since boot. The native SDK
also provides `_ksys_get_tick_count()` (low 32 bits) and
`_ksys_get_ns_count()` (64-bit elapsed nanoseconds).

Build the C port of Backy in the guest with
`tcc -o /backup.bin /kolibrios/develop/tcc/backy.c`.
Run `/backup.bin /sample.txt -o /archive` with an existing source and
directory. The timestamped copy uses exclusive creation. A name collision
returns status 13 and preserves the existing file.

## Strings and numbers

`<string.h>` provides byte comparisons, bounded copies, substring searches
and tokenization. `<ctype.h>` classifies ASCII bytes. Use `strtol` or
`strtoul` from `<stdlib.h>` to parse 64-bit numbers. Set `errno` to zero
before parsing and check for `ERANGE` on overflow.

### Byte string extensions

The following seven units are available on demand and in `libc.a`.
Use `<string.h>` for the string and memory functions, `<strings.h>` for
the BSD functions and `<unistd.h>` for `swab`.

| Member | Functions |
| --- | --- |
| `memmem.o` | `memmem` |
| `strcasestr.o` | `strcasestr` |
| `memscan.o` | `memrchr`, `rawmemchr`, `mempcpy` |
| `bsdmem.o` | `bcmp`, `bcopy`, `bzero`, `explicit_bzero`, `index`, `rindex`, `swab` |
| `strcopy.o` | `stpcpy`, `stpncpy`, `strlcpy`, `strlcat` |
| `strcase.o` | `strchrnul`, `strlwr`, `strupr` |
| `strsplit.o` | `strndup`, `strsep` |

Run `tcc @/kolibrios/develop/tcc/newlib/bytes.rsp -o /bytes.o` to
compile all 23 original C files directly. The two substring searches
use newlib's Two-Way algorithm, with a shift table for needles of 32
bytes or more. `memmem` accepts embedded zeros. Case conversion and
`strcasestr` fold ASCII bytes only. `rawmemchr` requires a matching byte
somewhere in the readable range. As in the original newlib, `swab`
zeroes the last output byte for an odd length, and `strsep` returns
null when called on an empty remainder.

### Wide strings and UTF-8

Use UTF-8 in C source files. In wide literals, each Unicode scalar
occupies one 4-byte `wchar_t`. A universal character name uses exactly
four hex digits after `\u` or eight after `\U`. In a narrow string KTCC
encodes that scalar as UTF-8. Octal and hexadecimal byte escapes keep
their numeric values.

```c
#include <wchar.h>
#include <stdlib.h>

int main(void) {
    wchar_t text[4];
    const char *s = "中文🚀";
    if (mbstowcs(text, s, 4) != 3) return 1;
    return wcscmp(text, L"中文\U0001f680") != 0;
}
```

The SDK installs 125 original newlib C sources and nine headers under
`/kolibrios/develop/tcc/newlib`, plus the original public `include/memory.h`.
Three C files supply the core allocation wrappers for the K64 heap.
KTCC and libtcc compile the eleven wide-character and locale units below
on demand. The same units in `libc.a` export 94 functions. The separate
[`alloc.o` unit](#large-private-allocations) adds nine allocation functions.

| Member | Functions | Header and purpose |
| --- | ---: | --- |
| `widestr.o` | 25 | `<wchar.h>` string and memory operations |
| `multibyte.o` | 15 | `<wchar.h>` and `<stdlib.h>` byte and scalar conversion |
| `widectype.o` | 20 | `<wctype.h>` classification and case mapping, plus `wcscasecmp` and `wcsncasecmp` in `<wchar.h>` |
| `widewidth.o` | 2 | `<wchar.h>` terminal column counts |
| `wideint.o` | 4 | `<wchar.h>` signed and unsigned long and long long parsing |
| `widefloat.o` | 3 | `<wchar.h>` float, double and long double parsing |
| `widestdio.o` | 10 | `<wchar.h>` stream orientation, scalar and line I/O |
| `wideprint.o` | 6 | `<wchar.h>` formatted stream and string output, including `va_list` forms |
| `widescan.o` | 6 | `<wchar.h>` formatted stream and string input, including `va_list` forms |
| `locale.o` | 2 | `<locale.h>` category selection and numeric conventions |
| `widetime.o` | 1 | `<wchar.h>` calendar formatting with `wcsftime` |

Use `setlocale(LC_ALL, NULL)` to query the current categories. They start
in `C`. The empty name selects `C.UTF-8`, the fixed K64 default in the
absence of environment variables. `POSIX` maps to `C` and `C.utf8` maps
to `C.UTF-8`. Both use UTF-8 at the byte interface and C conventions for
sorting, numeric fields, monetary fields and calendar names. K64 has no
regional locale files. `localeconv()` returns a period for the decimal
point, empty grouping and currency strings, and `CHAR_MAX` for unspecified
monetary parameters.

The six categories can be changed independently. Copy the string from
`setlocale(LC_ALL, NULL)` before changing settings to restore it later
with `setlocale(LC_ALL, saved)`. When categories differ the string uses
newlib's slash-separated form. An unsupported selection returns NULL
and leaves every category unchanged. Locale state and the query buffer
are process-wide. Synchronize concurrent queries and updates.

Use `wcsftime` with a `struct tm` from `<time.h>` to combine wide text
with dates and times. The buffer capacity counts wide characters including
the terminator. The result excludes the terminator and is zero if the
result does not fit. The newlib C locale uses English day and month names.

```c
#include <time.h>
#include <wchar.h>

int main(void) {
    time_t stamp = 4107542400L;
    struct tm t;
    wchar_t buf[40];
    if (!gmtime_r(&stamp, &t)) return 1;
    if (!wcsftime(buf, 40, L"%Y年%m月%d日 %Z", &t)) return 1;
    return wprintf(L"%ls\n", buf) < 0;
}
```

The wide formatter supports ISO week dates (`%G-W%V-%u`) and signed
64-bit epoch seconds (`%s`). K64 treats the RTC as UTC. For a known
zone, `%z` and `%Z` produce `+0000` and `UTC`. A negative `tm_isdst`
leaves both fields empty. The separate libc.obj `strftime` retains
its original literal handling of these three directives.

The classification tables follow the upstream Unicode 5.2 data. Case
mapping operates on single scalars. For terminal layout, `wcwidth` and
`wcswidth` use the original newlib intervals. Ambiguous characters occupy
one column, Chinese ideographs normally occupy two, and combining accents
normally occupy zero. Terminal columns do not measure pixel widths or
joined emoji clusters.

`wcstol` and the other integer parsers handle 64-bit values, skip wide
whitespace and accept bases 2 through 36 or zero for autodetection.
`<inttypes.h>` provides `wcstoimax` and `wcstoumax` as inline LP64
wrappers. The floating conversions use a period as the radix point.
The end pointer stays at the original input when no conversion succeeds.
`wcstof` parses directly to binary32 and `wcstold` preserves x87 precision.

For streaming input, start with `mbstate_t state = {0}` per stream. Keep
the state when `mbrtowc` returns `(size_t)-2` and pass only the new bytes
on the next call. An invalid sequence returns `(size_t)-1` and sets
`errno` to `EILSEQ`. Conversion to a bounded byte buffer stops before a
character that would not fit. The default states used with a null pointer
are shared across threads. Pass independent states when converting
concurrently. Conversion uses UTF-8 with C-locale collation.

Use `fwide(fp,0)` to query stream orientation. A new stream returns zero.
The first wide operation or a positive mode selects wide I/O. Byte I/O or
a negative mode selects byte I/O. Seeking preserves the selection and
`freopen` resets it. Mixing the two APIs sets the stream error and
`errno` to `EINVAL`. Operations on a shared stream require external
synchronization.

`fgetwc`, `getwc` and `getwchar` read one UTF-8 scalar. Check `ferror`
after `WEOF` to distinguish an invalid or truncated sequence (`EILSEQ`)
from clean end of file. `ungetwc` can return one scalar to the stream
if its encoded bytes fit before the current file position. `fgetws`
reads up to the newline or the supplied capacity minus one. Use
`fputwc`, `putwc`, `putwchar` and `fputws` for output. Positions are byte
offsets.

`wprintf`, `fwprintf`, `swprintf` and their `v` forms count wide characters
for field width, string precision, `%n` and the return value. Each Unicode
scalar counts once regardless of its encoded byte count or display width.
Use `%s` for a UTF-8 string and `%ls` for a wide string. Use `%lc` for a
wide character. `swprintf` takes a capacity in `wchar_t` units including
the terminator. On insufficient space it terminates the prefix if the
capacity is positive and returns −1 with `EOVERFLOW`.

```c
#include <wchar.h>

int main(void) {
    wchar_t label[32];
    int n = swprintf(label, 32, L"%s %ld", "结果", 4294967297L);
    if (n < 0) return 1;
    return wprintf(L"%ls\n", label) < 0;
}
```

The newlib parser handles flags, width, precision and LP64 integer
arguments. Floating fields use the K64 formatter, with a maximum field
width of 4,096 and precision of 1,074. Numbered arguments and locale
grouping are unavailable.

`wscanf`, `fwscanf`, `swscanf` and their `v` forms count input scalars for
field widths and `%n`. The count includes skipped whitespace and suppressed
fields. Use `%lc`, `%ls` and `%l[` for wide destinations. For `%c`, `%s`
and `%[`, allow up to four UTF-8 bytes per scalar and space for a final
zero except with `%c`. For example, `%3s` needs up to 13 bytes.

Integer fields accumulate directly in 64 bits. Floating fields share the
decimal and hexadecimal parser with byte input. A failed conversion can
consume an incomplete prefix such as `0x` or `1e+`. The scanner returns
one lookahead scalar to the stream and reports invalid encoding through
`EILSEQ`. Numbered arguments are unavailable.

## Sorting and searching

Use `qsort` and `bsearch` from `<stdlib.h>` with a comparator taking two
`const void *` arguments. Both use 64-bit element counts and widths.
The in-place heap sort needs no allocation and is unstable. Binary search
expects the same ordering and returns a matching record or a null pointer.

## SQLite

Run `sqlite /data.db` from CMD to create or query a database. The
[SQLite guide](sqlite/README.md) covers script execution, rebuilding
the engine in the guest and the single-connection storage limitations.

## Standard I/O

The addresses of `stdin`, `stdout` and `stderr` can initialize static
objects, as in the original WHOIS program's `FILE *out = stdout;`.
The headers name the native `FILE` objects. The runtime also exports
the three pointer variables referenced by older objects. Both forms
continue to refer to the same streams after `freopen`.

Use `<stdio.h>` for console and file I/O. Streams start unbuffered. The runtime supports
read, write and append modes, update streams, byte offsets with `fseek`
and `ftell`, and integer, floating-point and string formatting. Relative paths are anchored
at open time. Each transfer uses the saved path, so an open stream cannot
follow a renamed file. Reopen streams after a volume change.

`fopen`, `fopen_r`, `fdopen` and `freopen` accept an explicit text marker
such as `rt`, `w+t` or `at`. K64 preserves every byte, including CRLF.
Use at most one of `t` and `b`. Repeated or conflicting markers fail with
`EINVAL` before a file is opened for writing.

Native filenames default to UTF-8. Files opened with `fopen`, `fopen_r`,
`freopen` and `open` can also use the original one-byte encoding marker.
Place byte 1 (CP866), 2 (UTF-16LE) or 3 (UTF-8) before the name or after
its initial slash. Supply a two-byte terminator for UTF-16LE. These
streams, `stat` and `unlink` resolve tagged paths before processing
directory separators and dot components. Invalid tagged Unicode returns
`EILSEQ`. The decoded path must fit in 4096 bytes including the terminator.
A trailing slash or `/.` requires a directory, so opening a regular file
with such a suffix fails with `ENOTDIR` before truncation.

`tests/stage2-desktop/check-ktcc-filenames.py --require-upstream` exercises
the original `libc.obj/samples/clayer/libimg.c` loader with its `logo.png`
in both link modes. Without the reference tree, omit the flag to run the
same filename checks against the installed SDK sample.

The original libc.obj helpers `fopen_r(path, mode, &stream)` and
`fclose_r(&stream)` accept caller-owned `FILE` storage. The first call
can use an uninitialized object. Keep its address stable and close an
automatic stream before leaving its scope. A second open on a live object
fails with `EBUSY`. Use `freopen` to change the file or mode. A failed
reopen closes the stream and leaves the storage available to `fopen_r`.
Opening a directory returns `NULL` with `errno` set to `EISDIR`.
`fclose_r` flushes and releases stream resources while retaining the
`FILE` object. Use `fclose` for streams allocated by `fopen` so the
library also frees the object. Both functions preserve caller storage.

The original KTCC shortcuts `getc()` and `putc(ch)` use standard input
and output. Explicit `getc(stream)` and `putc(ch, stream)` still accept
other streams. Taking the address of either function selects the
standard stream-argument form.

Use `setbuf` or `setvbuf` for full or line buffering. Use `fflush` to
check for write errors before closing. `freopen` can redirect a stream.
`tmpfile` creates a file exclusively under /tmp0/1 when available and
uses the system volume root otherwise. Closing the stream deletes it.
`tmpnam` only supplies a name. Use `fgets` for bounded input.

`asprintf` and `vasprintf` allocate a terminated string. Free it with
`free`. `dprintf` and `vdprintf` accept standard output, standard error and
writable native pipe handles. `fdopen` accepts 0, 1 and 2 for the existing
standard streams. For an endpoint from `_ksys_posix_pipe2`, it creates a
stream that owns the handle until `fclose`. A second wrapper fails with
EBUSY. Seek and tell fail with ESPIPE. Raw local socket pair handles from
SYS_PROCESS 83 accept update mode. The descriptor indices returned by
the network library belong to a separate table. Use `open` for a regular
file descriptor and `fdopen` to transfer it to a stream.

`fstat` in `<sys/stat.h>` shares the path metadata and media generation
checks used by file I/O. It leaves the file position and stdio buffers
alone. Call `fflush` first if pending stream output should count toward
the size. Use `S_ISCHR`, `S_ISFIFO` and `S_ISSOCK` to distinguish console
streams, pipes and sockets. `isatty` in `<unistd.h>` checks the actual
console attachment and follows redirection.

`access` accepts `F_OK`, `R_OK`, `W_OK` and `X_OK`. It checks the DOS
read-only attribute for file writes. As in the original newlib port,
`X_OK` tests existence because DOS has no executable permission bit.
`tests/stage2-desktop/check-ktcc-fdstat.py --require-upstream` runs the
original SQLite KolibriOS VFS journal, size and permission callbacks
against these interfaces.

All 175 distinct names from the original `libc.def` are indexed in
`libc.a`. To link without the automatic runtime, pass the installed
`CRT0.O` explicitly, e.g. `tcc -nostdlib /crt.o /client.o -lc -o /client.bin`
after copying the startup object to `/crt.o`. Socket, math, console and
context functions live in separate members. An explicit `SETJMP.O`
overrides the weak `setjmp` and `longjmp` definitions even after `-lc`.
`__errno` is a weak alias for the same storage as `errno`. String
collation uses C locale byte order. The native 64-bit calling convention
and pointer sizes apply.

For direct linkage, define the indicated macro before including the header.
The default inline adapters remain available without these definitions.

| Header | Macro | Link option |
| --- | --- | --- |
| `<clayer/boxlib.h>` | `K64_BOXLIB_DIRECT` | `-lbox_lib` |
| `<clayer/dialog.h>` | `K64_DIALOG_DIRECT` | `-ldialog` |
| `<clayer/msgbox.h>` | `K64_MSGBOX_DIRECT` | `-lmsgbox` |

The direct BoxLib entry points own their canvas and module lifetime.
Include `boxlib.h` before the tree-list header when selecting direct mode.
For a single SDK archive, run e.g. `python3 tools/gen-ktcc.py --sdk-library box_lib`
on the host, then assemble the generated `user/ktcc/lib/libbox_lib.inc`
with fasm2. The full generator check still covers all archives.

`<ctype.h>` exposes the original 257-entry `unsigned short __is` table
and the masks from `__ALNUM` through `__XDIGIT`. Index it with
`__is[c + 1]` for EOF or an unsigned byte. The first slot and all entries
above ASCII are zero. The original `__BLANK` mask corresponds to
`isspace`. Use `isblank` for only space and horizontal tab. The classifiers
are callable functions and return the same mask bits as the table.

## C-- examples

The CMM driver translates a subset of SPHINX C-- into C before invoking
the same compiler and linker. To draw a color ramp in the guest, run

```text
cmm -o /rgb.bin /kolibrios/develop/c--/examples/rgb.c
/rgb.bin
```

Use Draw 1 and Draw 2 to switch ramps. Background applies the current
ramp to the desktop. The native C header exposes `k64_call6` for services
that require R8 and R9, including packed BGR images. Existing four-argument
calls still use `k64_call`.

To compile the C-- notification example, run
`cmm -o /note.bin /kolibrios/develop/c--/misc/notify.c` followed by
`/note.bin Hello`. The example captures the screen behind the notice,
darkens it in six steps and dismisses on a click, keypress or timeout.

Build the color picker with
`cmm -o /pick.bin /kolibrios/develop/c--/misc/pipet.c` and run `/pick.bin`.
Click to freeze the sample, select a cell, then press C for hex or R for RGB.
Press P to resume sampling or Esc to exit.

The installed `experimental` directory also contains `armdemo.cmm`,
`allocdemo.cmm`, `brainfuck.cmm`, `lisp.cmm` and `kernprobe.cmm`.
For an interactive Lisp session run
`cmm -o /lisp.bin /kolibrios/develop/c--/experimental/lisp.cmm`,
then `/lisp.bin`. Enter `+ 7 5` to print 12. An empty line ends the session.
Pass a file path to run a script instead. The C-- entry point
`void main(char *args)` receives the command tail.

Simple named C-- structures now support method declarations and
`Type::method` bodies, including implicit access to fields and calls
to other methods on the same instance. The compiler accepts binary
integer suffixes, `calc`, straight-line EAX return values and DS/ES
memory operands. The `><` exchange operator is supported as a separate
statement. See the guest RGB class test in
[check-cmm-language.py](../../tests/stage2-desktop/check-cmm-language.py).

## Rebuilding the compilers inside KolibriOS64

Run the following from the desktop Run dialog, one command at a time.
Close each terminal after the command finishes. Use a writable volume
with at least 4 MiB free. Existing output files with these names can be
replaced.

```text
tcc @/kolibrios/develop/tcc/boot.txt -o /tc1.bin
term --exec /tc1.bin @/kolibrios/develop/tcc/boot.txt -o /tc2.bin
term --exec /tc2.bin -run /kolibrios/develop/tcc/hello.c guest
term --exec /tc2.bin -DXDPK_FRONTEND @/kolibrios/develop/tcc/boot.txt -o /xp.bin
term --exec /tc2.bin -DCMM_FRONTEND @/kolibrios/develop/tcc/boot.txt -o /cm.bin
```

The [response file](bootstrap.txt) loads [bootstrap.c](bootstrap.c),
the fasm2-built setjmp object and libtcc1 from the SDK. The guest
compiles the C implementation of TinyCC, the native linker and the
two language frontends. The startup code comes from the compiler
that loads the response file. Keep the default startup layout when
building the compiler. The guest sources in `/KOLIBRIOS/DEVELOP/TCC/SOURCE`
include the patched x86-64 backend, runtime strings and bindings.
Make a writable copy of this folder to edit the compiler. Update the
source path in a copy of the response file accordingly.

The two generated TCC executables should be identical. The original
installed TCC uses Clang-generated code assembled with fasm2 and can
differ in size. To run the guest regression from the checkout, use
`python3 -B tests/stage2-desktop/check-ktcc-bootstrap.py`.

## Rebuilding on the host

The normal fasm2 build uses the checked-in `core.inc`. To regenerate it,
place the original KolibriOS tree next to this repository and run the
following commands from the repository root.

```sh
python3 -B tools/gen-ktcc.py
python3 -B tools/gen-ktcc.py --check
```

The generator also updates the [guest compiler sources](source).
The check compares the Clang output with `core.inc`, checks the guest
sources and compiles all three frontend selections from the install tree.
Use the same Clang release for byte-for-byte comparison. The initial port
used Apple Clang 21.0.0 (clang-2100.1.1.101). After rebuilding the desktop
image, run `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 ktcc ktcc-streams cmm-compiler cmm-containers cmm-graphics cmm-helpers`
for the guest test.

## Sources

`core.inc` is generated from KolibriOS `programs/develop/ktcc/source`,
including TinyCC by Fabrice Bellard (copyright 2001–2004) and its x86-64
backend by Shinichiro Hamaji (copyright 2008), under the GNU Lesser General
Public License, version 2 or later. See [COPYING](COPYING).

The generator also uses the character table, case conversion, absolute
value and random number functions from `programs/develop/ktcc/libc.obj/source`.

The target varargs helpers come from the same tree's `lib/libtcc1.c`.
That file carries the following notice. See also [the GPL](../../LICENSE).

```
/* TCC runtime library.
   Parts of this code are (c) 2002 Fabrice Bellard

   Copyright (C) 1987, 1988, 1992, 1994, 1995 Free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file into combinations with other programs,
and to distribute those combinations without any restriction coming
from the use of this file.  (The General Public License restrictions
do apply in other respects; for example, they cover modification of
the file, and distribution when not linked into a combine
executable.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.
*/
```

## Console programs

With a terminal attached, `<conio.h>` supplies `con_init`,
`con_init_console_dll`, `con_printf`, `con_write_string`,
`con_write_asciiz`, `con_cls`, `con_getch`, `con_gets` and
`con_set_title`. Launch a compiled console program with
`term --exec /test.bin`. Enter returns CR for single-key input and LF for
line input. Line editing handles Backspace, Delete, Home, End and the
left and right arrows. The terminal reports cursor position, height and
colour attributes after it processes pending output. TERM still owns
window dimensions and scrollback capacity.
The terminal accepts OSC 0 and 2 captions up to 63 bytes and restores its
own title when the child exits.

## Program termination

Returning from main or calling exit runs atexit callbacks in reverse order,
then flushes and closes the streams. _Exit, _exit and abort skip both steps. The original atexit_test.c prints
three lines. The original assert_test.c deliberately fails its second
assertion and exits with status 1. Define NDEBUG to disable assertions.

## Directory and libc samples

Compile the original directory example in a writable working directory.

```text
tcc -o /dir.bin /kolibrios/develop/tcc/dir_example.c
/dir.bin
```

It creates a test folder, lists the current directory and switches to
/sys/develop. Include <sys/dir.h> for getcwd, setcwd, chdir, mkdir and
rmdir. Include `<dirent.h>` or `<sys/dirent.h>` for opendir, readdir, telldir, seekdir,
rewinddir and closedir. Each open snapshots the visible entries in memory.
Reopen to see changes. The original layout costs about 4 KiB per entry.
The error variable errno is shared across threads. The top-level header
maps DT_DIR and DT_REG to the existing KTCC IS_FOLDER and IS_FILE values.

The SDK provides `getopt`, `getopt_long`, `getopt_long_only` and
`getsubopt` in `<getopt.h>`. Short options are also declared in
`<unistd.h>`. The [Mesa parser](getopt/getopt_long.c) comes from
`contrib/sdk/sources/Mesa/mesa-10.6.0/src/getopt`. Long options can
permute the argument vector, so pass writable pointer slots. Use a
leading `+` in the short option list to stop at the first operand.
K64 has no process environment block for `POSIXLY_CORRECT`. Set
`optind=0` before parsing a new vector. The K64 suboption routine
splits a writable comma-delimited string in place.

Use `<fnmatch.h>` for MenuetLibC pattern matching and `<glob.h>`
for filename expansion. Matching operates on bytes. The K64 directory
walker keeps full UTF-8 names in their stored case, matches ASCII
case-insensitively, and supports the original recursive directory
component `...`. For example, `/src/.../*.c` matches C sources in
`/src` and its subdirectories. Use slash-separated paths. The walker
bounds each path to 4,095 bytes and descent to 256 calls. `gl_pathc`
counts matches, excluding the leading null pointers for `GLOB_DOOFFS`.
Release the result with `globfree`.

Use `<regex.h>` for the [MenuetLibC regular expression engine](menuetlibc/regex/).
Compile a basic or extended expression with `regcomp`, call `regexec` and
release the compiled expression with `regfree`. Use `regerror` for errors.
Offsets are signed 64-bit byte counts. The matcher accepts bounded patterns
with `REG_PEND` and input slices with `REG_STARTEND`. The generator expands
the two original copies of `engine.c` and uses unsigned 64-bit masks for
the small matcher. Larger expressions use the byte-array matcher. Character
classes operate on bytes and do not perform Unicode case folding.

KTCC and libtcc link these units on demand. The same code is available
in `libc.a`. [The generator](../../tools/gen-ktcc.py) checks the original
source snapshots when the reference tree is present. It adapts DOS
directory enumeration and pointer-sized result lists for K64.

Include `<ftw.h>` for the MenuetLibC directory walker. Its original
[header](include/ftw.h) and [C source](menuetlibc/ftw.c) are kept in
the tree. The generator adapts the root directory test, DOS label handling
and filename lengths for K64. KTCC adds the implementation on demand.
For an explicit runtime use CRT0.O and `-lc` after the client object.

The callback receives a path, a pointer to a native `struct stat` and the
FTW_D, FTW_F or FTW_NS flag. The root must be a directory. The callback
runs on the root before its contents. A nonzero callback result stops the
walk and propagates to the caller. Paths use up to 4095 UTF-8 bytes plus
the terminator. The original depth argument is ignored. Each active
directory has its own in-memory snapshot, so traversal of large trees
can require significant heap space.

The same folder includes strftime_test.c, string_test.c and abort_test.c.
The last example deliberately terminates with status 1.

## Math and pipes

Include <math.h> for the math library. The rint function uses the current
x87 rounding mode and preserves the sign of zero. KTCC links the
implementation on demand. Very
large trigonometric arguments can lose precision with x87. Full errno
and floating-point environment handling are still incomplete.

Include <sys/ksys.h> and call _ksys_posix_pipe2(fd, 0). Use
_ksys_posix_read on fd[0] and _ksys_posix_write on fd[1]. Check for
short transfers and close each end with _ksys_posix_close. Errors
return -1. Only zero flags are supported. See pipe.c for a threaded
example and consoleio.c for ANSI terminal colors.

## Shell and file I/O

Compile shell_test.c from /kolibrios/develop/tcc/samples and run it with
`term --exec`. Enter a line, then press a key. The public shell_api.h
calls use the native console channel. shell_get_pid returns the terminal
owner's PID, or zero when detached. shell_exit flushes output. Returning
from main releases the channel.

The file_io.c sample accepts a directory (default /). It creates
testfile.txt and large_test_file.bin exclusively and removes its own files
on normal exit. The default block test writes 131585 bytes. The optional
second argument --5g requests the upstream 5 GiB workload. FAT32 cannot
store a file that large and the test can exhaust free space.

## Native libraries

Include <sys/ksys.h> and open a native K64LIB module with _ksys_dlopen.
The returned ksys_dll_t array lists named exports in ordinal order and
ends with a null name. Cast _ksys_dlsym's result to the export's native
function signature. Call _ksys_dlclose once all threads have finished
using the addresses and names. The table belongs to the caller until then.

Compile samples/defgen.c and run it with two arguments, for example
`/lib/unicode.k64 /unicode.def`. The destination must be a new file.

## Graphics libraries

Use `<clayer/buf2d.h>` for the native BUF2D drawing and conversion calls.
Release heap descriptors from `buf2d_create` with `buf2d_destroy`.
`buf2d_delete` releases only the pixels of a caller-owned record.
`<clayer/inputbox.h>` provides the synchronous seven-argument InputBox
call. Keep its redraw callback valid until the modal dialog returns.

Compile the original clayer examples inside the guest.

```text
tcc -o /msg.bin /kolibrios/develop/tcc/samples/clayer/msgbox.c
tcc -o /font.bin /kolibrios/develop/tcc/samples/clayer/rasterworks.c
tcc -o /box.bin /kolibrios/develop/tcc/samples/clayer/boxlib.c
tcc -o /img.bin /kolibrios/develop/tcc/samples/clayer/libimg.c
tcc -o /dialog.bin /kolibrios/develop/tcc/samples/clayer/dialog.c
term --exec /dialog.bin
```

The dialog sample opens the file and color pickers and prints the
selection in Terminal. The native pickers choose their own geometry.
Launch the MsgBox and RasterWorks binaries from Run.
BoxLib uses the native controls to edit text, hide its duplicate and
move the progress bar with the scrollbar or mouse wheel. The first call
through `<clayer/boxlib.h>` loads BOXLIB.K64 automatically. You can call
`kolibri_boxlib_init()` to check availability before drawing. Controls
skip the call if loading fails and retry on the next use, including after
`kolibri_boxlib_close()`. The original packed `left_s` and `top_s`
coordinates share storage with `rect`. Allocate `max + 1` bytes for
`edit_box.text` to fit the trailing NUL, as in the installed example.

Libimg displays
the bundled logo and a bilinear preview. Its C interface covers single
layer RGB/RGBA PNG input, 24/32-bit conversion, blending and stretch
scaling. It loads `logo.png` from the current directory first.

For MsgBox, use one to eight buttons. A default of zero selects the close
action. Ordinary `kolibri_new_msgbox` calls accept the original example's
button list with or without a final NULL. Terminate callback arrays with
NULL. A fixed array can contain empty slots before later callbacks.
For a pointer with no array bound, the first NULL ends the list.
A positive return from `kolibri_start_msgbox` is a worker ID.
Keep the record alive until `kolibri_wait_msgbox` returns the selected
button or zero for cancel. A negative result indicates an error.
Callbacks run on the worker. Normal exit waits for an outstanding dialog,
so the original heap-based example can return immediately from main.

The lower-level `mb_create(box, &box->top_stack)` starts a dialog using
a kernel-managed stack. Use `mb_setfunctions` to replace its callbacks
and `mb_reinit` to replace its record. The replacement receives the
result. Keep both records alive and wait on either record before freeing
them. Drive the single active dialog from one owner thread.

RasterWorks uses a canvas with two 32-bit dimensions followed by BGR
pixels. The first call loads /LIB/RASTERWORKS.K64. The module stays
mapped for the process lifetime. Use _ksys_draw_bitmap for packed BGR
or ksys_draw_bitmap_palette for indexed images and signed row padding.

## Mbed TLS compatibility library

The original KolibriOS kos_mbedtls 2.16.6 C sources are in
`mbedtls/library/`. The matching headers are in `include/mbedtls/`.
This legacy version is provided for compatibility testing. It has
not been assessed for production network use.

```text
tcc /kolibrios/develop/tcc/mbedtls/tlsloop.c -lmbedtls -o /tls.bin
term --exec /tls.bin
term --exec /kolibrios/develop/tcc/mbedtls/gen_entropy.bin /sample.dat
term --exec /kolibrios/develop/tcc/mbedtls/gen_random_ctr_drbg.bin /random.dat
tcc /kolibrios/develop/tcc/mbedtls/ssl_client1.c -lmbedtls -lnetwork -o /s.bin
term --exec /s.bin /ca.pem
```

The first example performs a local TLS 1.2 handshake and exchanges
messages in memory. The two original generator examples write 48 KiB
and 768 KiB respectively. Choose new output names as both programs
truncate existing files. These examples require RDRAND. In QEMU use
`-cpu qemu64,+popcnt,+rdrand`.

The original `ssl_client1.c` is in [upstream](mbedtls/upstream/ssl_client1.c).
The [native C adaptation](mbedtls/ssl_client1.c) links the SDK statically
and requires peer certificate and hostname verification. Supply a CA file
(default `/ca.pem`, limit 4 MiB) or a directory of CA certificates as the
first argument. The directory reader visits regular files one level deep
using the library's own file loader. The client rejects empty trust sets
and partial parses. Enter host, request path beginning with /, and port
at the prompts. Alternatively
supply all four arguments together. There is no bundled public trust store.
The [guest check](../../tests/stage2-desktop/check-ktcc-tls-client.py)
generates a temporary local test certificate and also checks rejection of
an unrelated trust file. It uses the host's OpenSSL command and Python TLS
library, with a loopback listener.

For socket clients, link with `-lmbedtls -lnetwork` after the C inputs.
Use the installed configuration headers with this static library.
The portable build uses 32-bit MPI limbs and software AES.
`MBEDTLS_FS_IO` enables the upstream file APIs. The
[file test](../../tests/stage2-desktop/sdk-files.c) checks the digest
of a CA bundle, certificate directory traversal, and public-key round
trips through PEM and DER files. The [export map](../../docs/KTCC-MBEDTLS-EXPORTS.csv)
records the archive member and successful direct guest calls or data
reads for each upstream name. The [offline agreement test](../../tests/stage2-desktop/sdk-agreement.c)
checks the one-shot and split HKDF APIs against RFC 5869 A.1 and uses
two local SDK contexts for ECDH interoperability. The test generates `self.c` from the
original self-test entry names. Run `python3 -B tests/stage2-desktop/check-ktcc-mbedtls-exports.py --write-map`
to refresh the map after changing client coverage.
`<mbedtls/platform.h>` declares `mbedtls_init`. The legacy PadLock entry
points use portable code. The K64 ASN.1 integer writer emits the minimal
signed DER representation of a C int. The 2.16.6 integer reader accepts
only nonnegative values.

Run `python3 tools/gen-ktcc-mbedtls.py --check` to compare the adapted
sources, 79 compiled units in the archive and all four example programs
against the checked-in inputs for fasm2.

## Startup objects

Normal C programs can keep the built-in startup code. For an explicit
ELF64 entry, link /kolibrios/develop/tcc/lib/crt0.o with main and the C
runtime. It splits quoted arguments and calls exit after main returns.
Use tiny.o with a custom start or _start to obtain the raw arguments
without the main adapter. Both objects supply writable __path and
__argv buffers. With -nostdlib, add -lc if the program uses libc.

## Cryptal compatibility library

Use -lcryptal after the C inputs. The original library sources and a
self-test are installed under /kolibrios/develop/tcc/cryptal. Headers
are under include/cryptal. This port is for legacy compatibility.

```text
tcc /kolibrios/develop/tcc/cryptal/selftest.c -lcryptal -o /ctest.bin
term --exec /ctest.bin
```

## Private blocks, file loads and shared memory

Include `<sys/ksys.h>`. Both `_ksys_get_ram_size()` (free) and
`_ksys_get_full_ram()` (total) report managed memory in KiB, including
physical pages above 4 GiB. The block functions use byte counts.
`_ksys_alloc` and `_ksys_realloc` return a pointer or null. Release an
exact base with `_ksys_free` (1 on success). A successful `_ksys_unmap`
returns the base, retaining the address range. The next access to each
discarded page provides zeroed memory.

`_ksys_load_file` and `_ksys_load_file_enc` return a `ksys_ufile_t`.
Check `data` for failure, then use `size` bytes and release `data` with
`_ksys_free`. An empty file still owns a block. The explicit pathname
encoding selector takes 1 for CP866, 2 for UTF-16LE or 3 for UTF-8.

`_ksys_shm_open(name, mode, size, &area)` returns zero for creation
and the page-rounded byte count for an existing object. A null area
signals an error. Match each successful open with `_ksys_shm_close(name)`
on the same thread. Up to 1 GiB can be requested per object. Creation
commits the backing pages immediately and can fail under memory pressure.

A native publisher can call `k64_region_create(key, bytes)`, fill the
buffer, then call `k64_region_publish(key, name)` once. Use a nonzero
64-bit key and a unique name of 1 to 31 bytes. A successful publication
returns zero. Peers can open the same read-only bytes by name with
`_ksys_shm_open` or by key with `k64_region_read(key, bytes)`. A zero
size accepts any existing length. An exact length mismatch returns null.
Use `k64_region_close(base)` once for the process mapping. Each successful
thread open still needs its own close. Both identifiers disappear when
the last reference is released.

## Function 70, window controls and diagnostics

The native `<sys/ksys.h>` includes file, clipboard and window interfaces.
Use the public wrappers when porting the original C applications.

- Function 70 treats an unmarked pathname as CP866. Prefix a UTF-8 pathname
  with byte 3, for example `"\3/work/data.txt"`. For a relative rename,
  the destination is resolved from the source directory. An absolute
  destination starts at the root of the source partition. Native stdio
  continues to accept UTF-8 directly.
- `_ksys_file_read` and `_ksys_file_write` take a 64-bit offset.
  Always inspect both `status` and `rw_bytes`. EOF is 6 and may include
  a valid prefix. FAT32 retains its on-disk size limit.
- Allocate 32 bytes plus 304 bytes per CP866 entry or 560 bytes per
  UTF-8/UTF-16LE entry for `_ksys_read_dir`. Use those strides to advance
  from the first record. The 40-byte `ksys_bdfe_t` holds its fixed fields.
  The raw timestamp bytes follow the original BDFE order. A zero record
  count queries the folder header. Function 30.2 returns the byte count
  actually copied, including the terminator.
- `ksys70_t` is a native C request. For raw subfunction 7 requests,
  zero-initialize it and set `args` to the argument string. The original
  32-bit `p08dw` cannot hold a native pointer. `_ksys_exec` does this
  automatically and returns a full-width PID or a negative error.
- For `_ksys_clip_get`, check for the two sentinel pointers 1 and -1
  before accessing the private copy. Release a successful copy with
  `_ksys_free`. Native history publication leaves no application-owned
  lock to recover, so `_ksys_clip_unlock` returns -1.
  Image slots accept up to 64 MiB including the image header. Other
  payloads retain the 8 MiB limit. After a successful screen capture
  (`k64_call(13,12,0,0,0)`), `k64_clip_capture(x,y,width,height)` stores
  a rectangle as top-down BGR24 with a 28-byte header. Use four zeros
  for the entire snapshot. The call returns zero on success or a negative
  error. The owner can take more crops until it releases the snapshot
  with `k64_call(13,14,0,0,0)` or exits. Published images remain valid.
- Keep the full `long` PID or TID for remote window operations. Slot
  numbers can be reused. Restoring a window leaves focus unchanged.
- `_ksys_get_memory_info` returns the total page count or -1. Its record
  has nine 64-bit counters (72 bytes). Heap amounts use bytes and RAM
  amounts use 4 KiB pages. `_ksys_get_kernel_version` returns the native
  ABI in a 16-byte record. `_ksys_debug_putc` accepts every byte, including
  zero.
- Include `sys/ksys.h` to use the GUI runtime through normal linking or
  explicit `-nostdlib /crt.o ... -lc`. The background map is a writable,
  tightly packed BGR24 snapshot. Only its owner thread may close it. A
  resize by a different process invalidates it. Close or redraw to publish.
- To filter release events, select `KSYS_KEY_INPUT_MODE_ASCII` explicitly.
  The default preserves native key releases for existing XD Pascal clients.
  Scan mode emits the E0 prefix separately. Hotkeys belong to the process.
- Cursor handles are process-local. Use a 32x32 CUR file, a complete CUR
  buffer or 1024 indirect ARGB pixels. Memory inputs are copied on load.
  In indirect mode bits 24..31 encode hot X and bits 16..23 encode hot Y.
  The foreground caller can hold a synthetic button mask. Release it with
  `KSYS_MOUSE_SIM_STATE` and zero. Physical Escape and exit also release it.
- RTC setters accept packed BCD. The date setter retains the current
  century. K64 maps RTC I/O failure to `KSYS_SET_TIME_CMOS`.
- Pass the full native ID to `_ksys_kill_by_pid`. Process close requests
  are asynchronous. A thread slot is resolved to a lifetime ID before use.
- `_ksys_shutdown` requests poweroff or reboot through the foreground
  power service. Pending file writes can block it. The i386 RAM disk
  kernel reload request (`KSYS_SHD_RESTART_KRN`) is unsupported and ignored.
- `_ksys_allow_HD` toggles the legacy LBA status bit. Direct LBA reads
  were removed upstream. `_ksys_allow_PCI` applies to enumeration and
  configuration access. Both setters use only the low bit.
- `_ksys_set_draw_limits(w,h)` changes the foreground desktop canvas and
  visible bounds together. Each dimension must fit the physical output
  and the supported canvas range (800×480 through 4096×3072).
- The original `ksys_blitter_params_t.depth` holds a source address.
  Use `.bitmap = pixels` or assign the full `uintptr_t` value to `.depth`.
  The pixels are BGRX and pitch is a signed byte distance stored in a
  32-bit field. Bit 29 selects client-relative positioning.
- `_ksys_set_kernel_dir` accepts a single pair of NUL-terminated 64-byte
  fields. The key is UTF-8 and a path without an encoding tag uses CP866.
  The SearchAP key `kolibrios` can rebind `/kolibrios` while `/k` and
  `k:/` retain their previous target. A numeric path selects a physical
  volume directly. Success returns zero and failures return native status.
- `_ksys_save_ramdisk_hd("1:/rd.img")` exports the complete firmware RAM
  disk to a separate writable FAT32 volume. Check the destination first.
  A successful export replaces any existing file. The copy uses a 32 KiB
  buffer and checks the source write generation and destination media
  generation.
- `_ksys_save_ramdisk_fd(1)` and `_ksys_save_ramdisk_fd(2)` implement
  function 16 for a 1,440 KiB firmware image. They overwrite the entire
  selected diskette. The call returns zero after readback or one on
  failure. A failed transfer can leave a partially written disk.
  With this exact raw image size the desktop boots from a separate
  FAT32 disk. Larger system images require file export instead.

## Legacy inline drawing calls

The native x86-64 compiler accepts the literal GNU inline assembly template
`"int $0x40"` with fixed, input-only registers for functions 1, 4, 13 and
38. The service number in `"a"` must be a compile-time integer constant.
Use `"b"`, `"c"` and `"d"` for the remaining operands. Function 4 also takes
`"S"` for the count and an optional `"D"` for the background or offscreen
buffer. Pass actual pointers to KTCC, since an explicit cast to a 32-bit
integer loses part of the address. The bridge preserves the registers
around a native system call. Unsupported functions and operand layouts
for this template are compile errors. The compiler does not translate
arbitrary code sequences or provide a 32-bit binary loader.

## Standalone assembler and linker

`/SYS/DEVELOP/AS` and `/SYS/DEVELOP/LD` use KTCC's x86-64 assembler,
ELF reader and native linker. LD-NEW names the same linker. This is
a subset of the GNU command lines, implemented in the KTCC C driver.
It does not build upstream GNU binutils or target i386.

```text
as --64 /value.s -o /value.o
tcc -c /main.c -o /main.o
ld /main.o /value.o -o /app
ld -r /main.o /value.o -o /combined.o
tcc -DAS_FRONTEND @/kolibrios/develop/tcc/boot.txt -o /as
tcc -DLD_FRONTEND @/kolibrios/develop/tcc/boot.txt -o /ld
```

The MuPDF font build in the original tree uses the following LD form.

```text
ld -r -b binary -z noexecstack -o /font.o /font.dat
ld /main.o /font.o -o /viewer
ld --format=binary /font.dat -b elf64-x86-64 /main.o -o /viewer
```

LD copies the input into writable `.data` and defines the same symbols
as `objcopy -I binary`. For path `/font.dat`, the labels are
`_binary__font_dat_start`, `_binary__font_dat_end` and the absolute
`_binary__font_dat_size`. Each non-alphanumeric byte becomes an
underscore. The format applies to subsequent input paths until changed.
Use `-z noexecstack` with `-r` to emit an empty `.note.GNU-stack`.
The input size limit is 64 MiB, and generated symbol names must fit in
255 bytes.

AS and KTCC inline assembly also accept `.incbin "font.dat", 4, 16`.
Omit the count to read through EOF or both numbers to load the entire
file. The assembler checks the given path first, then `-I` directories
for relative paths. It records the resolved input in dependency files
and checks for output collisions.

Use `.include "file.inc"` to insert assembly source. The search order
matches `.incbin`. The assembler tracks nested inputs for dependency and
output checks. A raw `.s` file can include assembly without running CPP.
Nested .rept, .irp and .irpc blocks may themselves use .include.

AS and both forms of KTCC assembly support .macro/.endm with positional
and named arguments, defaults, :req, a trailing :vararg, and .purgem.
Use \@ for a unique invocation number, \+ for the invocation count of
this macro and \() between a parameter and an identifier suffix.
.exitm also leaves a nested repeat. String conditions include .ifb,
.ifnb, .ifc and .ifnc. Definitions last for the translation unit.
Expansion depth is limited to 32 and each macro has up to 64 parameters.
The GNU alternate macro syntax is still unsupported.

    .macro accumulate source:req, times=1
        .rept \times
            addl \source, %eax
        .endr
    .endm
    accumulate 8(%r12,%r13,4), times=2

Use `.pushsection` and `.popsection` for up to 64 nested sections.
Each level saves the current and previous sections. `.previous` swaps
them, including after `.text`, `.data` and `.bss`. A macro may open and
close a section in its caller. Balance all pushes in each assembly file
or C inline assembly string.

Use `.text N`, `.data N`, `.bss N` or `.subsection N` to select a
subsection from 0 to 8192. Omitting N selects zero. For example,
`.pushsection .tables,3,"aw",@progbits` saves the current position
and selects subsection 3 of `.tables`. Repeated contributions append in
source order. AS merges them by increasing number within each input
file, including across inline assembly strings in one C unit. Alignment,
symbol offsets and ELF64 relocations use the merged layout. Use `.org`
only in subsection zero. Keep both ends of a label difference in one
subsection without an intervening deferred alignment.

`.section` and `.pushsection` accept ELF flags `a`, `w`, `x`, `M`, `S`, `R`
and types `@progbits`, `@nobits`, `@preinit_array`, `@init_array` and
`@fini_array`. Use the fourth field for the entry width of a mergeable
section. LD can concatenate those entries without deduplication.
The following reserves an aligned buffer with no file payload.

```asm
.pushsection .bss.buffer,"aw",@nobits
.balign 64
buffer: .zero 1048576
.size buffer, .-buffer
.popsection
```

`.balign` and `.p2align` accept an optional fill byte and a maximum
skip count. The default fill byte is 0x90 for executable sections and
zero elsewhere. `.org` can fill forward to an absolute offset.
`.uleb128` and `.sleb128` encode lists of absolute 64-bit expressions.

Use `.type` with `@function`, `@object` or `@notype` and `.size name, .-name`
to record ELF64 symbol metadata. The size must resolve to a nonnegative
absolute value. Label differences must be known when the directive runs.
Use `.comm name, bytes, alignment` for common storage. The linker merges
assembly and C common definitions using the largest size and strictest
alignment, including across a partial link. The optional alignment is a
power of two in bytes. A preceding `.local name` or the `.lcomm` directive
reserves local zero-filled storage in `.bss`.

Assembly expressions and absolute symbol values are 64 bits. `.set`,
`.equ` and `=` assign constants or alias labels whose sections are already
known. Constants may be reassigned. `.equiv` rejects duplicate definitions.
`.quad` accepts expressions, including symbols with 64-bit addends and
the current location. These references survive an ELF64 partial link.

```asm
.text
.globl read_value
read_value:
    movq $0x10000002a, %rax
    ret
.globl get_value
.set get_value, read_value
.data
.globl table
table:
    .quad read_value, get_value, table + 8, . - table
```

The assembler supports `.if`, `.ifeq`, `.ifne`, `.iflt`, `.ifle`,
`.ifgt`, `.ifge`, `.ifdef`, `.ifndef`, `.elseif`, `.else`, `.endif`
and `.error`. Symbol tests see assembler definitions and AS `--defsym`
values. Inactive statements skip expression evaluation and file reads.
Conditions nest up to 64 levels. Comparisons use signed 64-bit operands.

AS combines AT&T sources into one ELF64 relocatable object. Use
`-I`, `-D` or `-U` for preprocessing, `--MD file` for dependencies
and `--defsym name=value` for an absolute symbol. With no source name
or a single `-`, use Ctrl+D to end input. Both commands default to
`a.out`. LD understands archive groups, INPUT/GROUP scripts and the
[native layout directives](#native-layout-scripts) with `-T file`.
Normal output uses the K64 startup and runtime. Use
`-nostdlib -e symbol` for a custom entry. `--shared` creates K64LIB03
and its export definition. Full GNU linker scripts and arbitrary
ELF executable output are outside this implementation.

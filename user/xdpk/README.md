# XD Pascal on KolibriOS64

The `xdpk` command (`/PROGRAMS/XDPK.BIN`), `/SYS/DEVELOP/XDPK` and
`/KOLIBRIOS/DEVELOP/XDPASCAL/XDPK.KEX` run the same self-hosted
[Pascal compiler](native). Each loads `NATIVE/UNITS/` so the original
i386 `UNITS/SYSTEM.PAS` stays available for cross builds. Use `xdpkc`
(`/PROGRAMS/XDPKC.BIN`) for the C bootstrap frontend.

The Pascal compiler and programs with an explicit `{$APPTYPE CONSOLE}`
open TERM automatically when started from the desktop. An attached
console keeps its existing input and output streams. Programs without
an explicit directive retain the original startup behavior.

```text
term --exec /sys/develop/xdpk /kolibrios/develop/xdpascal/projects2025/hello.pas -o /hello.kex
term --exec /hello.kex
term --exec /sys/develop/xdpk /kolibrios/develop/xdpascal/projects2025/mouse_test.pas -g -o /mouse.kex
/mouse.kex
```

With no `-o`, XDPK replaces the source suffix with `.kex`. The output is a
native x86-64 K64APP01 program. Use `-g` for a sibling `.dbg` map with
KolDbg symbols and Pascal source line labels. XDPK follows calls and routine
addresses from the main program and global initializers. Use `-nosmart` to
keep unreferenced Pascal routines. A syntax error leaves the previous program
and map in place.

## Compatibility frontend

The [examples](examples) are byte-for-byte copies of all 18 programs from
`programs/develop/XDPascal/xdpk/projects2025` in the 32-bit source tree.
The [2026 examples](projects2026) preserve all 11 additional programs from
`projects2026`. Run `xdpkc /kolibrios/develop/xdpascal/projects2026/xdrush.pas -o /rush.kex`
and then `/rush.kex`. The frontend recognizes the two specific original
i386 keyboard and speaker wrappers by their signatures and complete byte
sequences. It emits calls to [native bindings](kolibri.h).
Their [license](LICENSE.md) is installed beside the compiler.
[frontend.c](frontend.c) implements a subset of their Pascal dialect and
lowers it to C in memory. The embedded [TinyCC backend](../ktcc/README.md)
generates native code and links the runtime. Each source file can be up to
1 MiB.

* The [System routines](runtime.h) handle command line arguments, NUL-terminated
  strings, formatted output, console editing and numeric operations.
  Strings hold up to 255 bytes. [File operations](files.h) include binary I/O and
  formatted text input and output. The System calls CreateFile, ReadFile,
  WriteFile and GetFileAttributes expose the original status codes.
  KolibriOS adds directory enumeration and current directory operations.
* Fixed arrays preserve each dimension's lower bound. Open-array arguments
  start at zero and pass a separate length, including when forwarded to another
  routine. Invalid constant subscripts on fixed arrays fail at compile time.
  Out-of-range runtime subscripts terminate the program with status 201.
* The [KolibriOS bindings](kolibri.h) support the drawing, events, buttons
  and mouse operations used by Just_Window and Mouse_Test. The desktop
  supplies its own frame style and caption dragging behavior.
* For a source unit, XDPKC searches beside the importing file, then its
  `units/` directory, then `/KOLIBRIOS/DEVELOP/XDPASCAL/UNITS/`. It checks
  interface visibility and import cycles and runs unit initialization code.
  [SysUtils.pas](units/SysUtils.pas) comes from the original tree.
* Nested routines can access enclosing variables and open arrays while
  the parent is active. The compiler also handles pointers, default
  arguments, sets, packed variant records and multiple `with` targets.
* [CRT](crt.h) uses TERM for color, key input, cursor movement and line
  clearing. [LibINI](libini.h) and [Network](network.h) use the installed
  `/LIB/LIBINI.K64` and `/LIB/NETWORK.K64` modules. The resolver supports
  IPv4 and asynchronous DNS requests with cancellation.
* Record and array methods receive the original object by reference. Each
  interface stores a pointer to the object and a set of checked method
  pointers. Keep the object alive for as long as the interface is used.
* [OpenDlg and ColorDlg](dialog.h) use `/LIB/PROC_LIB.K64` for file,
  directory and RGB selection. The native pickers control their own size.
  The Pascal keyboard API filters release events so closing a picker does
  not immediately reopen it.
* [LibImg](libimg.h) uses the KTCC image routines and native converters.
  GIF87a and GIF89a use `/LIB/CNV_GIF.K64`. Frames retain delays in
  hundredths of a second. Transparent rectangles and disposal actions
  operate on the logical canvas. A frame with over 256 colors uses BGR24.
  PNM supports PBM, PGM and PPM, including ASCII and binary files.
  Samples up to 65535 are scaled to eight bits. The default encoder uses
  binary P4–P6. Pass an eight-byte Encode_PNM record with Mode 1 for ASCII.
  Run Draw_Scaled_PNG_Image with `background.png` in the working directory.
  The program opens `./Background.png` and scales the indexed PNG to 200×150.
* [TinyGL](tinygl.h) loads `/LIB/TINYGL.K64`. Pyramid_TinyGL uses a color
  buffer and a depth buffer sized to the window's client area.

## Running the ray tracer

```text
xdpkc /kolibrios/develop/xdpascal/projects2025/raytracer.pas -o /ray.kex
term --exec /ray.kex
```

Enter a positive number of rays per pixel. Start with 1 under emulation.
The example overwrites `scene.ppm` in the current directory with a 640×480
binary PPM. It prints the elapsed time and waits for Enter.

## Building the original i386 compiler in the guest

Run these commands from the desktop. Place the new compiler beside the
installed `units/` directory so it finds [System.pas](units/System.pas).

```text
xdpkc /kolibrios/develop/xdpascal/projects2025/compiler/xdpk.pas -o /kolibrios/develop/xdpascal/cross.kex
term --exec /kolibrios/develop/xdpascal/cross.kex /kolibrios/develop/xdpascal/projects2025/hello.pas
```

XDPKC builds the six [compiler sources](examples/Compiler) into a native
x86-64 `cross.kex`. Common and Parser specify i386 target widths and
Parser guards the outermost stack frame. The other four files match
upstream. The resulting compiler emits a 32-bit `MENUET01` file next to
`hello.pas`, replacing any previous `hello.kex` there. The test inspects
the output header and data. Running this file requires a 32-bit system.

Callbacks that outlive their enclosing routine, IPv6 and parts of the
system and graphics APIs remain open.
LibImg has partial format support. TinyGL supports one active context.
Quadric orientation and texture coordinates are per object.

To build the native frontend from C inside the guest, follow the
[KTCC instructions](../ktcc/README.md#rebuilding-the-compilers-inside-kolibrios64).
This produces a separate x86-64 compiler from the Pascal i386 compiler above.

## Native executable sizes

The Pascal generator grows its code, initialized data and relocation
buffers on demand. Offsets survive reallocation and smart linking.
The final file, including the startup and alignment padding, must fit
the kernel's 64 MiB image limit. The relocation table accepts up to
4,194,304 entries.

Files up to 2 MiB use the compact ABI by default. Larger files and
`-segments` builds use K64APP01 with a 48-byte header. The four Pascal
fields (main offset, initialized length, total global storage and code
length) follow at offsets 48 through 63. Code begins at 0x400000800.
The page-aligned suffix initializes writable, non-executable globals at
0x408000000. If globals plus the 4 KiB path buffer exceed the 256 MiB
writable segment, the runtime copies the initialized suffix to a larger
heap allocation. Debug addresses use the final layout in both modes.
Update `NATIVE/UNITS/STARTUP.BIN` together with the compiler for
segmented output and automatic terminal startup.

## Self-hosting XD Pascal on x86-64

The [Pascal sources](native) include the scanner, parser, x86-64 code
generator and K64APP01 linker. The installed X64.KEX compiles Pascal
directly to machine code. Use TERM to see its diagnostics. Use a second
operand or `-o` to specify the output file. Use `-h` or `--help` for usage.

```text
term --exec /kolibrios/develop/xdpascal/native/x64.kex /kolibrios/develop/xdpascal/projects2025/hello.pas /hello.kex
term --exec /hello.kex
term --exec /kolibrios/develop/xdpascal/native/x64.kex -g /kolibrios/develop/xdpascal/native/xdpk.pas -o /next.kex
```

Smart linking is now on by default in X64.KEX, as in the original XD Pascal
compiler. The native linker follows calls, forward declarations and procedure
addresses from the main block. It drops unused top-level routines together
with their local constants and keeps nested routines with the enclosing
routine. Use `-nosmart` to retain all generated code and data.

With `-g`, the linker writes a KolDbg text map next to the executable
(`/next.dbg` above). It maps `main`, live top-level routine names and
`filename.pas:line` labels to their final virtual addresses after linking.
The linker builds the image in the code buffer and uses the filesystem's
whole-file replacement operation. With debug output enabled it saves the
previous map in memory (up to 64 MiB) and publishes the new map first.
If the executable write fails it restores the previous map, or removes a
newly created map. A failed rollback is reported separately. FAT32 needs
space for the replacement while the old file is still present. The two
updates are separate operations. A crash, media removal or concurrent
writer between them can still leave the pair inconsistent.

Keep a copy of the native `UNITS` directory beside each new compiler.
It contains the [native units](native/units), SysUtils.pas and the 2 KiB
[startup template](amd64/runtime.asm). The compiler searches the input
directory first for Pascal units. The linker reads the template
from the compiler's own units directory. A new executable contains its
own startup code. Console programs can run without the compiler files.

The native backend uses 64-bit pointers and eight-byte stack slots,
32-bit Integer values and one-byte Boolean values. R14 holds the code
base and R15 addresses a private allocation for initialized and zeroed
data. `Inc` and `Dec` accept signed steps and scale pointer steps by
the referenced element size. Expressions such as
`PChar(Integer(P) + offset)^` keep the intermediate address in a native
slot and add a signed byte offset. Storing it in an Integer variable
still truncates to 32 bits. The scanner accepts `(* ... *)` comments.

This supports the original compiler's scanner without editing its Pascal
sources. To build the i386 cross-compiler with X64.KEX, keep the two sets
of units separate and place the result beside the original i386 units.

```text
term --exec /kolibrios/develop/xdpascal/native/x64.kex /kolibrios/develop/xdpascal/projects2025/compiler/xdpk.pas -o /kolibrios/develop/xdpascal/cross.kex
term --exec /kolibrios/develop/xdpascal/cross.kex /kolibrios/develop/xdpascal/projects2025/hello.pas
```

### Native units and library calls

Run these examples from the desktop, one command at a time.

```text
term --exec /kolibrios/develop/xdpascal/native/x64.kex /kolibrios/develop/xdpascal/projects2026/xdrush.pas /rush.kex
/rush.kex
term --exec /kolibrios/develop/xdpascal/native/x64.kex /kolibrios/develop/spedump/spedump.pas /dump.kex
term --exec /dump.kex /sample.spe
```

Supply a stripped PE file for the last command. SPEDump accepts files up
to 63 MiB. Both compilers can build the same [Pascal source](../spedump/SPEDump.pas).

* System provides 64-bit file offsets and byte counts per transfer. Its
  `K64Call` zero-extends 32-bit arguments. Use `K64Invoke` and `TK64Regs`
  for pointers, signed 64-bit arguments or multiple return registers.
* [CRT](native/units/CRT.pas) uses TERM's keyboard queue, cursor position
  and colors. Buffered input is shared with System.Read.
* [KolibriOS](native/units/KolibriOS.pas) manages window placement, drawing,
  timed waits, mouse presses, scan codes and native library lookup.
* [Libs](native/units/Libs.pas) supplies allocation, resizing, release and
  import callbacks. The loader resolves names such as `network.obj` to
  `/LIB/network.K64` and replaces import names with 64-bit addresses.
* [LibINI](native/units/LibINI.pas) preserves the supplied path in nested
  enumeration callbacks. Missing `/SYS/SETTINGS/` files fall back to
  `/SETTINGS/`. [Network](native/units/Network.pas) uses the IPv4 resolver.
  Keep a pending DNS request at the same address until completion or abort.
* [LibImg](native/units/LibImg.pas) calls 12 exports from `/LIB/LIBIMG.K64`.
  Its [C implementation](img/bridge.c) shares the XDPK and KTCC image
  routines. It reads GIF, PNG, BMP, PNM and JPEG and writes PNG, BMP and PNM.
* [OpenDlg](native/units/OpenDlg.pas) and [ColorDlg](native/units/ColorDlg.pas)
  share [ProcLib](native/units/ProcLib.pas) for synchronous redraw callbacks.
  The system picker controls its own placement, size and executable path.
* [TinyGL](native/units/TinyGL.pas) loads `/LIB/TINYGL.K64` at runtime.
  It uses the existing C renderer, one current context and a padded
  framebuffer. Some Double arguments are converted to Single at the
  module boundary. All 11 original 2026 examples run through this unit.
  In XDRUSH only the exact two known byte arrays and matching signatures
  select native speaker and keyboard routines.

For x86-64 modules, `cdecl` and `stdcall` select the SysV AMD64 ABI.
Scalar and pointer arguments use six general registers and eight XMM
registers, then stack slots. The caller aligns the stack to 16 bytes.
Aggregate parameters require `var` or `const`. Use a `var` output
parameter for an aggregate result. Synchronous callbacks into global
Pascal procedures save the caller's R12 through R15 and reload the
Pascal context from private process memory. The linker checks the
startup ABI tag before writing output. Nested procedures with captured
variables and arbitrary 32-bit machine code remain unsupported as native
callbacks.

### Native Pascal arrays

A fixed array retains its declared bounds. Passing it as an open array
rebases the first element to zero. Each Pascal open parameter occupies
two eight-byte slots, one for the address and one for the element count.
The count travels with the address through nested and indirect calls.
`Length` returns the count, `High` the last index and `SizeOf` the byte
size. A string still uses its NUL terminator for `Length`. An explicit
array of Char uses the declared count, even when it contains zero bytes.

A `var` argument writes through to the caller. A value argument receives a
private copy, released on return or `Exit`. A subscript outside a fixed or
open Pascal array terminates the program with status 201. Pointer indexing
has no bounds metadata. For a `cdecl` or `stdcall` module, pass an array by
reference with a separate length argument to match the native C signature.

To regenerate the seed, [the bootstrap script](../../tools/xdpk_native.py)
uses the XDPKC bootstrap frontend and Clang to run the Pascal compiler on
the build host. That compiler generates the native image. The script
writes [x64.asm](amd64/x64.asm) and checks that fasm2 reconstructs the
image exactly. Edit the Pascal sources and runtime, then regenerate with
`tools/gen-ktcc.py`. The guest test rebuilds the compiler twice from
Pascal alone and compares both executables with the installed seed.

## Build and test

The regular fasm2 build uses the checked-in generated code shared by TCC,
C-- and XDPKC. After changes to the compiler or its embedded headers,
regenerate the code from the repository root with the 32-bit checkout
available at `../kolibrios`. The LibImg generator uses Clang 18 for
reproducible fasm2 input. It looks for `clang-18` on PATH and in Homebrew's
`llvm@18` directory before falling back to `clang`. Use `--clang` to
select an explicit executable.

```sh
python3 -B tools/gen-ktcc.py
python3 -B tools/gen-ktcc.py --check
python3 -B user/xdpk/img/build.py
python3 -B user/xdpk/img/build.py --check
./build_fasm2.sh
python3 -B tests/stage2-desktop/check-xdpk.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-arrays.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-files.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-gui.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-pascal.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-cross.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native-link.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native-abi.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native-crt.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-files.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-gui.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-arrays.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-methods.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-units.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-libimg.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-dialogs.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-tinygl.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-2026.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-2026.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-crt.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-units.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-methods.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-dialogs.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-libimg.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-tinygl.py --bin-dir build/fasm2
```

For a standalone host build, run
`python3 -B tools/gen-ktcc.py --host-only /tmp/k64cc`, then
`/tmp/k64cc --xdpk user/xdpk/examples/hello.pas -o /tmp/hello.kex`.
The resulting executable runs in KolibriOS64.

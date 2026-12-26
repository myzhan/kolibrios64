# TinyCC 0.9.26 for KolibriOS64

Build and run the supplied example in the guest terminal.

```text
tcc -DLIMIT=20 -o /test.bin /kolibrios/develop/tcc/hello.c
/test.bin guest
```

The compiler accepts C source files, include paths (`-I`), macro definitions
(`-D` and `-U`) and an output name (`-o`). It statically links the sources
into a native x86-64 K64APP01 executable. The target uses 64-bit pointers
and longs. Its header set and C runtime cover a subset of the C library.
See `include/` for the available calls. The runtime formats integers,
characters, pointers, strings and binary64 values (`%f`, `%e`, `%g` and
their uppercase variants). Field widths above 4096 and precisions above
1074 return an error. External libraries and the original 32-bit KX format
are unsupported.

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
printf wrappers and sscanf/vsscanf for integers, pointers, byte strings,
characters, scansets and decimal floating-point input. Use `%f` for
`float *`, `%lf` for `double *` and `%Lf` for `long double *`. The
`e` and `g` families and uppercase variants accept the same input.
`strtof`, `strtod`, `strtold`, `atof` and bounded `strntold` share the
decimal parser. It keeps 19 significant digits. Hexadecimal floats,
NaN and infinity strings, guaranteed correct rounding, full range-error
reporting and wide-character scans are unsupported.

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
within a window are relative to the client. The frame adds a 24-pixel
title bar and the minimum client width is 128. The runtime handles up to
256 buttons per window. It supports one window per thread and a subset
of the original styles and event masks. Thread records retain 64-bit
addresses and report accumulated runtime cycles in `cpu_usage`.
`debug_printf` writes up to 1024 bytes per call to the system debug log.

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
before parsing and check for `ERANGE` on overflow. Only integer conversions
currently set `errno`.

## Sorting and searching

Use `qsort` and `bsearch` from `<stdlib.h>` with a comparator taking two
`const void *` arguments. Both use 64-bit element counts and widths.
The in-place heap sort needs no allocation and is unstable. Binary search
expects the same ordering and returns a matching record or a null pointer.

## Standard I/O

Use `<stdio.h>` for console I/O and unbuffered files. The runtime supports
read, write and append modes, update streams, byte offsets with `fseek`
and `ftell`, and integer, floating-point and string formatting. Relative paths are anchored
at open time. Each transfer uses the saved path, so an open stream cannot
follow a renamed file. Reopen streams after a volume change.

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

## Rebuilding

The normal fasm2 build uses the checked-in `core.inc`. To regenerate it,
place the original KolibriOS tree next to this repository and run the
following commands from the repository root.

```sh
python3 -B tools/gen-ktcc.py
python3 -B tools/gen-ktcc.py --check
```

The check compares the Clang output with `core.inc` and runs host probes.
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
line input. Line editing handles Backspace on individual bytes. Extended
BIOS scan codes and console.obj cursor positioning are still unsupported.
The terminal accepts OSC 0 and 2 captions up to 63 bytes and restores its
own title when the child exits.

## Program termination

Returning from main or calling exit runs atexit callbacks in reverse order.
_Exit, _exit and abort skip callbacks. The original atexit_test.c prints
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
rmdir. Include <sys/dirent.h> for opendir, readdir, telldir, seekdir,
rewinddir and closedir. Each open snapshots the visible entries in memory.
Reopen to see changes. The original layout costs about 4 KiB per entry.
The error variable errno is shared across threads.

The same folder includes strftime_test.c, string_test.c and abort_test.c.
The last example deliberately terminates with status 1.

## Math and pipes

Include <math.h> for the 31 math functions used by math_test.c and the
math regression suite. KTCC links the implementation on demand. Very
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

Compile the original clayer examples inside the guest.

```text
tcc -o /msg.bin /kolibrios/develop/tcc/samples/clayer/msgbox.c
tcc -o /font.bin /kolibrios/develop/tcc/samples/clayer/rasterworks.c
```

Launch the resulting binaries from Run. Both need desktop windows.
For MsgBox, end the button list and callback array with NULL. Use one
to eight buttons. A default of zero selects the close action. A positive
return from kolibri_start_msgbox is a worker ID. Keep the record alive
until kolibri_wait_msgbox returns the selected button or zero for cancel.
A negative result indicates an error. Callbacks run on the worker.

RasterWorks uses a canvas with two 32-bit dimensions followed by BGR
pixels. The first call loads /LIB/RASTERWORKS.K64. The module stays
mapped for the process lifetime. Use _ksys_draw_bitmap for packed BGR
or ksys_draw_bitmap_palette for indexed images and signed row padding.

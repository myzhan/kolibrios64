# FASM on KolibriOS64

The original development form uses the fork's x86-64 fasmg engine with
the fasm2 macro headers in `/FASM`. Desktop launches keep the three edit
fields, Compile, Run, Debug and the KolDbg label checkbox. The classic
`-d input,output,directory,run` and `,dbg` forms are supported.

In a console session the same application assembles a single file,
writes diagnostics and exits. From Run, use `/SYS/DEVELOP/FASM --cli`
followed by the command arguments to launch a terminal. The terminal
runs the same executable, including when started as `/PROGRAMS/FASM.BIN`.

```text
fasm /src/example.asm
fasm -dlang=ru_RU /src/strings.asm /ru.bin
fasm -d -dUEFI=1 -dextended_primary_loader=1 /src/loader.asm /boot.bin
fasm -n -p 100 -e 5 -s /trace.dbg /src/example.asm /trace.bin
fasm -i "BASE = 11" -i "delta = BASE + 4" --include "/my dir" "/src/guest code.asm"
tcc /main.c "/src/guest code.o" -o /proof.bin
```

- The assembler infers the extension from the source format when the
  output path is omitted. For example, `format ELF64` produces `.o`.
- `-i` and `-I` insert initial assembly commands in order after the
  standard fasm2 header. Use repeated `--include directory` options for
  additional search directories. They precede `/FASM` in the INCLUDE list.
- `-p` controls passes (default 100, maximum 65536), `-e` the error count
  (default 100), `-r` the engine stack depth (default and maximum 10000),
  and `-m` the heap budget in KiB (up to 1048576, subject to available
  memory). The engine stack occupies the first 1024 KiB of the budget.
- `-v 0` reports normal diagnostics, `-v 1` adds the error stack, and
  `-v 2` also traces display directives. `-n` suppresses the banner and
  summary. `--` ends option parsing.
- `-dNAME=VALUE` and `-d NAME=VALUE` define text symbols. Names are
  case-sensitive ASCII identifiers of up to 255 bytes starting with
  a letter or underscore. Definitions and `-i` commands are applied in
  order. Quote an entire definition containing spaces, for example
  `"-dTITLE='Build log'"`. Use `-dEMPTY=` for an empty value.
- Identifier-valued definitions and FIX aliases support the FASM 1 idioms
  `if lang eq ru_RU` and `else if lang eq es_ES`, including in nested
  includes. Symbol comparisons support `eq`, identifier lists with `in`
  and negation. Numeric expressions retain fasm2 semantics.
- Standalone `-d` writes a sibling `.dbg` map. `-s path` chooses its filename. The
  format is KolDbg text, with absolute label addresses.
  Use `-d -- name=value.asm` if a source filename resembles a definition.
  A separate private block grows on demand up to 64 MiB.
  It is reused across assembly passes and
  released when the build finishes.
  It differs from the binary FASM 1 symbol dump.
- Double quotes group arguments containing spaces. Inside quotes, use
  two double quotes for a literal quote. Use `--cli` to bypass legacy
  comma parsing when a filename contains commas.

Exit status is 0 for success, 1 for invalid command lines, 2 for assembly
errors and 3 for memory or output failures. Outputs are staged individually.
A failed label write can leave a successfully assembled binary in place.
Source and output comparisons cover slash direction, ASCII case and dot
components. Avoid filesystem aliases such as a short FAT alias for a long
filename.

## Source and binary paths

For a relative `include`, FASM first searches the directory of the file
containing the directive. It then searches the `--include` directories in
command-line order, followed by `/FASM` and finally the current working
directory. This follows the original KolibriOS FASM 1.73 search order.
Nested includes start in the selected header's directory. A relative
`file` directive searches the containing directory and then the working
directory, including when reading just a range of the binary.

Both directives accept forward slashes and backslashes. Absolute paths
such as `/data/blocks.bin` and `0:/src/lang.inc` select only that location.
A missing absolute path fails even when a source directory has a file
with the same name. Search directories retain the complete relative path,
including any `../` components.

## Original KolibriOS application macros

Use the headers installed under `/PROGRAMS` when preserving the original
directory layout. Programs with bare include names can also use the
same headers from `/FASM`. For example, put the original Mousepos source
in `/PROGRAMS/other/mousepos/` and run

```text
fasm -dlang=ru_RU /PROGRAMS/other/mousepos/mousepos.asm /mousepos
```

The fasm2 port of `macros.inc` implements the flat `MENUET01` header,
`KOS_APP_START` and `KOS_APP_END` and their MEOS aliases, `CODE`, `DATA`,
`UDATA`, optional `__params`, `mcall` with the default interrupt 40h,
`mpack`, event constants, `RECT`, `BOX`, `system_colors` and
`process_information`. The syscall constants in `KOSfuncs.inc` come
from the original `programs/KOSfuncs.inc`. Alternate syscall paths
remain outside this subset.

These commands cross-assemble for 32-bit KolibriOS. A `MENUET01` file
requires a compatible 32-bit runtime. The native K64 application format
is `K64APP01`.

### Global data blocks

`macros.inc` includes `kglobals.inc`. You can also include the latter
directly for 32-bit or 64-bit sources. Surround declarations with
`iglobal` and `endg` for initialized data, or `uglobal` and `endg` for
reserved space. Within a macro definition, the corresponding spellings
are `iglobal_nested`, `uglobal_nested` and `endg_nested`.

`DATA` collects the initialized blocks and `UDATA` reserves space for
uninitialized ones. For manual placement use `IncludeIGlobals` and
`IncludeUGlobals` or combine them with `IncludeAllGlobals`. Each call
consumes the pending blocks in reverse declaration order. Within each
block the declarations retain their source order. The assembler lays
out uninitialized blocks at the actual destination address, including
alignment, then reserves only their size. Initializer values inside
these blocks do not become file contents.

The headers also handle symbolic `equ` aliases for unbound names in
conditional fields and global blocks. For example, GIF Lite uses
`COLOR_ORDER equ PALETTE` and tests the mode with
`if ~ (COLOR_ORDER in <PALETTE,MENUETOS,OTHER>)`.

### Libraries and procedure calls

The same SDK includes KolibriOS `library`, `import`, `export` and
`m2m` macros. In a flat application, `library` emits pairs of import
table and filename addresses. Each `import` emits only the slots and
names used by the application. In an i386 MS COFF library, `export`
emits name and entry point pairs with relocations. All three tables
end in a zero DWORD.

Include `proc32.inc` for `proc`, `stdcall`, `invoke`, `ccall` and
`cinvoke`. Each call argument occupies one DWORD, including a short
quoted immediate. Split larger arguments explicitly. For manual
loading, include `dll.inc` after `macros.inc` and `proc32.inc`, then
use `stdcall dll.Load, import_table`. A KX application can point its
header directly at that table. These helpers target the 32-bit loader.

The assembler also accepts `//` at the beginning of a logical line
after optional whitespace, as in the original KTCC `sprintf_test.asm`.
Use a semicolon for comments after an instruction.

## KolibriOS text encoding

The fasm2 port of `programs/encoding.inc` and `kernel/trunk/encoding.inc`
is installed at `/FASM/encoding.inc`. Add it before UTF-8 data declarations.
The regular include search path also finds it by its short filename.

```asm
include 'encoding.inc'
title cp866 "Привет", 0
help: cp850 "Configuración", 13, 10, 0
latin1 "Mälu", 0
```

For `/PROGRAMS/other/mousepos/mousepos.asm`, the original
`include "../../encoding.inc"` resolves to `/PROGRAMS/encoding.inc`.

Both labelled and unlabelled directives accept a `db` argument list,
including numeric expressions and embedded zeroes. The assembler decodes
the whole list as UTF-8 and emits the requested single-byte code page.
CP866 and CP850 support every byte in their repertoires. Latin-1 also
accepts the original boot messages' nine DOS box-drawing characters.
Malformed UTF-8 and unrepresentable characters produce assembly errors.
Conversion tables live in virtual areas and take no space in the program.

## Build and verify

```sh
mkdir -p build/user-fasm
python3 -B tools/gen-fasm.py ../fasm2 build/user-fasm/engine.inc --refresh-ui
INCLUDE=../fasm2/include ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64 "-iInclude 'fasm2.inc'" user/fasm/fasm.asm build/user-fasm/fasm.bin
python3 -B tests/stage2-desktop/check-fasm-cli.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-fasm-predefines.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-fasm-encoding.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-fasm-paths.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-fasm-kos.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-fasm-imports.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-fasm-globals.py --bin-dir build/fasm2 --require-upstream
```

The predefinition check assembles the original FASM 1.73 dialog text
and the original mousepos language selection block. The encoding check
assembles the kernel language switch and its Spanish and Estonian includes,
plus the Charsets and Piano strings. Both checks pass the UTF-8 strings
directly to the guest assembler. The KOS check assembles the complete
Mousepos, Plasma and template sources. It uses the template's Tup-style
generated `lang.inc` files with `lang fix ru_RU`, `fr_FR` and `en_US`.
It checks layouts, code, text and labels without running the 32-bit
programs. The imports check assembles the original libunicode library,
its console client, testcon, eskin and the KTCC sprintf example. It
checks COFF relocations, import slots, names, call instructions and
stack cleanup. The globals check assembles the complete original GIF
Viewer and three standalone configurations of its decoder. It also
uses the global blocks from Unz's file tree and SysXTree, and checks
64-bit pointers in nested declarations. Omit `--require-upstream` to
allow short fixtures without a KolibriOS checkout.

After updating the desktop image, run the graphical regression with
`python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 fasm`.

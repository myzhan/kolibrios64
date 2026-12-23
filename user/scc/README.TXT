Small C for KolibriOS64

Start SCC to edit the source directory and filename. F5 compiles the
selected program. F6 runs the last successful build. The initial selection
is the original EXAMPLE/EXAMPLE.C. Its two checkboxes toggle independently.

From the terminal:
  scc [-m] [-dNAME[=value]] [-I dir] [-o output.bin] source[.c]
  scc -o /demo.bin /kolibrios/develop/scc/example/example.c

The output defaults to the source path with a .BIN extension. A source
file may be up to 256 KiB. Keep writable space on the root volume for a
temporary source file, removed when the native TinyCC backend exits.
-m reports the source being compiled. -D is also accepted in place of -d.

This port preserves Small C's pointer-sized int in the input unit.
Use long for equivalent words in included headers. K&R declarations,
old-style function definitions, arrays and the original example controls
are supported. The original MENUET01 startup and I_END markers are replaced
by native K64APP01 startup. Other #asm blocks are rejected. The compiler
produces a native executable directly, without a separate assembly listing.

Based on programs/develop/scc:
Small C 386/NT 3.1, Revision Level 1
Copyright 1982, 1983, 1985, 1988 J. E. Hendrix
Copyright 1998 H T Walheim. All rights reserved.
2008 KolibriOS port by jacekm.pl@gmail.com. See NOTICE.H.
The unmodified example is paired with a native version of klib.h.
TinyCC is installed separately, see /KOLIBRIOS/DEVELOP/TCC/COPYING.

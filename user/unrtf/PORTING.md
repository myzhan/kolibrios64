# GNU UnRTF 0.18.1 for KolibriOS64

The sources in `src/` come from `kolibrios/programs/media/unrtf` by Zachary Thayer Smith. They retain the original GPL version 2 or later notices. See [COPYING](COPYING). The original Makefile excludes `bcount.c`.

Run `python3 tools/gen-unrtf.py` from the project root after editing the C sources. The generator combines the modules, scopes private tables, and substitutes the freestanding runtime for newlib. Clang emits x86-64 assembly and the regular fasm2 build assembles the checked-in `core.inc` into a native console executable.

## Changes on 2026-12-15

- Replaced 32-bit runtime services with the native console, heap and filesystem interfaces. Direct launches start Terminal. The extra `-o` option directs document output to a file.
- Separated the word and command hash tables and made the output flags unsigned. The build uses unsigned input bytes for the original character tables.
- Bounded nested groups, font names, attribute stacks, color and font tables. Corrected the Mac character table offsets, control word lookup and PostScript percent escapes.
- Implemented the existing `--nopict` switch, rejected incomplete picture byte pairs, and placed extracted images next to the output document with unused names.

## Changes on 2026-12-16

- Added RTF Unicode body text to the original word-tree renderer. Text and VT encode \uN as UTF-8 and HTML uses numeric character references. The converter joins UTF-16 surrogate pairs, replaces unmatched units with U+FFFD, and restores the inherited \ucN fallback width after each group.
- WPML also uses numeric character references. PostScript reuses the original ISO Latin-1 font encoding and string escapes. LaTeX uses its original character tables plus commands for common accents and punctuation. Both formats keep the document's fallback text for unsupported characters, or use a question mark when the fallback width is zero. The existing parser still handles legacy character tables and metadata separately.

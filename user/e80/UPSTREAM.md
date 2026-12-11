# e80 ZX Spectrum emulator

The Z80 interpreter comes from `programs/emulator/e80/z80` in the original KolibriOS tree. Its copyright is held by Santiago Romero Iglesias and its source is licensed under GPL-2.0-or-later. See the repository's GPL text and the notices in the imported sources.

The included 16 KiB ROM is the unmodified `BIOS48` byte array from the original e80 `48.h`. Amstrad permitted redistribution of its copyrighted ROM material for emulation and retained the copyright. [ROM permission statement](https://github.com/z00m128/zxs-rom/blob/master/LICENSE.md)

Regenerate `core.inc` after changing the C sources with `python3 tools/gen-e80.py`.

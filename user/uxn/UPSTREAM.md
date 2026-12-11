# Uxn / Varvara

The native frontend follows the original KolibriOS Uxn port by iyzsong, in `programs/emulator/uxn`. The original port uses zuxn. The x86-64 version implements the same device interface with the native KolibriOS64 ABI and is distributed under MPL-2.0. [Pinned zuxn reference](https://github.com/chmod222/zuxn/tree/fc3a76724fa87dd08039438b56fc326ac3d51e4d) · [Varvara specification](https://wiki.xxiivv.com/site/varvara.html)

Run `uxn /path/example.rom` or open the ROM in Files. Enter opens the file picker when no ROM is active. F1 cycles through the available scales and F2 opens another ROM.

Regenerate `core.inc` with `python3 tools/gen-uxn.py`.

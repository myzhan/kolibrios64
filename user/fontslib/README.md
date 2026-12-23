# FontsLib

Run `font_ex` to edit the original CP866 sample and preview it in blue.
F2 switches between the preview and all 256 glyphs. Esc closes the window.

The example loads `/LIB/FONTS_LIB.K64` and `/LIB/BOXLIB.K64` via native
static imports. The original data file is assembled from `font_.asm` and
`font_8x16.fon`. See LICENSE.txt for Alexey Teplov's license.

## Native exports

Use the SysV AMD64 calling convention. Functions return zero on success
and -1 on failure. Each loaded module holds one font selection and bitmap.
Serialize calls when sharing a module between threads.

| Ordinal | Symbol | Arguments and behavior |
| --- | --- | --- |
| 0 | initialization_font | Select the first valid 8×16 `kf01` file under `/SYS/FONTS` with a case-insensitive .ksf suffix |
| 1 | get_font | Pass `(8u << 16) + 16` to load 4096 glyph bytes from the file offset at byte 8 |
| 2 | free_fulder_info | Clear the selected path while keeping the loaded bitmap |
| 3 | free_font | Release the current bitmap for reuse |
| 4 | font_draw_on_string | Pass a NUL-terminated byte string, palette, packed XY and target surface |
| 5 | show_all_glif | Pass palette and surface to draw a 16×16 atlas at (10, 20) |
| 6 | version_fn | Data export containing the 32-bit value 1 |

XY has X in the upper 16 bits. The palette holds two 32-bit RGB colors
indexed by the bitmap bit, most significant bit first. A surface contains
32-bit width and height followed by width × height 32-bit RGB pixels.
The caller supplies enough storage. Drawing clips at the right and bottom
edges. The demo splits the atlas into two halves to fit its original height.

Use `python3 -B user/fontslib/generate.py` to regenerate the assembly
includes. The normal build uses the checked-in includes directly.

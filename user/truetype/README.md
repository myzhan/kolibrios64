# TrueType for KolibriOS64

Run `/PROGRAMS/TTFVIEW.BIN` with an optional font path. F1 selects Istok Web, F2 selects Droid Sans Mono and F3 opens a font file. Type a sample, change its size with Up and Down, or press Enter to reset it. Esc closes the viewer.

`/LIB/TRUETYPE.K64` implements all nine named exports from KolibriOS `programs/develop/libraries/truetype/truetype.c` using its original public-domain stb_truetype 1.02 header. The viewer is a new K64 client. See `truetype.h` for the SysV AMD64 declarations.

- `init_font` requires the file length as its third argument. Keep the font bytes immutable until the last operation finishes.
- Text is UTF-8. The API preserves the original 3/4 line scale. `get_length` counts complete UTF-8 bytes fitting in the requested width.
- `truetype` writes one coverage byte per pixel. `text_out_mem` returns two 32-bit dimensions followed by packed BGR rows. Release the result with `free_picture`. `text_out` targets client coordinates.
- Use trusted TrueType outlines or the first face of a TTC. The port checks table bounds, glyph records and compound recursion. The old rasterizer has no shaping, hinting or CFF support. Per-glyph temporary storage is limited to 512 KiB.

The fonts and their respective license texts come from KolibriOS `data/common/fonts`. Run `python3 -B user/truetype/generate.py --import-assets` to refresh them and the stb header from the adjacent source tree, or omit that flag to rebuild only the assembly includes. Test with `python3 -B tests/stage2-desktop/check-truetype.py --bin-dir build/fasm2`.

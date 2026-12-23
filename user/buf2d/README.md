# Native BUF2D

Run `buf2d` or `buf2d 7` to open a specific example. Use **0–8** to switch scenes, **Space** or **Left / Right** to cycle, and **Esc** to quit.

| Key | Original example | Operation |
| --- | --- | --- |
| 0 | e0_dr_lines | Lines, circles and a quadratic Bézier |
| 1 | e1_scaling | Half-size copies, clipped at the buffer edges |
| 2 | e2_images | BGR, transparency and tinted mask compositing |
| 3 | e3_text | CP866 font atlas, vertical matrix and multiline text |
| 4 | e4_graf_ed | Paint with a 10 × 10 red brush using the left button |
| 5 | e5_lines_sm | Move the shared endpoint of two lines with the left button |
| 6 | e6_vox_1g | Four views of the VAZ-2106 |
| 7 | e7_vox_3g | Isometric brushes, scaled views and shadows |
| 8 | e8_filters | Compare Burkes and Heavyiron_mod dithering |

The examples share a native client which imports `/LIB/BUF2D.K64`, `/LIB/CNV_PNG.K64` and `/LIB/CNV_JPEG.K64`. The source layouts, image inputs and CP866 sample text come from KolibriOS `programs/develop/libraries/buf2d/examples`. The missing font file comes from `programs/develop/koldbg/font8x9.bmp`. Both voxel scenes reuse `../voxel/models/vaz2106.vox`.

## ABI

The 41 exports follow the order in the original `export.inc`. See `buf2d.h` and `voxel.h` for the SysV AMD64 signatures. The native module uses process-private allocations. `lib_init()` returns 1. Operations returning a success flag return 1 on success and 0 on failure.

- Initialize a zeroed `Buf` with width, height, background color, bits per pixel and optional signed client offsets. Call `buf2d_create` or `buf2d_create_f_img` to allocate storage. Call `buf2d_delete` to release it. Reallocation may change the pixel address.
- Rows are packed 8-bit samples, 24-bit BGR or 32-bit BGRA. BUF2D uses transparency, with 0 selecting the source and 255 retaining the destination. Plane indices 0, 1 and 2 select blue, green and red. Coordinates for the Bézier primitive pack X in the high word and Y in the low word.
- The original half-size operations pack the reduced image into the start of the same allocation without changing the descriptor dimensions. Resize flags select the canvas (1), image (2), or both (3). A zero dimension preserves its old value. Scaling uses nearest-neighbor sampling. Crop flags select the top (1), left (2), bottom (4) and right (8).
- A voxel model supplies an explicit byte count. The caller owns its source bytes and base depth table. Delete the brush before releasing the depth table.

## Development

Regenerate the checked-in assembly includes with `python3 -B user/buf2d/generate.py`. Assemble `library.asm` and `buf2d.asm` with the project toolchain. Run `python3 -B tests/stage2-desktop/check-buf2d.py --bin-dir build/fasm2` for two host probes and a QEMU session covering all nine examples. The voxel checks compare the complete rendered regions with host reference hashes.

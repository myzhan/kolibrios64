# PixLib

The native library exports all 17 entries in the order of KolibriOS
`programs/develop/libraries/pixlib/pixlib.c`. The original SDK examples
are installed in `/KOLIBRIOS/DEVELOP/SDK/PIXLIB`.

| Command | SDK file | Behavior |
| --- | --- | --- |
| `pxdemo1` | DEMO1 | Repeatedly draw colored rectangles with the original random sequence |
| `pxdemo2` | DEMO2 | Resize the window to see all six hatch patterns reflow |
| `pxdemo3 [file.dds]` | DEMO3 | Composite a 64×64 tile with a transparent black key |

Space pauses and resumes the animated examples. Esc exits. DEMO3 accepts
an uncompressed 640×384 ARGB32 DDS with ten columns of six rows. The
original source references `donut.dds` but omits the file. When the
atlas is unavailable or incompatible the example computes a lit torus
from a rotating 3D mesh of samples. The window is 16 pixels wider to fit
the full title and window controls.

## Native ABI

Use the declarations in `pixlib.h`. `START(1)` initializes the current
window's client surface and returns 1 on success. Call it again after
accepting a resize. `SCR_PIXMAP` refers to this surface. Lock it to batch
draw calls, then unlock it to present the result. The process owns the
screen buffer. Destroy application-created pixmaps and brushes explicitly.

The x64 software backend supports up to 64 simultaneous ARGB32 pixmaps
of at most 2048×2048 pixels and 256 brushes per module. Requested local
and GART allocations use system memory. Use `GetPixmapPitch` to obtain the
byte stride. Drawing and copying clip to the surface. Blits preserve
overlapping source data. Alpha uses the original integer weights and
right shift by eight. Drawing returns zero on success and -1 for invalid
parameters. The library expects serialized access.

Regenerate fasm2 includes with `python3 -B user/pixlib/generate.py`.
Run `python3 -B tests/stage2-desktop/check-pixlib.py --bin-dir build/fasm2`
for the host API and guest graphics tests.

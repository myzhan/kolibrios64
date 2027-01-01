# Gears

The two installed programs have separate upstream sources and controls.

| Path | Source and build |
|---|---|
| `/KOLIBRIOS/3D/GEARS` | Mesa demo in `programs/demos/gears`. The original GCC target is compiled by KTCC for x86-64 and packaged by fasm2 as `gcc.bin`. |
| `/SYS/3D/GEARS` and `/PROGRAMS/GEARS.BIN` | TinyGL asm_fork demo, assembled from `gears.asm` with its mesh and raster routines. |

## Mesa demo

The installed application and guest recipe compile the same original
`upstream/main.c` and `upstream/fps.c`. These define the three gear meshes,
materials, lighting, transforms, animation, FPS calculation and key handling.
The 400×400 window opens at (100, 100). Press F to toggle fullscreen and
Esc to exit. The display lists run through 25 imports from `/LIB/TINYGL.K64`.

`k64/kosgl.h` and `k64/kosgl.c` connect the original KOSGL calls to the
installed TinyGL module and K64 presentation services. Fullscreen normally
uses a separate color plane and TinyGL arena at the native desktop size,
including 3840×2160. If the display service lacks native acquisition, the
adapter retries the older 1024×768 mode. If a second surface allocation fails,
it renders at a reduced resolution using the idle window allocation and
uploads expanded rows in strips. The FPS overlay retains its native size.
If no surface fits, the program stays in the window.

## Rebuild

The ordinary fasm2 build uses the checked-in `gcc.inc`. From the repository
root, use these commands to regenerate it and verify the result.

```sh
python3 -B user/gears/build-gcc.py
python3 -B user/gears/build-gcc.py --check
```

Both commands accept `--host PATH` for an existing KTCC host compiler.
Otherwise the generator uses `tools/gen-ktcc.py --host-only` in a temporary
directory. It assembles the required SDK inputs there, derives the TinyGL
definition from the module and maps `gears.rsp` to the temporary SDK. It
emits the import table and compiled C body, includes the shared KTCC startup
and compares the complete fasm2 binary with KTCC output byte for byte.

In the guest, rebuild with
`tcc @/kolibrios/develop/tcc/build/gears.rsp -o /mygears`.

# Mario2

Native x86-64 port of the original KolibriOS Mario2 platform demo.
It preserves the 12 by 9 tile field, 40-pixel tiles, arrow-key controls,
jumping, gravity, collision and Esc/window-close behavior.

The upstream MARIOALL.BMP has inconsistent dimensions and the original
build_3 offset reads past the bitmap. This port keeps the original palette
and sprite footprint with safe native rectangles instead of reproducing the
out-of-bounds read.

Regenerate the C-- include with PYTHONPATH=tools python3 -B tools/gen-cmm-apps.py mario2 and assemble user/mario2/mario2.asm with fasm2.

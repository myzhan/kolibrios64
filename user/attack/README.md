# Ataka

Native x86-64 port of the original KolibriOS Attack game core.

The game keeps the original four-corner projectile rules, shield rotation,
health recovery, damage, level speed-up, and keyboard controls. Bitmap and
sound assets are intentionally replaced with rectangle drawing and text until
the 64-bit media helpers are ready.

Controls are the original keypad directions, the arrow keys, `N` to start, and
`Esc` or the window close button to exit.

`attack.cmm` is the source of truth. Regenerate `core.inc` with
`python3 tools/cmm64.py user/attack/attack.cmm --emit asm -o user/attack/core.inc`
before assembling `attack.asm`.

# Almaz

Native x86-64 port of the original KolibriOS **Almaz** dungeon game.
The game renders a 512×512 playfield in a native window and keeps the
original ten maps, animated sprites, enemies, gems, bullets and level loop.

## Controls

- Arrow keys move the hero
- `Z` shoots left
- `X` shoots right
- `Esc` closes the game

The binary is installed as `/PROGRAMS/ALMAZ.BIN` and
`/KOLIBRIOS/GAMES/ALMAZ`.

## Assets and build

`game.inc` and `sprites.raw` are generated from the original game sources by
`tools/gen-almaz.py`. Regenerate them with:

```sh
python3 tools/gen-almaz.py
```

The normal FASM2 build emits `build/user-almaz/almaz.bin`.
The desktop check in `tests/stage2-desktop/check-almaz.py` exercises the
original artwork, movement, shooting, gem pickup and exit path in QEMU.

Run `python3 -B tests/stage2-desktop/check-almaz.py --bin-dir build/fasm2`
to verify the penultimate and final gem thresholds, map copy and full
restart in a temporary guest, then exercise the regular keyboard checks.

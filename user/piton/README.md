# PITON 0.3.1 native graphical game

This is a native x86-64 graphical port of the original
`programs/games/piton/c_code.c`. It preserves the 32x32 board, snake growth,
rabbit placement, collision state, pause/game-over screens and the original
arrow-key direction rules. The old GBLIB and 32-bit window calls are replaced
with the K64 direct-color window and framebuffer blit ABI.

`generate.py` imports the original AZ3/AZ4 glyph strips and creates the
checked-in `glyphs.h` and `core.inc`. The targeted host check runs the actual
frame drawing and movement code. Build output is `build/user-piton/piton.bin`.

Press Space to start, pause or resume. Arrow keys turn the snake and Esc
returns to the title during play. Close the window to quit. Movement takes
seven 100 Hz ticks per cell. The loss screen stays up for 170 ticks.

The port marks the initial snake before spawning the rabbit, retains the
old tail when growing and refreshes the board immediately. A bounded spawn
fallback searches every interior cell and ends the round on a full board.

Run `python3 -B user/piton/generate.py` with the sibling KolibriOS checkout
to regenerate game.h, glyphs.h and core.inc. Run `python3 user/piton/check.py`
to test the renderer and controls without booting the whole system.

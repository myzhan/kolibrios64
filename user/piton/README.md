# PITON 0.3.1 native graphical game

This is a native x86-64 graphical port of the original
`programs/games/piton/c_code.c`. It preserves the 32x32 board, snake growth,
rabbit placement, collision state, pause/game-over screens and the original
arrow-key direction rules. The old GBLIB and 32-bit window calls are replaced
with the K64 direct-color window and framebuffer blit ABI.

`upstream/c_code.c` is a byte-for-byte copy of the supplied program.
`generate.py` escapes CP1251 bytes, normalizes whitespace and applies
`k64.patch` to a temporary copy to generate `game.h`. The native
`piton.c` translation unit provides drawing, key and clock adapters.
LLVM 18 compiles the C event loop (`kol_main`) and state transitions
(`piton_tick`) to `core.inc`. The fasm2 startup provides syscall wrappers
and calls `kol_main`. Build output is `build/user-piton/piton.bin`.

Press Space to start, pause or resume. Arrow keys turn the snake and Esc
returns to the title during play. Close the window to quit. Movement takes
seven 100 Hz ticks per cell, plus a 30-tick delay before the first step.
The loss screen stays up for 170 ticks. A close request wakes either timer.

The port marks the initial snake before spawning the rabbit, retains the
old tail when growing and refreshes the board immediately. A bounded spawn
fallback searches every interior cell and ends the round on a full board.

Regenerate with `python3 -B user/piton/generate.py --clang clang-18`.
Add `--source ../kolibrios` to compare the C snapshot and import the original
AZ3/AZ4 glyph strips. Without that option the build uses the checked-in
`glyphs.h`. Add `--check` to compare generated files without writing them.
The optional host check `python3 user/piton/check.py` exercises the renderer
and movement code against an in-memory screen.

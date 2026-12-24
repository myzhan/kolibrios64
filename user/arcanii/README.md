# Arcanoid II

Run `arcanii` to open jj's five-level game in a 400×300 playfield.
Press Space to advance from the title to the level screen, Space again
to position the paddle with the mouse, then Space to launch the ball.
After losing a ball, move the paddle and press Space to relaunch.
F2 slows the ball down, F3 speeds it up, and Esc quits.

The desktop installs the same native K64APP01 file at
`/PROGRAMS/ARCANII.BIN` and `/KOLIBRIOS/GAMES/ARCANII`.
The build uses the checked-in `game.inc` and `sprites.raw` generated
by `tools/gen-arcanii.py`.

After building, run the focused QEMU check from the repository root.

```sh
python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 arcanii
```

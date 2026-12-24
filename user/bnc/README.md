# Bulls-and-Cows v0.01

Run `bnc`. Enter four different digits and press Enter. A leading zero is
valid. Backspace edits the current guess. Short guesses and repeated digits
do not spend a turn.

`B` counts matching positions and `C` counts correct digits in other positions.
For example, guessing `1234` against `7632` gives `B:1 C:1`. Get four bulls
within nine turns. Click **New** to start again or press Esc to close.

This native fasm2 port adapts the input, random generator, scoring and history
from `programs/games/bnc/{main,code,data}.inc`. The original PNG files are
example screenshots. The window uses native decorations and the system font.
The ninth completed row and a successful guess both end input, keeping the
original history within bounds.

Run `python3 -B tests/stage2-desktop/check-bnc.py` after the desktop build.
The QEMU test solves a random game using only the visible scores.

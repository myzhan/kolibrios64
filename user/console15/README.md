# Console15

Run `console15` from Run to play O. Bogomaz's console version of the
15 puzzle in TERM.BIN. Each arrow slides a numbered tile in that direction
into the blank, shown as `_`. An invalid move prints a warning. Press Esc
to quit, or any key after winning to dismiss the result.

The C port adapts `programs/games/console15/c_code.c` and the original
random generator in `system/stdlib.c`. A fixed board replaces the four
heap allocations. A parity check corrects unsolvable deals. The original
victory condition checks the first thirteen positions, so the last row
can contain the blank anywhere after 13.

After editing `console15.c`, run `python3 -B user/console15/generate.py`
from the repository root to regenerate `core.inc`. The normal build only
needs fasm2.

Run the host checks and interactive QEMU test from the repository root.

```sh
mkdir -p build/user-console15
cc -O2 -Wall -Werror user/console15/check.c -o build/user-console15/check
build/user-console15/check
python3 -B tests/stage2-desktop/check-console15.py --bin-dir build/fasm2
```

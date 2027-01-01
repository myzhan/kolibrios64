# Solitaire

This is the C++ Console-Solitaire game at `/KOLIBRIOS/GAMES/SOLITAIRE`.
The separate `SOLITARE` program has a different upstream source.

The board starts with the original 24 top cards, seven tableau columns
and four foundations. Click any top card or a face-up card on the board,
then click a column or the foundation area. A selection on the board
includes the face-up cards below it. A foundation accepts a single card.

Use **Left/Right** to select a column, **Up/Down** to select a run and
**Space** to pick up or place it. **S** cycles the top list, **F** moves
a card to its foundation, and **Tab** cancels. **R** restarts the same
deal. **Esc**, **9** or the window close button exits.

The original four choices also accept keyboard input. Type the choice
number, then the fields in one line and press Enter. Columns start at 1.

| Key | Action | Example input |
| --- | --- | --- |
| 1 | Top to foundation | `B S A` |
| 2 | Top to board | `R D 3 7` |
| 3 | Board to board | `1 2 R H 6` |
| 4 | Board to foundation | `1` |

The examples illustrate syntax. Whether a move is legal depends on the
current board. Colors are B and R, suits are S, H, D and C. Ranks run from
A through 2–10 and J, Q, K.

The original `solitaire.txt` is built into the image. An optional filename
argument loads another deal of up to 4096 bytes in the same layout. Each
suit and rank must appear exactly once. Each tableau column must have
its final card up and the rest down. A rejected file shows an error and
offers R to play the bundled deal.

## Build

`upstream/` is a byte-for-byte copy of KolibriOS `programs/games/solitaire`.
The generator selects the original C++ classes, deal routines and moves.
`k64.patch` adapts a private build copy for prevalidated records, fixed
node storage, bounds checks and window status messages. The implementation
of `List::addcardtolist` is compiled unchanged. `window.cpp` handles K64
input, drawing, scoring and the checks for winning. The original console
streams and prompts are replaced by the graphical interface.

```sh
python3 -B user/solitaire/generate.py --clang clang-18
python3 -B user/solitaire/generate.py --clang clang-18 --source ../kolibrios --check
python3 -B user/solitaire/check.py
```

Regeneration uses LLVM 18 and `patch`. The standard fasm2 build consumes
`core.inc` and the original deal directly.

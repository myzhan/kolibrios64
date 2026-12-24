# mCities

Native x86-64 port of the original `programs/games/mcities` two-player city
name game. Enter a city in UTF-8, `*` starts a new game and `!` prints the
used-city list. A city must begin with the final letter of the previous city.
Russian `ы` and `ь` use the preceding letter, as in the original rules.

Use Left/Right, Home/End, Backspace and Delete to edit up to 31 characters.
Esc clears the input. Press Enter on an empty line or Ctrl+D to exit.

The city list is generated from the original CP866 `base.h` and stored as
UTF-8 in `cities.dat`. Run `python3 -B user/mcities/check.py` for the host
fixture check.

Run `python3 -B user/mcities/generate.py` after changing the C source.
Use `--import` only when refreshing the dictionary from a sibling KolibriOS checkout.

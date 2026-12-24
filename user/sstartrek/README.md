# Super Star Trek

Run `sstartrek` in TERM.BIN. For a quick start type `regular short novice abc`
at the first prompt. The last word is your self-destruct password. Use `srscan`
to see your sector, `lrscan` for nearby quadrants, `commands` for the command
list and `help warp` to read the original manual. Press Enter at a page break.
Type `quit` and answer `n` to finish, or press Esc for immediate exit.

Use `freeze test` to save to `test.trk` in the current directory. Start a new
session with `frozen test` to restore it. Use a writable directory and a short
file name without slashes. K64 saves include a checksum and use native game
structures. They are specific to this port.

The nine C modules and manual in `game/` come from
`programs/games/sstartrek/en/`. The port enables scoring, cloaking and capture.
It replaces platform-specific console, clock, file and math calls, bounds input,
and prints messages immediately. The normal build assembles the checked-in
`core.inc` and embeds the manual. To regenerate after editing C, then assemble
and run the deterministic host console test, use the following from the repo root.

```sh
python3 -B user/sstartrek/generate.py
python3 -B user/sstartrek/check.py --assemble
```

Without `--assemble`, the check uses `build/user-sstartrek/sstartrek.bin` if
available. It checks the K64 header and embedded manual, then exercises the C
game with scripted input, partial console writes and an in-memory save file.

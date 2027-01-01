# MiniUnz

The installed tool runs at `/KOLIBRIOS/UTILS/MINIZIP/MINIUNZ`. The
command line accepts `miniunz [-exvlo] [-p password] file.zip [member]
[-d directory]`. Use `-l` or `-v` to list, `-e` to discard directories
and `-x` to keep them. Existing files require confirmation unless
`-o` was supplied.

## Source and build

This is a native adaptation of Gilles Vollant's MiniUnz 1.01e.
The original sources and license notices are in
`user/minizip/upstream/` from KolibriOS `programs/fs/minizip/`.

* `tools/gen-minizip.py` compiles `miniunz.c` in this directory into
  `core.inc`. This frontend parses the K64 command line, quotes and
  working directory, and opens a terminal for a direct desktop launch.
* `tools/gen-miniunz.py` takes the original `do_list`, `do_extract` and
  `do_extract_onefile` from the upstream C file. In a temporary copy it
  enlarges the listing name buffer and redirects the data row to the
  native terminal formatter. It compiles these routines with `driver.c`
  into `driver.inc`. The adapter supplies the cursor, overwrite prompt,
  output selection and process status. A failed item stops the batch
  and sets a nonzero status even though upstream `do_extract` returns 0.
* `main.inc` bridges the SysV calls and asserts the layout of the Unz
  directory record. The ordinary fasm2 build uses both generated includes.

Regenerate the driver with `python3 tools/gen-miniunz.py --clang clang-18`.
Add `--check` to compare against the checked-in output. The separate
`core.inc` matches Apple Clang 21. Different compiler versions can
produce different assembly for the same parser.

## Archive backend

The standalone SDK recipe still builds the original CLI with its
MiniZip library. The installed tool calls the shared K64 Unz backend
for each selected member. This preserves its bounded ZIP64 handling,
Unicode and CP437 decoding, password support and staged file writes.
The backend validates the complete member name before the C callback
can flatten it. It checks the compressed extent, output size and CRC
before committing each file. Already committed members remain in place
if a later member fails.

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
* The same generator imports the little-endian readers, DOS time conversion,
  ASCII comparison, `unzlocal_GetCurrentFileInfoInternal`, `unzGoToFirstFile`
  and `unzGoToNextFile` from the original `unzip.c`. In the temporary copy it
  gives the two iterators local names and initializes the byte result on
  failed reads. The upstream source snapshot stays intact.
* `main.inc` bridges the SysV calls and asserts the layout of the Unz
  directory record. The ordinary fasm2 build uses both generated includes.

Regenerate the driver with `python3 tools/gen-miniunz.py --clang clang-18`.
Add `--check` to compare against the checked-in output. The separate
`core.inc` matches Apple Clang 21. Different compiler versions can
produce different assembly for the same parser.

## Archive backend

The standalone SDK recipe still builds the original CLI with its
MiniZip library. For the installed tool, `directory.h` searches the final
65,557 bytes for a valid end record, checks classic and ZIP64 counts and
offsets and allocates a table for up to 2,048 entries. The original C
iterator reads each fixed header from a bounded 46-byte window. K64 checks
the remaining lengths in 64 bits and resolves ZIP64 extra fields before
narrowing offsets and sizes to the FAT32 limit.

The shared Unz code still handles exact file reads, extra-field lookup,
Unicode and CP437 decoding, local headers, descriptors, password support,
DEFLATE and staged writes. It validates the complete name before MiniUnz
can flatten it. It checks the compressed extent, output size and CRC
before committing each file. Already committed members remain in place
if a later member fails.

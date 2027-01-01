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
  native terminal formatter. `member.patch` adapts the upstream
  `do_extract_currentfile` and `makedir` in the temporary directory. Their
  filename splitting, basename choice and parent directory walk compile
  alongside `driver.c` into `driver.inc`. The adapter handles the cursor,
  overwrite prompt, output and process status. A failed item stops the batch
  and sets a nonzero status even though upstream `do_extract` returns 0.
* The same generator imports the little-endian readers, DOS time conversion,
  ASCII comparison, `unzlocal_GetCurrentFileInfoInternal`, `unzGoToFirstFile`
  and `unzGoToNextFile` from the original `unzip.c`. It also builds the
  original local-header parser `unzlocal_CheckCurrentFileCoherencyHeader`.
  In the temporary copy it gives the iterators local names, initializes
  byte results on failed reads and defers ZIP64 size placeholders to the
  wide size checks in `extract.h`. The upstream source snapshot stays intact.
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

The C reader keeps the raw member name for comparison against the local
header. It decodes UTF-8 and Info-ZIP Unicode path overrides, falling back
to the CP437 table generated from the Python standard library. It checks
the complete decoded name before stripping directories. The local reader
operates on a bounded 30-byte header and checks flags, sizes, the entire
compressed extent and data descriptors with or without a signature.

The C extraction loop streams stored or deflated bytes into a staged FAT32
write. It checks consumed bytes, output length and CRC before committing
each member. Already committed members remain in place if a later one fails.

MiniUnz has a separate entry and state in `miniunz.asm`. It shares Unz's
member layout, exact reads, UTF-8 validation, password and DEFLATE routines.
The generator includes the original `inflate_source_byte` refill routine
from `user/unz/extract.inc` verbatim. The graphical Unz builds independently.

# Native libmpg123 compatibility library

This directory provides a native x86-64 `K64LIB03` module at `/LIB/LIBMPG123.K64`.
The module keeps the core streaming entry points used by KolibriOS players and
uses the existing `/LIB/MINIMP3.K64` decoder as its Layer III backend.

Implemented entry points are `mpg123_init`, `mpg123_exit`, `mpg123_new`,
`mpg123_delete`, `mpg123_open_feed`, `mpg123_feed`, `mpg123_decode`,
`mpg123_decode_frame`, `mpg123_read`, `mpg123_getformat`, `mpg123_close`,
and the error and output-size queries.

The historical 32-bit source under `programs/develop/libraries/libmpg123` is
larger and depends on the 32-bit newlib DLL ABI. It is retained as the reference
implementation. This K64 module is a compact compatibility subset, with a
bounded two-handle pool and 16-bit signed PCM output. ID3, equalizer, and decoder-selection APIs are intentionally not included.

Regenerate the generated assembly with `python3 generate.py`. The script uses
freestanding clang and `tools/native_fasm.py`. The generated include is checked
into this directory so the normal fasm2 image build remains deterministic.

Use mpg123_open for local files. mpg123_tell, mpg123_seek and mpg123_length
use samples per channel and include encoder delay and padding. The first length
query decodes to EOF and restores the cursor. Backward seeks replay from the
start to reconstruct decoder state. These operations can be slow on long files.
The file descriptor belongs to the handle until closed, replaced or deleted.

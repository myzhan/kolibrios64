# HTTP Downloader

Native ports of `get.asm` and `deflate.asm` from the HTTP library examples.
Use `httpdl` for plain GET or `httpdeflate` to advertise DEFLATE support.
Both share the same UI and file writer. The separate Network menu client
retains its original `httpget` command.
Run `httpdeflate`, complete the URL, then use Tab to edit the path or
Select to open Files. Press Enter or Download to save. Stop or Esc cancels
an active transfer. Esc closes the idle window.

For a silent download, run `httpdeflate http://host/file /output.bin`.
The destination defaults to `/sys/.download`. The command exits with status
0 on success and 1 on error.

The downloader uses `/LIB/HTTP.K64` for both modes. It accepts HTTP
200 responses with a zlib-wrapped DEFLATE stream or uncompressed data.
Other encodings, corrupt checksums and trailing compressed data abort the
staged FAT32 write. The window accepts printable ASCII via the keyboard.

Run `python3 -B user/httpdeflate/generate.py` after changing the C source.
The regular fasm2 build uses the generated includes. Run the loopback test
with `python3 -B tests/stage2-desktop/check-httpdeflate.py --bin-dir build/fasm2`.

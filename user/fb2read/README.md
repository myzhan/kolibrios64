# FB2 Reader

The native x86-64 reader follows Anton Krotov's Oberon-07 FB2 Reader.
Launch `fb2read /book.fb2` or press O to choose a file. Use the wheel or
arrow keys to scroll, Page Up and Page Down to turn pages, and + or − to
change size. Zoom keeps the text at the top of the page in view.

T opens the contents, I shows metadata and F starts a search. Left and
Right go through reading history. N switches the theme. Esc leaves a
panel or closes the book.

Click a note to jump to its chapter. Clicking an HTTP or HTTPS link sends
the URL to the browser in `/SYS/SETTINGS/FB2READ.INI` under `[Paths]`.
The default is `/SYS/NETWORK/WEBVIEW`. Set `browser=` to disable external
launches. The browser determines protocol support. Use percent escapes
for spaces in URLs and XML escapes such as `&amp;` for query separators.
The reader remembers visited destinations with the reading position.

Run `python3 -B tests/stage2-desktop/check-fb2-links.py --bin-dir build/fasm2`
to check browser handoff, navigation, wheel scrolling, zoom and history
in QEMU. The test browser records its argument on a temporary disk.

## Desktop Oberon-07 core

The graphical `/SYS/FB2READ` starts in the native Oberon-07 runtime.
The original Encoding module supplies the CP1251 and CP866 tables. Search
uses the original case mapping, byte comparisons and first-byte index from
Search.ob07. F2 starts at the beginning, F3 searches forward and F4 goes
back. The input field accepts Unicode keyboard events representable in
CP1251. Its CP866 font is separate from the KF book font.

The Oberon core builds line starts from the current KF glyph widths and
inline styles, then locates display lines by book offset. It builds the
search index lazily on first use and invalidates it when a book opens.
The desktop keeps a single displayed byte position for highlighting,
history and links. The assembly code still handles the file dialog and
window, bounded FB2 and plain-text parsing, UTF-8 validation, styling,
KF measurement and rasterization, painting, navigation, links, settings
and history files. The original full DOM and GUI modules are not linked.

`generate.py` combines the selected Oberon procedures with
`desktop/Reader.ob07.in`. It uses fasm2 to assemble `desktop/bridge.asm`
for the compiler's inline code directive. The native K64 compiler emits
one program, captured in `reader.inc`. The desktop assembly resolves one
address in the bridge to its `start` label. The bridge passes the command
line, the Oberon callback and the code-page maps to the window. The first
64 KiB of writable globals are reserved for Oberon.

To regenerate, use an existing test kernel and the assembled OB07 compiler.
The generator runs only the compiler in a private guest, then reads the
result from the temporary FAT32 volume. Normal fasm2 builds use the
checked-in include. After assembly, the second command also compares
the linked application with the compiler output.

```sh
python3 -B user/fb2read/generate.py --bin-dir build/fasm2
python3 -B user/fb2read/generate.py --bin-dir build/fasm2 --check --image build/user-fb2read/fb2read.bin
```

## Original Oberon-07 XML modules

The native compiler can also build the XML reader independently from
`/KOLIBRIOS/DEVELOP/OBERON07/FB2`. To compile the console client in K64
use the original compiler's uppercase keyword mode.

```text
term --exec /programs/ob07.bin /kolibrios/develop/oberon07/fb2/Book.ob07 kos64exe -out /book.bin -upper -stk 4
```

`Book.ob07` accepts one FB2 path and reports the number of immediate
children of the FictionBook element. Seven source modules come from
`programs/other/fb2reader/SRC`. Encoding, LISTS, tables and XML are
unchanged. The generator adapts ReadFile, Strings and Search from the byte-exact
copies in `upstream`. Run `python3 -B tools/gen-fb2-sdk.py --check --upstream ../kolibrios`
to check all seven. Omit `--check` to regenerate the three adapted modules.

The K64 implementation uses the native heap and pointer-sized Vector
entries, reads four bytes for the XML comment marker, and provides
Oberon replacements for the two i386 text imports. SysUtils reports
errors to the console. This console client uses the XML tree and UTF-8 byte offsets.
The desktop reader searches its displayed CP1251 text instead.

Use `book /path/to/file.fb2 [--case] "search text"` to build the original
text index and count matches in each body. The client prints up to eight
UTF-8 byte offsets per body and a total count. Matches can overlap. The
default case folding uses the upstream ASCII and Cyrillic tables. Use
`--case` for an exact match.

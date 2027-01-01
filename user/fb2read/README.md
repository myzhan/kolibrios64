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

## Original Oberon-07 XML modules

The graphical `/SYS/FB2READ` still uses the assembly implementation.
The native compiler can build the XML reader independently from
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
errors to the console. The GUI, layout, search highlighting
and history still need their original Oberon modules connected to K64.

Use `book /path/to/file.fb2 [--case] "search text"` to build the original
text index and count matches in each body. The client prints up to eight
UTF-8 byte offsets per body and a total count. Matches can overlap. The
default case folding uses the upstream ASCII and Cyrillic tables. Use
`--case` for an exact match.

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

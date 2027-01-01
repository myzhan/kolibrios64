# CEdit 1.1 on K64

The installed `/SYS/DEVELOP/CEDIT` links two native Oberon-07 components.
`Blocks.ob07` handles grouped indent, outdent and line movement. The
document component accepts the active tab and edits its normalized LF
buffer directly. It owns span ordering, replacement, undo and redo,
bookmark shifts, character and word movement, selection, Home, line
duplication and deletion, autoindented Enter and Backspace, and case
conversion. Up to 32 tabs retain independent 320 KiB buffers and
change logs. A rejected oversized edit leaves the log and document intact.

Ctrl+N appends a tab, Ctrl+Tab cycles through them in order and Ctrl+W
closes the current tab. Double-click unused space on the tab strip
to create a new document. Middle-click a tab or click its right-hand x
to close it. The arrows at the left scroll the strip one title at a time
without selecting a different document.
Closing an inactive clean tab preserves the active document. A dirty
tab is selected for discard confirmation. Closing the last tab in the
strip selects its left neighbor or exits when no document remains.
Opening the same path again selects the existing buffer, even when all
32 slots are in use. Path matching folds ASCII case like the original
editor. It does not resolve different aliases for the same file.

Ctrl+F2 toggles a bookmark on the current line. F2 and Shift+F2 cycle
forward and backward with wraparound, restoring the stored column.
The gutter marks up to 32 labeled rows per tab. Markers follow text
changes, block moves, indentation, replacement and undo or redo. A
bookmark toggle itself leaves the saved state and edit history intact.

Options → Auto brackets enables the original automatic closing of
`(`, `[` and `{`. It starts off and applies to typed characters across
all tabs in this session. An opening bracket replaces selected text
with a pair and places the caret between the two characters. Undo and
redo keep that edit together. Pasting a bracket inserts it literally.

Ctrl+Left and Ctrl+Right stop at runs of word characters, punctuation and
whitespace. Ctrl+E selects a word. Home goes to the first nonspace,
then the start of the line. Ctrl+U and Ctrl+L handle the original Latin
and Cyrillic case pairs in UTF-8, CP866 and CP1251 documents. With no
selection they convert the run of letters immediately before the
caret. A number, underscore or space stops the conversion. Enter copies the
indentation of the preceding nonblank line. Backspace in leading
whitespace restores the closest earlier line's smaller indentation.

Up and Down keep the preferred display column when crossing short
lines. Page Up and Page Down move a full viewport. Add Ctrl to reach the
first or last visible row. Shift extends the current selection. Ctrl+G
accepts a one-based line number and leaves the caret in place when the
number is outside the document. A click in a tab cell snaps to its
nearest edge, choosing the right side at the midpoint.

Drag with the left button to select in either direction, or Shift+click to
extend the current selection. Hold beyond the text area to scroll toward
the pointer, including outside the window. Double-click selects a word
using the same rule as Ctrl+E. On punctuation or whitespace this selects
the preceding word on the same line, when present. As in the original
`CEdit.click`, clicking within a selection starts a new one unless
Shift is down. Ctrl+drag also selects text without moving or duplicating it.

The status bar shows the character and row counts for a selection when
no message or search result takes precedence. A tab counts once and a
line break counts twice, following the original clipboard convention.
A four-byte UTF-8 character counts as one display cell.

Right-click the document area, press Shift+F10 or use the Menu key
with the pointer over the document. The menu preserves the current
selection. Undo and Redo follow the change log. Cut, Copy and Delete
require a selection, Paste requires text on the clipboard, and Select
All stays available. Press Up or Down to cycle through the seven rows,
Enter to activate the highlighted command or Escape to dismiss it.
A pointer command requires a press and release on the same row.

Use the wheel to browse three lines per step, Shift+wheel to move
three columns, or a native horizontal wheel for the same horizontal
motion. Both scrollbars support thumb dragging, track clicks and
single-step arrows. Hold an arrow for 40 ticks to start repeating
every three ticks. Scrolling preserves the selection and caret even
when they leave the viewport. Each tab retains its own viewport.
Navigation and editing bring the caret back into view.

Ctrl+F and Ctrl+H take a single-line selection without tabs as the
initial search. F3 and Shift+F3 wrap forward and backward. The status
bar shows the selected occurrence and the total. While typing a query
or a replacement, matches throughout the document appear in inverted
colors. Changing the search options updates the preview without moving
the caret. The current selection keeps its selection colors.

Outside a search, selecting one complete identifier highlights other
whole occurrences without replacing the F3 query. This uses the stock
case-sensitive extensions from CEDIT.INI (ini, json, ob07, c, h, cpp,
lua, zator). Other documents fold case. Runtime changes to language
definitions are not read. The selection limit is 127 word characters.

Tab and Shift+Tab cycle between Find, Replace with and Go to line.
The K64 panel displays one field at a time and keeps all three drafts.
F3 works in every field and leaves the draft in place. F6 selects
backward search. Shift+F3 and Find prev reverse the chosen direction
once. Shift+Esc hides the panel and keeps highlighting the current query.
Esc clears a hidden search. In the panel, Esc drops any unsubmitted
draft. A query already used for F3 remains available.

Click a checkbox or use its function key. F4 toggles match case and
F5 toggles whole word. Both start off as in
the original editor. The whole-word check only applies when every
query character belongs to the original word class. Ctrl+V accepts a
single line of up to 127 UTF-8 bytes, including non-ASCII text. The
keyboard accepts Unicode text in the prompts and characters representable
in the current document's encoding in the editor. In the replacement prompt,
Enter changes the selected match or the next occurrence. Ctrl+Enter
replaces all non-overlapping matches as one undoable edit. Replacement
text that cannot be encoded in a CP866 or CP1251 tab is rejected before editing.

Options → Trim at save follows the original CEDIT.INI default and starts
enabled. Saving strips ASCII spaces and tabs from each line end, including
the last line. It preserves line breaks, leading and internal whitespace
on nonempty lines, and nonbreaking spaces. This changes only the saved
bytes. The document, selection, bookmarks and undo history stay intact.
To export a file with its original trailing whitespace, turn this option
off before saving. This also works after a trimmed save if the document
is still open. Options → Line numbers and View → Line numbers control
the same gutter labels. Option changes last for the editor session.

The encoding menu changes the next save to CP866, CP1251, UTF-8 or UTF-8
with a BOM. It also selects LF, CRLF or CR. These changes use the
same undo and redo history as text edits. The status bar shows the
output format and, when different, the source encoding. Changing the
save encoding preserves the in-memory byte representation and all
offsets. Reopen a converted file to edit it in its new encoding.

If detection chose the wrong encoding, select `Read as CP1251`,
`Read as CP866` or `Read as UTF-8` before editing. This reinterprets the
current bytes, including any edits, without reloading the file. It also
sets the matching save format. Ctrl+Z restores both choices. A tab whose
UTF-8 BOM was stripped on input cannot be reinterpreted. Invalid UTF-8
and the undefined Windows-1251 byte 98h prevent selecting those readers.
Characters outside the bitmap font can display as `?` while retaining
their original values.

The original `programs/develop/cedit/SRC` modules `Text.ob07`, `Lines.ob07`,
`Search.ob07`, `Utils.ob07`, `RW.ob07`, `Encodings.ob07`, `CEdit.ob07`,
`Tabs.ob07` and `Scroll.ob07` are preserved
in `upstream/`.
The generator uses the original classification
and case procedures and adapts `leadingSpaces` and `getWordPos` to UTF-8
and legacy byte offsets. `Document.ob07.in` supplies the K64 implementation
of the other editing operations. `Search.ob07.in` integrates
`Search.find`, `Utils.streq` and the match selection loop from
`Text.findNext`. A temporary WCHAR index decodes UTF-8 including surrogate
pairs, CP866 and CP1251. Only the requested first-character bucket is built.
The position map preserves exact byte spans for grouped replacement
and bookmark mapping. The search workspace grows on demand with the
active document and requires at most 10 bytes per input byte plus 8.
The `CEdit.KeyDown` Tab branches and F3 direction selection are extracted
into `Search.ob07.in`. `PanelKey` stages the UTF-8 drafts and routes
actions to the existing navigation, Find and Replace commands. The two-step
Ctrl+H and Enter shortcut for replacement remains available on K64.
The original `Text.wordSel` validation and `Search.find` feed a 40 KiB
bitmap shared by the active view. Each bit identifies a matched byte.
The painter uses one bit test per visible glyph outside the selection.
Edits and tab changes invalidate the bitmap. The cache key includes
the source encoding, case and whole-word flags and folded query, so
repainting and scrolling need no search workspace on a cache hit.

`Tabs.ob07.in` uses `Tabs.switch` with a variable-width strip and the
ordered text pointers from `CEdit.insert`, `closeFile` and `getFileNum`.
The slot holding each text and history buffer remains stable when the
order changes. The native block allocator reserves 241 pages of virtual
space per slot. The kernel supplies physical pages on first access.
Closing a slot returns its pages. The shared line vector and temporary
buffers live on the resizable heap.

`TabLayout.ob07.in` adapts `Tabs.setArea`, `tabWidth`, `Width`, `draw`,
`scroll` and `DblClicked`. UTF-8 titles use up to 30 cells, including
an ellipsis for longer names. The painter and pointer handler share the
visible range and exact positions of the tabs and close buttons. A pair
of left presses on empty space must meet the system double-click delay
and the four-pixel tolerance in `CEdit.MouseEvent`. Keyboard input,
focus loss and other clicks cancel the pending pair.

`Labels.ob07.in` adapts `Text.toggleLabel` and
`Text.gotoLabel` to a sparse table of byte positions. Each edit stores
the before and after positions of the slots in use. `BlockCommit.ob07.in`
maps positions and commits the block leaf's edit as a single change.

`Codec.ob07.in` applies the original `Lines.trimLength` and the length
choice from `Text.save` to each staged output row before its separator.
It uses the original CP866 and CP1251 table initialization, buffered
byte and scalar readers, encoding and line-ending detection, UTF-8
writer and newline routine. K64 also accepts four-byte UTF-8, rejects
overlong sequences and surrogate code points in that encoding, and
gives valid UTF-8 priority, including plain ASCII. For other files
the original byte vote must favor Windows-1251, with at least two
bytes in E0h–FFh, evidence outside the shared E0h–F1h range and no
98h byte. Otherwise CP866 remains the fallback. Explicitly tagged CP866
and CP1251 clipboard data bypass detection. Only an initial UTF-8 BOM is
removed. Embedded NUL bytes fail before the tab is changed. All line
breaks are normalized to LF and written using the first detected style
or LF when there was none. The normalized limit is 320 KiB. A transient
buffer can hold the full CRLF expansion plus the BOM and a small reverse
map. Encoding failures, including a character unavailable in the target page,
are reported before opening the output transaction.

`Vector.ob07.in` adapts the original Lines vector accessors to packed
32-bit offsets on a 64-bit heap. One 1,310,724-byte array serves the
active tab. It covers the worst case of a 320 KiB document filled with
newlines, including the final empty line. Opening or switching a tab
rebuilds the vector. Each later edit, undo or redo replaces only the
changed line starts and shifts the surviving suffix by the byte delta.
Looking up a line start uses one indexed load. Locating the caret uses
binary search and counts the cells preceding it on that line.

`Input.ob07.in` adapts the original `Text.input` bracket logic, the
`changeCase` backward scan and the `getSelCnt` character counter.
A tab activation or document splice invalidates the count cache.
During a drag with a fixed anchor the UTF-8 counter scans just the
interval between the previous and new endpoints.

`Navigation.ob07.in` adapts the original `Text.UpDown`, `getLine2`,
`goto`, `mouse`, `searchScroll`, viewport adjustment from `SetPos` and
the page, Home and End branches of `key`. The UI passes the visible grid
and mouse samples to `NavigateDocument`. `Mouse.ob07.in` binds the original
`CEdit.click` branch and `CEdit.MouseEvent` timing and four-pixel
tolerance to the native press, hold and release phases. The OS supplies
the double-click interval. The original ten-tick hold delay applies to
continuous selection. A final movement on release can also complete a
short drag. Each sample outside the viewport moves at most three rows
or four columns beyond its nearest edge. The native pointer adapter
uses signed client coordinates and scales them back to the canvas in
a maximized window. Focus loss, keyboard input and wheel scrolling
cancel capture. The adapted `Text.selectWord` uses whole characters
at both ends of the selection and stops at LF.

The assembly layer manages path handling and file system calls, tab
drawing, search dialogs, rendering, key bindings, clipboard access and
application launch. It steps through visible glyphs
for painting. The separate T_EDIT target retains its assembly editor,
sparse line index and original navigation.

`Scroll.ob07.in` uses the original `Scroll.setPos`, `setValue`,
`MouseDown`, `MouseMove`, `MouseUp`, `Text.scroll` and the wheel
branch of `CEdit.MouseEvent`. Positive integer ratios avoid the OB07
floating-point runtime. A nonblocking timer replaces the original
button polling loop. The scroll limits match the original last row
and maximum line width, starting at 64 columns. The width counts
display cells including tab expansion and only grows over the tab's
lifetime. Scrollbar sampling stops on release, focus loss or leaving
the client. Only the platform event and drawing layer uses assembly
for these controls.

`Context.ob07.in` binds the original `CEdit.CreateContextMenu`,
`ShowMenu`, `ClickMenu` and the sizing and selection rules of
`Menu.ob07` to `ContextDocument`. The generator extracts the captions
into `context-items.inc`. The native renderer paints a client overlay
instead of creating a separate thread and window. Its coordinates
flip left and up at the document edges. The platform checks the latest
clipboard item’s type and size without copying its contents. Actual Paste
reads and validates a fresh snapshot, and Cut only deletes the span
after Copy succeeds.

## Document tests

`python3 -B tests/stage2-desktop/check-cedit-core.py` assembles the two
checked-in components with fasm2 and links them into an AMD64 C test on
the host. The test exercises the document functions directly without
starting the editor. It checks context menu placement and command dispatch, the BOM
and CRLF bytes after a block move,
undo, redo and indent, then covers overlapping transfers with each byte
remainder and verifies the bytes after the document and undo record.
The tests also save the complete DocPack system functions and FASM
manuals and the source files used by the Open path regression with both
trim settings. They check the exact BOM and CRLF expansion at the 320 KiB
limit. The partial-word loops in `Transfer` use `SYSTEM.PUT8` because the
Oberon compiler widens BYTE variables to INTEGER for `SYSTEM.PUT`.

## Regeneration

```sh
python3 -B user/cedit/generate.py --bin-dir build/fasm2
python3 -B user/cedit/generate.py --bin-dir build/fasm2 --verify --image build/user-cedit/cedit.bin
```

Run the first command with a built kernel and OB07 compiler. It runs only
the compiler in a private guest. Use `--verify` to compare both components'
assembled bytes and all eight document offsets without ndisasm. Use `--check` to regenerate and
compare the assembly text with ndisasm. Both checks leave the include intact. The optional `--source ../kolibrios`
compares all ten imported modules byte-for-byte. To use a host compiler,
pass `--compiler /path/to/compiler` and optionally `--runner /path/to/runner`.
The compiler needs its Linux target library directory. Use
`generate-blocks.py --compiler /path/to/compiler --check` to check the
standalone block editor. If `Blocks.ob07` changes, regenerate `blocks.inc`
first by omitting `--check` from the block generator command.

The compiler's `linux64so` output provides named System V AMD64 procedure
boundaries. The extractor takes the code from `SelectSpan` up to
`EndDocument`, excludes the loader and runtime, and rejects external
branches, nonlocal memory references and relocations. It uses ndisasm
(tested with 3.02) to generate `document-core.inc` and requires fasm2
to reproduce every byte. After assembling CEdit, `--image` verifies
both components, the original menu captions, Unicode lookup tables and all nine calls
from the desktop. The ordinary application build
uses the checked-in includes without a guest or disassembler.

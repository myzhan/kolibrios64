# CEdit 1.1 on K64

The installed `/SYS/DEVELOP/CEDIT` links two native Oberon-07 components.
`Blocks.ob07` handles grouped indent, outdent and line movement. The
document component accepts the active tab and edits its normalized LF
buffer directly. It owns span ordering, replacement, undo and redo,
bookmark shifts, character and word movement, selection, Home, line
duplication and deletion, autoindented Enter and Backspace, and case
conversion. The four tabs retain independent 320 KiB buffers and
change logs. A rejected oversized edit leaves the log and document intact.

Ctrl+Left and Ctrl+Right stop at runs of word characters, punctuation and
whitespace. Ctrl+E selects a word. Home goes to the first nonspace,
then the start of the line. Ctrl+U and Ctrl+L handle the original Latin
and Cyrillic case pairs in UTF-8 and CP866 documents. Enter copies the
indentation of the preceding nonblank line. Backspace in leading
whitespace restores the closest earlier line's smaller indentation.

The original `programs/develop/cedit/SRC/Text.ob07` and `Utils.ob07` are
preserved in `upstream/`. The generator uses the original classification
and case procedures and adapts `leadingSpaces` and `getWordPos` to UTF-8
and CP866 byte offsets. `Document.ob07.in` supplies the K64 implementation
of the other operations. It uses the existing packed change log and
sparse line index instead of rebuilding a linked list of WCHAR rows.
The assembly UI still manages files, tabs, the line index, viewport,
vertical movement, search dialogs and matching, rendering, key bindings,
clipboard access and application launch. The separate T_EDIT target uses
its own assembly path for document editing.

## Regeneration

```sh
python3 -B user/cedit/generate.py --bin-dir build/fasm2
python3 -B user/cedit/generate.py --bin-dir build/fasm2 --verify --image build/user-cedit/cedit.bin
```

Run the first command with a built kernel and OB07 compiler. It runs only
the compiler in a private guest. Use `--verify` to compare assembled bytes
and both function offsets without ndisasm. Use `--check` to regenerate and
compare the assembly text with ndisasm. Both checks leave the include intact. The optional `--source ../kolibrios`
compares both imported modules byte-for-byte. To use a host compiler,
pass `--compiler /path/to/compiler` and optionally `--runner /path/to/runner`.
The compiler needs its Linux target library directory. Use
`generate-blocks.py --compiler /path/to/compiler --check` to check the
existing standalone block editor.

The compiler's `linux64so` output provides named System V AMD64 procedure
boundaries. The extractor takes the code from `SelectSpan` up to
`EndDocument`, excludes the loader and runtime, and rejects external
branches, nonlocal memory references and relocations. It uses ndisasm
(tested with 3.02) to generate `document-core.inc` and requires fasm2
to reproduce every byte. After assembling CEdit, `--image` verifies
the core and both calls from the desktop. The ordinary application build
uses the checked-in includes without a guest or disassembler.

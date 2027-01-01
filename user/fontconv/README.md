# Installed FontConv

`/PROGRAMS/FONTCONV.BIN` supports both original workflows.

* The 32-bit `programs/other/font_conv/fontconv.asm` takes no arguments.
  The installed tool follows its launch-directory convention. Place
  `char.txt` and `char2.txt` beside the executable to produce `char.mt`
  (2304 bytes) and `char2.mt` (2560 bytes). The installed tool validates
  both sheets before writing either. Each write replaces one file. An I/O
  failure during the second write cannot roll back the first. Batch errors
  return status 1.
* The 32-bit source tree also supplies `contrib/other/font_conv/convert.c`.
  This tool takes an input name, an output name and a width selector.
  Use `fontconv "my font.txt" out.mt -0` for 5×9 or `-1` for variable
  widths in a 7×9 cell. Status 1 indicates argument errors, 2 indicates
  file errors and 3 indicates malformed input.

The installed tool includes the unmodified copy of `convert.c` from
`user/font_conv/upstream/`. Its original main loop, row parser and
`do_symbol` pack every glyph in both workflows. The C adapter checks the
printable columns, trailing `I`, advance field and exact row count, accepts
LF or CRLF and allows the final newline to be absent. It stages the output
in memory and retains the installed tool's short usage line. The SDK
response file still builds the standalone CLI with libc, its original
diagnostics and its streaming output behavior.

The normal fasm2 build consumes the generated `core.inc`. Regenerate it
with LLVM 18 after changing the C source or adapter. Add `--check` to
verify the generated file without rewriting it.

```sh
python3 tools/gen-fontconv.py --clang clang-18
python3 tests/stage2-desktop/check-ktcc-fontconv.py --installed-only --bin-dir build/fasm2
```

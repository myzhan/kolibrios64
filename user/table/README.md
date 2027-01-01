# KolibriTable for KolibriOS64

The formula engine builds the C++ source from `programs/other/table` in
KolibriOS revision `8d5545ae78b17a01ba5580f8ea35e7a8e899e357`.
`upstream/parser.cpp` and `upstream/parser.h` retain their original bytes.
The generator converts only the staged parser source from CP1251 and CRLF
and applies `k64/parser.patch` with zero fuzz.

The original expression levels handle comparison, addition, subtraction,
multiplication, division, modulo, parentheses and primitive dispatch.
The parser also supplies the function table, arithmetic, comparisons,
logical functions, conditionals and list reductions. The patch selects
K64 replacements for MSVC inline assembly, token scanning, powers and
argument handling. It keeps the previous K64 precision for PI and returns
1 for OR with only the second argument true.

* `k64/abi.h` declares the SysV interface to the fasm2 entry and math helpers.
* `k64/func.h` adapts math and function pointer types. `k64/invariants.h`
  checks their signatures, reference boundaries and number parsing during compilation.
* `k64/evaluator.h` saves and restores the parser on recursive cell references.
  It retains case-insensitive names, scientific notation, right-associative
  powers, comma and semicolon argument separators and rectangular ranges.
  Range reductions use a bounded list even on a full 99 by 99 sheet.
* `formula.cpp`, `sheet-io.cpp` and `table.cpp` keep the K64 cell cache,
  formula translation, table and CSV formats, window and input handling.
  The original 32-bit GUI, heap and filesystem bindings are outside this port.

The application requests a 512 KiB demand-paged main stack for recursive
formula evaluation. Cells hold up to 255 text bytes. Dependency and
expression depth are limited to prevent runaway recursion.

Regenerate the fasm2 include from the repository root with LLVM 18,
Python 3 and patch. The second command verifies the checked-in output.

```sh
python3 tools/gen-table.py --clang clang-18
python3 tools/gen-table.py --clang clang-18 --check
```

The standard fasm2 build assembles `user/table/table.asm`. The desktop
regression in `tests/stage2-desktop/check-table.py` covers spreadsheet
editing, references, drag fill, column resizing and file round trips.

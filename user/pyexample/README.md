# Python static examples

`pyexample` runs the two sample programs from
[cmm_apps/experimental/python](https://git.kolibrios.org/KolibriOS/cmm_apps/src/commit/d8a5b5d16d0b94a5c8103af1b562bc676172b529/experimental/python).
It prints `Hello World!` and `123454`. Try `pyexample 255` for `FF`.
The input accepts unsigned decimal values up to 4294967295. Zero produces
an empty second line, as in the original script.

The upstream experiment supplies C-- runtime headers and two Python scripts.
`translate.py` lowers these scripts at build time. The native C-- port keeps
the type and operation codes from `static/head.h` and adapts the value,
list, indexing, truth and binary operations from `static/opcode.h`. It uses
checked indices in place of 32-bit pointers. Only the operations needed by
the examples are supported. The executable cannot load Python files.

To regenerate and check from the repository root, run

```sh
python3 -B user/pyexample/translate.py
python3 -B tools/cmm64.py user/pyexample/pyexample.cmm --emit asm -o user/pyexample/core.inc
python3 -B user/pyexample/check.py
```

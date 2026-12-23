# qs sorting library

Native x86-64 port of the KolibriOS `qs` quicksort library. `/LIB/QS.K64`
exports type-specific in-place sorting functions for signed and unsigned
integers, floating point values, and doubles. The `check.c` host test covers
all exports, sentinel bounds, repeated values, and NaN ordering.

Build with `build_fasm2.sh`. The `qs.bin` example loads the library and runs
the original demonstration.

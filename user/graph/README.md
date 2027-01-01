# GRAPH

The two installed programs have separate upstream sources.

* `/SYS/GRAPH` uses the C++ implementation from `programs/other/graph`.
  The fasm2 entry in `graph.asm` calls `graph_load` for the bounds and
  series, then `plot.inc` calls `graph_evaluate` once per sample column.
  The window, file I/O, axes and drawing remain in assembly.
* `/KOLIBRIOS/UTILS/GRAPH` uses the C branch in `tcc_current` with its
  own launcher, input, plotting and window code.

For the C++ build, `upstream` holds the original bytes. The generator
decodes temporary copies, extracts conversion and interpolation from
`func.cpp` and `hello.cpp`, and applies the patches in `k64`. The parser
records postfix operations once per file. K64 uses its own declarations
and x87 math functions. Run from the repository root with LLVM 18.

```sh
python3 -B tools/gen-graph-cpp.py --clang clang-18
python3 -B tools/gen-graph-cpp.py --clang clang-18 --check
```

The regular fasm2 build includes the generated `graph-cpp.inc`.

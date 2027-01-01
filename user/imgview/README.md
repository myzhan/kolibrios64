# ImageView 0.08

`/SYS/IMGVIEW` and `/PROGRAMS/IMGVIEW.BIN` start in `imgview.asm` and
call the C++ function `imgview_main`. The eight original files under
`upstream` come from `programs/other/outdated/imgview`. The generator
stages them in a temporary directory, extracts the original rendering,
scroll bars and format loaders, and applies the patches in `k64`.
The K64 C++ layer supplies the window event loop, long paths, directory
enumeration and heap storage. The PCX reader supports three-channel
input in addition to indexed images.

Rebuild from the repository root with LLVM 18. The regular fasm2
build includes the generated `core.inc`.

```sh
python3 -B user/imgview/generate.py --clang clang-18
python3 -B user/imgview/generate.py --clang clang-18 --check
```

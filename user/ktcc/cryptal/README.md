# KTCC libcryptal

The ten C files and local `memory.h` in `library/` come from
`programs/develop/ktcc/lib/libcryptal` in KolibriOS. Headers come from
`programs/develop/ktcc/libc.obj/include/cryptal`. The port fixes the DES
include guard, declares the existing `aes_decrypt_cbc` function and omits
five AES test declarations with no implementation in the library.
The 32-bit `WORD` and byte types are unchanged. Recompile callers against
the installed headers for the native 64-bit `size_t` ABI.

From the KTCC directory in the guest, link the example with

```
tcc cryptal/selftest.c -lcryptal -o /test.bin
```

`tools/gen-ktcc-cryptal.py` imports the upstream files, compiles the C
objects with KTCC and builds the indexed archive with tiny_libmaker.
Pass `--check` to compare generated files with the checked-in versions.
`tests/stage2-desktop/check-ktcc-cryptal.py` exercises the installed library
and a byte-for-byte guest rebuild. The sample checks functional compatibility
with known outputs and round trips for the original interfaces.

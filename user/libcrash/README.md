# libcrash

Native x86-64 K64LIB02 subset of the KolibriOS cryptographic library.
Exports are restricted to working CRC32, MD5 and SHA-256 streaming and
one-shot routines. Unsupported algorithms are deliberately omitted.

Generate with `python3 user/libcrash/generate.py`. Run the standard vectors
with `clang user/libcrash/library.c user/libcrash/check.c -o /tmp/libcrash-check && /tmp/libcrash-check`.

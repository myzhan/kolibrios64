# libcrash

`/LIB/LIBCRASH.K64` exports the native SysV AMD64 versions of the KolibriOS
CRC32, MD5, SHA-224 and SHA-256 functions. Look up functions by name.
The export table is a subset and ordinals differ from the 32-bit library.

For each prefix `crc32`, `md5`, `sha2_224`, `sha2_256` use
`_init(ctx)`, `_update(ctx, data, byte_count)`, `_finish(ctx)` or
`_oneshot(ctx, data, byte_count)`. The first 4, 16, 28 or 32 bytes of the
16-byte aligned 0x500-byte context hold the binary digest. CRC32 is big-endian.
The four earlier K64 `sha256_*` aliases are retained. Only the alias
`sha256_finish(ctx, output)` takes a separate 32-byte output buffer.

CRC32 and MD5 are for compatibility with existing checksum formats.
Use SHA-256 for new checksum data. SHA-1, SHA-384/512, SHA-3, MACs,
ciphers and generic dispatch are not yet exported.

From the repository root, regenerate assembly and test on the host with

```sh
python3 -B user/libcrash/generate.py
clang -Wall -Wextra -fsanitize=address,undefined user/libcrash/{library,check}.c -o /tmp/libcrash-check
/tmp/libcrash-check
```

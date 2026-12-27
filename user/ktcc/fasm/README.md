# KTCC startup objects

The default KTCC runtime initializes writable `char __path[4096]`,
`char __argv[4096]` and `int __argc`. As in the original KolibriOS CRT,
`__argv` holds parameter bytes. The separate vector supplied to `main`
starts with `__path`, points into the parsed buffer and ends in a null
pointer. Up to 128 arguments follow the path.

```sh
tcc -nostdlib /KOLIBRIOS/DEVELOP/TCC/LIB/CRT0.O app.c -lc -o app.bin
tcc -nostdlib /KOLIBRIOS/DEVELOP/TCC/LIB/TINY.O bare.c -o bare.bin
```

`CRT0.O` supplies `start` and `_start`, calls `main` and passes its return
value to `exit`. A freestanding link without libc or an application-defined
`exit` uses the native exit syscall. Normal links can also name `CRT0.O`.

`TINY.O` supplies the path and unparsed argument buffers. KTCC fills both
before transferring control to the application's `int start(char *raw)`,
`_start` or explicit `-e` entry. This replaces the 32-bit loader's writes
through the MENUET01 header. The two objects are alternatives.

The SDK keeps the default C entry in the separate `crtmain.o` member of
`libc.a`. A custom `TINY.O` entry can use `-nostdlib` and explicitly add
`-lc` for library functions without having to define `main`.

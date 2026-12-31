# TinyHashView

The SDK carries the original `programs/other/TinyHashView/thashview.c`
byte for byte, including the CP866 comments and CRLF endings. In the guest,
compile it with the installed libcryptal archive.

```text
tcc -o /hv.bin /kolibrios/develop/tcc/thashview/thashview.c -lcryptal
/hv.bin /example.asm
```

Launching `/hv.bin` without an argument opens the original file picker.
The clayer headers load PROC_LIB and BOXLIB at runtime. The original
program invokes `/SYS/@NOTIFY` for feedback. Use the title bar close button
to exit. The installed C port also accepts Escape.

The installed app at `/KOLIBRIOS/UTILS/THASHVIEW` copies its ASCII hex
strings as CP866 text because the original Paste command checks that
encoding tag. Both versions compare lowercase hex strings literally.
Use these checksums to compare file contents with a known value.

The SDK source retains the original allocation of `strlen(path)` bytes for
the filename before copying the NUL terminator. Its file-open probe also
keeps the stream open until exit. Use the installed port for routine use.

The QEMU test checks both programs against standard library results on a
binary file and transfers checksums between them in both directions.

```sh
python3 tests/stage2-desktop/check-ktcc-thashview.py --bin-dir build/fasm2 --require-upstream
```

Omit `--require-upstream` when the sibling KolibriOS source is unavailable.

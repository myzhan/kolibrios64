# BGITest

Run `bgitest` to inspect the Borland CHR files in `/SYS/FONTS`. The first
list switches to help after three seconds. Space cycles between the list,
help and a live sample. Help uses the system bitmap font if no CHR file loads.

| Sample keys | Action |
| --- | --- |
| F1–F11 | Select a loaded font in ID order, skipping missing or corrupt files |
| Left, Right | Rotate by five degrees |
| H, V | Cycle horizontal or vertical alignment |
| [, ] | Change horizontal scale |
| Z, A | Change vertical scale |
| B, I | Toggle bold or italic |
| R | Restore defaults and select the first loaded font |
| Esc | Close the viewer |

The port adapts Ivushkin Andrey's `programs/other/outdated/bgitest`. The CHR
reader checks the offset table and each stroke stream before assigning a
font ID. The final pen position advances to the next glyph. LIBGFX handles
stroke clipping in the client buffer.

After editing this application, run `python3 -B user/bgitest/generate.py --app-only`
to refresh its fasm2 include. After building, run
`python3 -B tests/stage2-desktop/check-bgitest.py` for host parser checks
and QEMU tests with and without the bundled CHR files.

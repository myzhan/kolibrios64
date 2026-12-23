# Native libGUI

`library.c` is the native x86-64 adaptation of the original KolibriOS libGUI.
It provides window and control allocation, geometry, control packing, text and
bitmap drawing, progress and scroll bars, mouse and keyboard dispatch, timers,
callbacks, and KSF font loading. The exported interface follows the SysV AMD64
ABI and keeps the original 42 symbol names. `LibGUIversion` returns `91025`.

`build_fasm2.sh` builds `/LIB/LIBGUI.K64` and `/PROGRAMS/LIBGUI_DEMO.BIN`.
The demo creates a window with a text label, button, and pulsing progress bar.
Run `python3 tests/stage2-libgui/check-libgui.py build/user-libgui/libgui.k64`
to validate the image header and export table.

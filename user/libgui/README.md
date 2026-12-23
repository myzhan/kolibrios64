# Native libGUI

`library.asm` is the x86-64 K64LIB02 compatibility image for the original KolibriOS libGUI export surface. It exposes the 42 names used by the original library, with `LibGUIversion` returning `91025`. Control geometry setters and getters follow the SysV AMD64 ABI and preserve the legacy packed header offsets. The remaining entry points are safe no-op compatibility shims until their window-server drawing and event-loop backends are migrated.

The build installs `/LIB/LIBGUI.K64`. Run `python3 tests/stage2-libgui/check-libgui.py build/user-libgui/libgui.k64` to validate the image header and export table.

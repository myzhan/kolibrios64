# CNC Control

Native x86-64 preview port of the original `programs/other/cnc_control`.
It reads NC files, renders the X/Y path, supports wheel zoom and left-drag
panning, restores the view, and exposes the original COM 12 and USB port menu.
The original source contains no machine protocol implementation, so Connect and
Run report preview-only status instead of pretending to drive hardware.

Build with `python3 -B user/cnc_control/generate.py` followed by the normal
fasm2 build. The sample file is installed at
`/KOLIBRIOS/UTILS/CNC_CONTROL/KOLIBRI.NC`.

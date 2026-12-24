# CNC Control

Native x86-64 port of the preview in `programs/other/cnc_control`.
The original prototype has no machine protocol. Connect and Run display
a preview-only message and never send commands to hardware.

Open the bundled sample with `cnc_control /k/utils/cnc_control/kolibri.nc`.
Its full path is `/KOLIBRIOS/UTILS/CNC_CONTROL/KOLIBRI.NC`.

- Press Ctrl+O to browse NC files, or enter a path and press Enter.
- Tab switches between path and command. Ctrl+A/C/X/V select all, copy,
  cut and paste single-line ASCII text.
- Drag the preview to pan, scroll to zoom and click the top-left button to fit.
- In the port menu, use Up/Down and Enter to select COM 12 or USB.
  Esc dismisses the menu without changing the port. Otherwise Esc exits.

After changing the C source or toolbar, run `python3 -B user/cnc_control/generate.py`
with Clang and Pillow installed. Run `python3 -B user/cnc_control/check.py` for
the assembly and asset checks. After the normal fasm2 build, run
`python3 -B tests/stage2-desktop/check-cnc-control.py --bin-dir build/fasm2`
for the QEMU interaction test.

; SYS_SYSTEM virtual keyboard operations. The panel stays visible while
; another window receives physical and virtual keys.
SYSTEM_INPUT_PANEL = 16
SYSTEM_INPUT_TAP = 17          ; RSI = raw Set 1 make, RDX modifier flags
PANEL_SHIFT = 1
PANEL_CTRL = 2
PANEL_ALT = 4
PANEL_CAPS = 8
PANEL_SCAN_ONLY = 16          ; send raw make/break with no translated text

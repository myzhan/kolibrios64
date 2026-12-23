; SYS_SYSTEM: RSI selects a setting, RDX=-1 reads or supplies a new value.
; For reads of POINTER_NUMPAD and POINTER_WRAP, RDX also returns the PID
; claiming the temporary service (zero if none). RAX is the saved setting.
; The serial setting reads 0=absent, 1=active, 2=probing, 3=not found.
SYSTEM_POINTER_CONFIG = 49
POINTER_SPEED = 0
POINTER_SENSITIVITY = 1
POINTER_DOUBLE_CLICK = 2
POINTER_NUMPAD = 3
POINTER_WRAP = 4
POINTER_SERIAL = 5
POINTER_PS2_LEGACY_WHEELS = 6
POINTER_SETTING_COUNT = 7

; SYS_SYSTEM: claim the temporary NumLock pointer service for this process.
; The claim is released automatically on exit.
SYSTEM_NUMPAD_POINTER = 98

; SYS_SYSTEM: claim the temporary Mad Mouse edge-jump service for this
; process. Existing MouseCfg settings take effect again when it exits.
SYSTEM_MAD_MOUSE = 106

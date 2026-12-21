; SYS_SYSTEM / SYSTEM_DOCK, RSI = read (0) or persist and apply (1).
; For operations 0 and 1, RDX points to the complete configuration.
; The control operations update the live settings without replacing pins.
SYSTEM_DOCK = 95
DOCK_MAGIC = 'KDK1'
DOCK_EDGE = 4
DOCK_FLAGS = 8
DOCK_COUNT = 12
DOCK_PINS = 16
DOCK_DISABLED = 0
DOCK_TOP = 1
DOCK_LEFT = 2
DOCK_BOTTOM = 3
DOCK_RIGHT = 4
DOCK_DEFAULT_EDGE = DOCK_LEFT
DOCK_FULL = 1
DOCK_ALWAYS = 2
; A stopped dock keeps its preferred edge in the same settings record.
DOCK_SAVED_EDGE_SHIFT = 8
DOCK_SAVED_EDGE_MASK = 7 shl DOCK_SAVED_EDGE_SHIFT
DOCK_CONTROL_EDGE = 2           ; RDX = preferred edge
DOCK_CONTROL_FULL = 3           ; toggle full-size mode
DOCK_CONTROL_START = 4
DOCK_CONTROL_STOP = 5
DOCK_PIN_ICON = 0
DOCK_PIN_SEPARATOR = 4         ; 1 draws a divider after this shortcut
DOCK_PIN_NAME = 8
DOCK_PIN_PATH = 40
DOCK_PIN_ARG = 168
DOCK_NAME_BYTES = 32
DOCK_TEXT_BYTES = 128
DOCK_PIN_BYTES = 296
DOCK_MAX_PINS = 16
DOCK_BYTES = DOCK_PINS + DOCK_PIN_BYTES * DOCK_MAX_PINS
DOCK_ICON_COUNT = 131

; The original read/write selectors keep their KDK1 layout. Wide callers
; also use the same edge, flags, count, icon, name and path offsets.
DOCK_READ_WIDE = 6
DOCK_WRITE_WIDE = 7
DOCK_WIDE_MAGIC = 'KDK2'
DOCK_WIDE_TEXT_BYTES = 4096
DOCK_WIDE_PIN_ARG = DOCK_PIN_PATH + DOCK_WIDE_TEXT_BYTES
DOCK_WIDE_PIN_BYTES = DOCK_WIDE_PIN_ARG + DOCK_WIDE_TEXT_BYTES
DOCK_WIDE_BYTES = DOCK_PINS + DOCK_WIDE_PIN_BYTES * DOCK_MAX_PINS

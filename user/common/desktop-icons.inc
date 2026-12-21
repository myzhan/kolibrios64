; SYS_SYSTEM, RSI=0 read, 1 persist/apply, 2 restore defaults and persist.
; RDX=full record address for 0/1. RAX=0 or negative status.
SYSTEM_DESKTOP_ICONS = 152
ICONS_LEGACY_MAGIC = 'KIC1'
ICONS_WIDE_MAGIC = 'KIC2'
ICONS_WIDE_SNAPSHOT = 8
ICONS_WIDE_SAVE_CHECKED = 9
ICONS_WIDE_RESET_CHECKED = 10
ICONS_RELOAD_INI = 11
if defined ICONS_USE_WIDE
        ICONS_MAGIC = ICONS_WIDE_MAGIC
        ICON_TEXT_BYTES = 4096
else
        ICONS_MAGIC = ICONS_LEGACY_MAGIC
        ICON_TEXT_BYTES = 128
end if
ICONS_COUNT = 4
ICONS_ITEMS = 8
ICONS_MAX = 64
ICON_X = 0             ; signed dword column, 0=left, -1=right
ICON_Y = 4             ; signed dword row, 0=top, -1=bottom
ICON_IMAGE = 8         ; dword index in the original 131-tile BGRA strip
ICON_RESERVED = 12     ; zero for grid placement, or signed offsets and 'PX'
ICON_DX = 12
ICON_DY = 13
ICON_OFFSET_TAG = 14
ICON_LABEL = 16        ; 1..11 printable ASCII bytes and NUL
ICON_PATH = 32         ; absolute native launch path
ICON_ARGUMENT = ICON_PATH+ICON_TEXT_BYTES    ; optional command line
ICON_LABEL_MAX = 11
ICON_COUNT = 131
ICONS_LEGACY_BYTES = ICONS_ITEMS+ICONS_MAX*288
ICON_BYTES = ICON_PATH+2*ICON_TEXT_BYTES
ICONS_BYTES = ICONS_ITEMS+ICONS_MAX*ICON_BYTES

; Revision-aware variants return the committed layout revision in R8.
; Supply that revision in R10 on save/reset. -12 leaves both copies intact.
ICONS_SNAPSHOT = 4
ICONS_SAVE_CHECKED = 5
ICONS_RESET_CHECKED = 6

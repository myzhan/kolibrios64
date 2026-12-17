; Per-process cache for the optional two-cell bitmap font. Callers include
; fileio.inc and reserve cjk16_storage inside their virtual data region.
TEXT_CJK16 = 1
include 'cjk16-range.inc'
macro cjk16_storage
        cjk16_state db ?
        align 16
        cjk16_data rb CJK16_BYTES
end macro

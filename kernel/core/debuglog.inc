include '../../user/common/debuglog.inc'

assert DEBUG_LOG_RECORDS <= DEBUG_FIFO_RECORDS
assert (DEBUG_FIFO_RECORDS and (DEBUG_FIFO_RECORDS - 1)) = 0

; Normal writers run on the BSP. Disable local interrupts until the
; complete source/byte pair has been published to both reader APIs.
macro debug_log_char value, source
        pushfq
        cli
        push    r10
        push    r11
        mov     r10, [debug_log_sequence]
        mov     r11d, r10d
        and     r11d, DEBUG_FIFO_RECORDS - 1
        mov     byte [debug_log_ring + r11 * 2], source
        mov     byte [debug_log_ring + r11 * 2 + 1], value
        inc     r10
        mov     [debug_log_sequence], r10
        pop     r11
        pop     r10
        popfq
end macro

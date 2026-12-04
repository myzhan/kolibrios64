include '../../user/common/debuglog.inc'

; A writer commits the sequence after storing a complete record. The
; kernel runs on one CPU, so IRQ exclusion also serializes other writers.
macro debug_log_char value, source
        pushfq
        cli
        push    r10
        push    r11
        mov     r10, [debug_log_sequence]
        mov     r11d, r10d
        and     r11d, DEBUG_LOG_RECORDS - 1
        mov     byte [debug_log_ring + r11 * 2], source
        mov     byte [debug_log_ring + r11 * 2 + 1], value
        inc     r10
        mov     [debug_log_sequence], r10
        pop     r11
        pop     r10
        popfq
end macro

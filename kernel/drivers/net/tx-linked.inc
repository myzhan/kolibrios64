; Myson and SiS use linked DMA descriptors with separate command layouts.
; A count distinguishes a full ring from an empty one when the cursors meet.
; Compare instead of masking: the original Myson list has six entries.
macro nic_tx_next cursor, slots
        local advanced
        inc     dword [cursor]
        cmp     dword [cursor],slots
        jb      advanced
        mov     dword [cursor],0
advanced:
end macro

; Publish only after the MAC owns the descriptor. Subsequent submissions
; must not extend the watchdog deadline of an older, stalled packet.
macro nic_tx_submit cursor, pending, slots, deadline, timeout
        local queued
        nic_tx_next cursor, slots
        inc     dword [pending]
        cmp     dword [pending],slots
        setae   byte [net_tx_busy]
        cmp     dword [pending],1
        jne     queued
        mov     rax,[irq_tick_count]
        add     rax,timeout
        mov     [deadline],rax
queued:
end macro

macro nic_tx_retire cursor, pending, slots, deadline, timeout
        nic_tx_next cursor, slots
        dec     dword [pending]
        mov     byte [net_tx_busy],0
        mov     rax,[irq_tick_count]
        add     rax,timeout
        mov     [deadline],rax
end macro

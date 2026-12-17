; Read one complete item at a known revision. RSI = index, RDX = buffer,
; R10 = capacity, R8 = expected revision. Return the READ result/type and R9 encoding.
clipboard_read_snapshot:
        mov     r9, -1
clipboard_read_snapshot_slice:
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        mov     eax, SYS_SYSTEM
        syscall
        ret

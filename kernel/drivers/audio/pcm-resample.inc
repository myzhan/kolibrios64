; Convert 48 kHz mono or stereo PCM to a stereo ring at 44.1 kHz.
; RBP = three dwords (phase, previous L, previous R), RSI = input,
; ECX = input bytes, R14D = channels, RDI = ring, EBX = write position,
; R12D accumulates the number of output bytes.
macro pcm_resample_44100 ring_mask
        local frame, phase, previous
        lea     r11d, [r14d * 2]
        mov     r10d, 147
frame:
        movsx   r8d, word [rsi]
        mov     r9d, r8d
        cmp     r14d, 1
        je      phase
        movsx   r9d, word [rsi + 2]
phase:
        add     dword [rbp], 147
        cmp     dword [rbp], 160
        jb      previous
        sub     dword [rbp], 160
        mov     eax, r8d
        sub     eax, [rbp + 4]
        imul    eax, [rbp]
        cdq
        idiv    r10d
        neg     eax
        add     eax, r8d
        mov     [rdi + rbx], ax
        mov     eax, r9d
        sub     eax, [rbp + 8]
        imul    eax, [rbp]
        cdq
        idiv    r10d
        neg     eax
        add     eax, r9d
        mov     [rdi + rbx + 2], ax
        add     ebx, 4
        and     ebx, ring_mask
        add     r12d, 4
previous:
        mov     [rbp + 4], r8d
        mov     [rbp + 8], r9d
        add     rsi, r11
        sub     ecx, r11d
        jnz     frame
end macro

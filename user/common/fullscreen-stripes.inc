; Generate full-width rows without keeping a second full BGRX frame.
; R14D/R15D are the image dimensions. render_row takes EBP = y, RDI =
; destination and preserves EBX, EBP and R12..R15.
include 'fullscreen-session.inc'

acquire_stripes:
        mov     esi, FULLSCREEN_ACQUIRE_NATIVE
        call    fullscreen
        test    eax, eax
        jz      stripes_size
        cmp     eax, -2
        jne     quit
acquire_legacy_stripes:
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax, eax
        jnz     quit
        mov     edx, 1024 or (768 shl 16)
stripes_size:
        movzx   r14d, dx
        mov     r15d, edx
        shr     r15d, 16
        ret

present_stripes:
        xor     ebp, ebp
.batch:
        mov     ebx, ebp
        lea     r12, [upload]
.row:
        mov     rdi, r12
        call    render_row
        lea     r12, [r12 + r14*4]
        inc     ebp
        cmp     ebp, r15d
        jae     .flush
        lea     rax, [r12 + r14*4]
        lea     rdx, [upload_end]
        cmp     rax, rdx
        jbe     .row
.flush:
        mov     esi, FULLSCREEN_UPLOAD
        lea     rdx, [upload]
        mov     r10d, ebx
        mov     r8d, ebp
        sub     r8d, ebx
        call    fullscreen
        test    eax, eax
        jnz     quit
        cmp     ebp, r15d
        jb      .batch
        mov     esi, FULLSCREEN_PRESENT
        xor     edx, edx
        call    fullscreen
        test    eax, eax
        jnz     quit
        ret

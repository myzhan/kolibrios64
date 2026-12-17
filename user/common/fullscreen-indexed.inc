include 'fullscreen-session.inc'

; Allocate the private image only after the kernel has reserved its buffer.
; On either allocation failure retry once at the fixed 1024x768 size.
acquire_lines:
        mov     esi, FULLSCREEN_ACQUIRE_NATIVE
        call    fullscreen
        test    eax, eax
        jz      .allocate
        cmp     eax, -2
        jne     quit
.fallback:
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax, eax
        jnz     quit
        mov     edx, 1024 or (768 shl 16)
.allocate:
        movzx   eax, dx
        shr     edx, 16
        mov     [frame_w], eax
        mov     [frame_h], edx
if defined BOTTOM_TANGENT
        inc     edx                     ; Web's lower tangent can land on row H.
end if
        imul    edx, eax
        mov     esi, edx
if defined FULLSCREEN_BGRX
        shl     esi, 2
else if defined HUE_INDICES
        shl     esi, 1
end if
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jns     .ready
        cmp     eax, -2
        jne     quit
        mov     eax, [frame_w]
        imul    eax, [frame_h]
        cmp     eax, 1024 * 768
        jbe     quit
        mov     esi, FULLSCREEN_RELEASE
        call    fullscreen
        jmp     .fallback
.ready:
        mov     [frame], rax
        ret

; Indexed applications provide 65536 BGRX scratch pixels. Keep each
; upload on a whole-row boundary, including the final partial batch.
present_lines:
        mov     r14, [frame]
        mov     eax, 65536
        xor     edx, edx
        div     dword [frame_w]
        mov     r15d, eax
        xor     ebp, ebp
.batch:
        mov     r8d, [frame_h]
        sub     r8d, ebp
        cmp     r8d, r15d
        cmova   r8d, r15d
        mov     ecx, [frame_w]
        imul    ecx, r8d
if defined FULLSCREEN_BGRX
        mov     rdx, r14
        lea     r14, [r14 + rcx*4]
else
        mov     rsi, r14
        lea     rdi, [upload]
.expand:
if defined HUE_INDICES
        movzx   eax, word [rsi]
        lea     rdx, [palette]
        mov     eax, [rdx + rax*4]
        add     rsi, 2
else
        movzx   eax, byte [rsi]
if defined GRAY_INDICES
        imul    eax, 0x010101
else
        neg     eax
end if
        inc     rsi
end if
        stosd
        dec     ecx
        jnz     .expand
        mov     r14, rsi
        lea     rdx, [upload]
end if
        mov     esi, FULLSCREEN_UPLOAD
        mov     r10d, ebp
        call    fullscreen
        test    eax, eax
        jnz     quit
        add     ebp, r8d
        cmp     ebp, [frame_h]
        jb      .batch
        xor     edx, edx
        mov     esi, FULLSCREEN_PRESENT
        call    fullscreen
        test    eax, eax
        jnz     quit
        ret

; LZW codes packed least-significant bit first across GIF sub-blocks.
GIF_DICT = 4096

macro gif_lzw_storage
gif_codes     rw GIF_DICT
gif_suffix    rb GIF_DICT
gif_chain     rb GIF_DICT
gif_bits      rd 1
gif_nbits     rd 1
gif_block     rd 1
gif_clear     rd 1
gif_stop      rd 1
gif_next_code rd 1
gif_width     rd 1
gif_initial   rd 1
gif_old       rd 1
gif_first     rb 1
end macro

gif_decode:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        call    png_file_byte
        cmp     eax, 2
        jb      .bad
        cmp     eax, 8
        ja      .bad
        mov     ecx, eax
        inc     eax
        mov     [gif_initial], eax
        mov     eax, 1
        shl     eax, cl
        mov     [gif_clear], eax
        inc     eax
        mov     [gif_stop], eax
        mov     dword [gif_block], 0
        mov     dword [gif_bits], 0
        mov     dword [gif_nbits], 0
if defined GIF_STILL_IMAGE
        mov     r12,[gif_indices]
else
        lea     r12, [gif_indices]
end if
        mov     eax, [gif_frame_w]
        imul    eax, [gif_frame_h]
        lea     r13, [r12 + rax]
        lea     r14, [gif_chain]
.reset:
        mov     eax, [gif_initial]
        mov     [gif_width], eax
        mov     eax, [gif_stop]
        inc     eax
        mov     [gif_next_code], eax
        mov     dword [gif_old], -1
.read:
        call    gif_code
        test    eax, eax
        js      .bad
        cmp     eax, [gif_clear]
        je      .reset
        cmp     eax, [gif_stop]
        je      .end
        mov     ebx, eax
        xor     r15d, r15d
        cmp     eax, [gif_next_code]
        ja      .bad
        jb      .unwind
        cmp     dword [gif_old], -1
        je      .bad
        mov     al, [gif_first]
        mov     [r14], al
        inc     r15d
        mov     eax, [gif_old]
.unwind:
        cmp     eax, [gif_clear]
        jb      .literal
        cmp     eax, [gif_stop]
        jbe     .bad
        cmp     r15d, GIF_DICT - 1
        jae     .bad
        lea     rdx, [gif_suffix]
        mov     cl, [rdx + rax]
        mov     [r14 + r15], cl
        inc     r15d
        lea     rdx, [gif_codes]
        movzx   edx, word [rdx + rax*2]
        cmp     edx, eax
        jae     .bad
        mov     eax, edx
        jmp     .unwind
.literal:
        mov     [gif_first], al
        mov     [r14 + r15], al
        inc     r15d
        lea     rax, [r12 + r15]
        cmp     rax, r13
        ja      .bad
.emit:
        dec     r15d
        movzx   eax, byte [r14 + r15]
        cmp     eax, [gif_active_size]
        jae     .bad
        mov     [r12], al
        inc     r12
        test    r15d, r15d
        jnz     .emit
        mov     eax, [gif_next_code]
        cmp     eax, GIF_DICT
        jae     .old
        mov     ecx, [gif_old]
        test    ecx, ecx
        js      .old
        lea     rdx, [gif_codes]
        mov     [rdx + rax*2], cx
        lea     rdx, [gif_suffix]
        mov     cl, [gif_first]
        mov     [rdx + rax], cl
        inc     eax
        mov     [gif_next_code], eax
        cmp     eax, GIF_DICT
        je      .old
        mov     ecx, [gif_width]
        mov     edx, 1
        shl     edx, cl
        cmp     eax, edx
        jne     .old
        inc     dword [gif_width]
.old:
        mov     [gif_old], ebx
        jmp     .read
.end:
        cmp     r12, r13
        jne     .bad
        mov     eax, [gif_block]
        call    gif_skip_bytes
        test    eax, eax
        jnz     .out
        call    gif_skip_blocks
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

gif_code:
        mov     eax, [gif_nbits]
        cmp     eax, [gif_width]
        jae     .extract
        cmp     dword [gif_block], 0
        jne     .byte
        call    png_file_byte
        test    eax, eax
        jle     gif_bad
        mov     [gif_block], eax
.byte:
        dec     dword [gif_block]
        call    png_file_byte
        test    eax, eax
        js      gif_bad
        mov     ecx, [gif_nbits]
        shl     eax, cl
        or      [gif_bits], eax
        add     dword [gif_nbits], 8
        jmp     gif_code
.extract:
        mov     ecx, [gif_width]
        mov     eax, [gif_bits]
        mov     edx, 1
        shl     edx, cl
        dec     edx
        and     eax, edx
        shr     dword [gif_bits], cl
        sub     [gif_nbits], ecx
        ret

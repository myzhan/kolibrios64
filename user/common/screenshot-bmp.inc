prepare_header:
        mov     eax, [shot_width]
        mov     dword [header_copy+18], eax
        mov     ecx, [shot_height]
        mov     dword [header_copy+22], ecx
        lea     eax, [rax+rax*2+3]
        and     eax, -4
        imul    eax, ecx
        mov     dword [header_copy+34], eax
        add     eax, 54
        mov     dword [header_copy+2], eax
        ret

save_pixels:
        mov     ebx, [shot_height]
.batch:
        mov     ecx, [batch_rows]
        cmp     ecx, ebx
        cmova   ecx, ebx
        sub     ebx, ecx
        mov     edi, ebx
        call    read_rows
        jne     .error
        lea     r12, [pixels]
        add     r12, rcx
        lea     rdi, [encoded]
        mov     r13d, [batch_count]
        mov     r14d, [shot_width]
        shl     r14d, 2
.row:
        sub     r12, r14
        mov     rsi, r12
        call    pack_row
        mov     ecx, [shot_width]
        and     ecx, 3                 ; (-3 * width) mod 4
        xor     eax, eax
        rep     stosb
        dec     r13d
        jnz     .row
        lea     rsi, [encoded]
        mov     rdx, rdi
        sub     rdx, rsi
        call    append
        test    eax, eax
        jnz     .out
        test    ebx, ebx
        jnz     .batch
.out:
        ret
.error:
        mov     eax, -9
        ret

image_header:
        db 'BM'
        dd 0, 0, 54
        dd 40, 0, 0
        dw 1, 24
        dd 0, 0, 0, 0, 0, 0
image_header_end:

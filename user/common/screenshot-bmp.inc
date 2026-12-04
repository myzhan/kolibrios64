save_pixels:
        mov     ebx, SCREEN_H - BATCH_ROWS
.batch:
        mov     edi, ebx
        call    read_rows
        cmp     eax, SCREEN_W * BATCH_ROWS * 4
        jne     .error
        lea     r12, [pixels + (BATCH_ROWS - 1) * SCREEN_W * 4]
        lea     rdi, [encoded]
        mov     r13d, BATCH_ROWS
.row:
        mov     rsi, r12
        call    pack_row
        sub     r12, SCREEN_W * 4
        dec     r13d
        jnz     .row
        lea     rsi, [encoded]
        mov     edx, ROW_BYTES * BATCH_ROWS
        call    append
        test    eax, eax
        jnz     .out
        sub     ebx, BATCH_ROWS
        jns     .batch
.out:
        ret
.error:
        mov     eax, -9
        ret

image_header:
        db 'BM'
        dd 54 + ROW_BYTES * SCREEN_H, 0, 54
        dd 40, SCREEN_W, SCREEN_H
        dw 1, 24
        dd 0, ROW_BYTES * SCREEN_H, 0, 0, 0, 0
image_header_end:

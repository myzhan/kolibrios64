system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

take_snapshot:
if SHOT_PNG = 0
        mov     dword [shot_origin],0
end if
        mov     edi, SYSTEM_SCREEN_CAPTURE
        call    system_call
        test    eax, eax
        jnz     .out
        mov     eax, edx
        movzx   edx, ax
        shr     eax, 16
        cmp     edx, DISPLAY_LOGICAL_MIN_WIDTH
        jb      .unsupported
        cmp     edx, DISPLAY_MAX_WIDTH
        ja      .unsupported
        cmp     eax, DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .unsupported
        cmp     eax, DISPLAY_MAX_HEIGHT
        ja      .unsupported
        mov     [shot_width], edx
        mov     [shot_height], eax
        mov     eax, SCREEN_READ_MAX_PIXELS
        xor     edx, edx
        div     dword [shot_width]
        mov     [batch_rows], eax
        xor     eax, eax
.out:
        ret
.unsupported:
        mov     edi, SYSTEM_SCREEN_DROP
        call    system_call
        mov     eax, -9
        ret

; EDI first row, ECX requested rows. A partial final batch is legal.
read_rows:
        mov     eax, [shot_height]
        sub     eax, edi
        cmp     ecx, eax
        cmova   ecx, eax
        mov     [batch_count], ecx
        mov     edx, edi
        shl     edx, 16
if SHOT_PNG = 0
        add     edx,[shot_origin]
end if
        lea     rsi, [pixels]
        mov     r10d, ecx
        shl     r10d, 16
        or      r10d, [shot_width]
        mov     edi, SYSTEM_SCREEN_CAPTURE_READ
        call    system_call
        mov     ecx, [batch_count]
        imul    ecx, [shot_width]
        shl     ecx, 2
        cmp     eax, ecx
        ret

; RSI points to a create-only destination. Publish after the last row.
write_snapshot:
        mov     edi, STREAM_BEGIN
        mov     edx, 1
        call    mutate
        test    eax, eax
        jnz     .out
        lea     rsi, [image_header]
        lea     rdi, [header_copy]
        mov     ecx, image_header_end - image_header
        rep     movsb
        call    prepare_header
        lea     rsi, [header_copy]
        mov     edx, image_header_end - image_header
        call    append
        test    eax, eax
        jnz     .cancel
        call    save_pixels
        test    eax, eax
        jnz     .cancel
        mov     edi, STREAM_COMMIT
        call    mutate
        test    eax, eax
        jnz     .cancel
.out:
        ret
.cancel:
        mov     ebx, eax
        mov     edi, STREAM_CANCEL
        call    mutate
        mov     eax, ebx
        ret

append:
        mov     edi, STREAM_APPEND
mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

; ESI points to packed BGRX, RDI to output. The format selects channel order.
pack_row:
        mov     ecx, [shot_width]
.pixel:
        lodsd
if SHOT_PNG
        rol     eax, 16
        stosb
        shr     eax, 24
        stosb
        mov     al, [rsi - 4]
        stosb
else
        stosw
        shr     eax, 16
        stosb
end if
        dec     ecx
        jnz     .pixel
        ret

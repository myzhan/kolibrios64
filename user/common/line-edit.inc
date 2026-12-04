; RDI writable buffer, R9D capacity, AL character, DL scancode.
; input_len, cursor, first_col and select_all belong to the application.
line_edit_key:
        mov     ecx, [cursor]
        cmp     dl, 0x47
        je      .home
        cmp     dl, 0x4f
        je      .end
        cmp     dl, 0x4b
        je      .left
        cmp     dl, 0x4d
        je      .right
        cmp     dl, 0x53
        je      .delete
        cmp     al, 8
        je      .change
        cmp     al, 32
        jb      .done
        cmp     al, 127
        jae     .done
.change:
        cmp     byte [select_all], 0
        je      .insert
        xor     ecx, ecx
        mov     [input_len], ecx
        mov     byte [rdi], 0
.insert:
        cmp     al, 8
        jne     .letter
        test    ecx, ecx
        jz      .position
        dec     ecx
.delete:
        cmp     ecx, [input_len]
        jae     .position
        add     rdi, rcx
        lea     rsi, [rdi+1]
        mov     r8d, ecx
        mov     ecx, [input_len]
        sub     ecx, r8d
        rep movsb
        dec     dword [input_len]
        mov     ecx, r8d
        jmp     .position
.letter:
        mov     edx, [input_len]
        cmp     edx, r9d
        jae     .done
        lea     rsi, [rdi+rdx]
        lea     rdi, [rsi+1]
        mov     r8d, ecx
        lea     ecx, [rdx+1]
        sub     ecx, r8d
        std
        rep movsb
        cld
        mov     [rdi], al
        inc     dword [input_len]
        lea     ecx, [r8+1]
        jmp     .position
.home:
        xor     ecx, ecx
        jmp     .position
.end:
        mov     ecx, [input_len]
        jmp     .position
.left:
        test    ecx, ecx
        jz      .position
        dec     ecx
        jmp     .position
.right:
        cmp     ecx, [input_len]
        jae     .position
        inc     ecx
.position:
        mov     [cursor], ecx
        mov     byte [select_all], 0
.done:
        ret

field_from_string:
        xor     ecx, ecx
.length:
        cmp     byte [rsi+rcx], 0
        je      .done
        inc     ecx
        jmp     .length
.done:
        mov     [input_len], ecx
        mov     [cursor], ecx
        mov     dword [first_col], 0
        mov     byte [select_all], 1
        ret

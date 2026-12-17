; RBP points to one encrypted member. Return 1 when a password is
; needed, -1 on failure or 0 on a header match. Still verify the full CRC.
zip_check_password:
        test    word [rbp+member_flags],not 0x080f and 0xffff
        jnz     zip_error
        cmp     word [rbp+member_method],0
        je      .supported
        cmp     word [rbp+member_method],8
        jne     zip_error
.supported:
        mov     eax,1
        cmp     qword [password],0
        je      .return
        call    zip_local
        test    eax,eax
        jnz     zip_error
        jmp     mini_cipher
.return:
        ret

zip_clear_keys:
        xor     eax,eax
        mov     [password],rax
        mov     [key0],eax
        mov     [key1],eax
        mov     [key2],eax
        ret

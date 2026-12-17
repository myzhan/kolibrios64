; Traditional PKZIP decryption, inverse of MiniZip's payload() and
; encryption_header(). Never publish plaintext before the full CRC check.
mini_cipher:
        cmp     qword [password],0
        je      zip_error
        cmp     dword [rbp+member_packed],12
        jb      zip_error
        mov     dword [key0],0x12345678
        mov     dword [key1],0x23456789
        mov     dword [key2],0x34567890
        mov     rsi,[password]
        lea     r8,[crc32_table]
.password:
        lodsb
        test    al,al
        jz      .header
        call    mini_key_step
        jmp     .password
.header:
        mov     esi,[stream_at]
        mov     edx,12
        lea     rdi,[zip_input]
        call    zip_read_at
        test    eax,eax
        jnz     zip_error
        call    mini_decrypt_buffer
        mov     al,byte [rbp+member_crc+3]
        test    byte [rbp+member_flags],8
        jz      .check
        mov     al,byte [rbp+member_dos+1]
.check:
        cmp     al,[zip_input+11]
        jne     zip_error
        add     dword [stream_at],12
        xor     eax,eax
        ret

; EDX input count. Keep inflate_source_byte's register contract.
mini_decrypt_buffer:
        push    r8
        push    r9
        push    r10
        lea     r8,[crc32_table]
        lea     r9,[zip_input]
        mov     r10d,edx
.byte:
        movzx   eax,word [key2]
        or      eax,2
        mov     edx,eax
        xor     edx,1
        imul    eax,edx
        shr     eax,8
        xor     al,[r9]
        mov     [r9],al
        call    mini_key_step
        inc     r9
        dec     r10d
        jnz     .byte
        pop     r10
        pop     r9
        pop     r8
        xor     eax,eax
        ret

; AL = plaintext, R8 = CRC32 table.
mini_key_step:
        mov     edx,[key0]
        xor     al,dl
        movzx   eax,al
        shr     edx,8
        xor     edx,[r8+rax*4]
        mov     [key0],edx
        movzx   eax,dl
        add     eax,[key1]
        imul    eax,eax,134775813
        inc     eax
        mov     [key1],eax
        shr     eax,24
        mov     edx,[key2]
        xor     al,dl
        shr     edx,8
        xor     edx,[r8+rax*4]
        mov     [key2],edx
        ret

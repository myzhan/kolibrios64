; GUI only. Ask once per operation. Before extracting a mixed selection,
; check every encrypted header so a missing password cannot cause the
; unencrypted prefix of the batch to be published. CRC is still mandatory
; for each member because a ZipCrypto header checks only one byte.
; Returns 1 to prompt, 0 to proceed, -1 on an invalid header or password.
unz_password_check:
        mov     r12d,[selection]
        cmp     byte [extract_all],0
        je      .selected
        xor     r12d,r12d
.next:
        cmp     r12d,[entry_count]
        jae     .ok
        mov     eax,r12d
        call    member_at
        cmp     dword [filter_count],0
        je      .check
        cmp     byte [rbp+member_selected],0
        je      .advance
        jmp     .check
.selected:
        mov     eax,r12d
        call    member_at
.check:
        test    byte [rbp+member_flags],1
        jz      .advance
        call    zip_check_password
        test    eax,eax
        jnz     .return
.advance:
        inc     r12d
        cmp     byte [extract_all],0
        jne     .next
.ok:
        xor     eax,eax
.return:
        ret

unz_clear_password:
        call    zip_clear_keys
        mov     [edit_length],eax
        lea     rdi,[edit_path]
        mov     ecx,PATH_BYTES
        rep     stosb
        ret

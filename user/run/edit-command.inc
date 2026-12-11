; The editor stores byte offsets at UTF-8 scalar boundaries.
edit_command:
        lea     rdi,[command]
        mov     r9d,MAX_COMMAND
        cmp     dl,0x4b
        je      .left
        cmp     dl,0x4d
        je      .right
        cmp     dl,0x0e
        je      .erase
        cmp     dl,0x53
        je      .erase
        cmp     al,32
        jb      .key
        cmp     al,127
        jae     .key
        cmp     byte [select_all],0
        jne     .typing
        cmp     [input_len],r9d
        jae     .key
.typing:
        mov     qword [error],0
.key:
        jmp     line_edit_key
.left:
        mov     ecx,[cursor]
        call    preceding_scalar
        jmp     .position
.right:
        mov     ecx,[cursor]
        call    following_scalar
.position:
        mov     [cursor],ecx
        mov     byte [select_all],0
        ret
.erase:
        cmp     byte [select_all],0
        je      .one
        cmp     dword [input_len],0
        je      .one
        mov     qword [error],0
        mov     byte [command],0
        mov     dword [input_len],0
        xor     ecx,ecx
        jmp     .position
.one:
        mov     ecx,[cursor]
        mov     r8d,ecx
        cmp     dl,0x53
        je      .delete
        call    preceding_scalar
        jmp     .remove
.delete:
        call    following_scalar
        xchg    ecx,r8d
.remove:
        mov     r9d,r8d
        sub     r9d,ecx
        jz      .position
        mov     qword [error],0
        lea     rsi,[rdi+r8]
        add     rdi,rcx
        mov     edx,ecx
        mov     ecx,[input_len]
        sub     ecx,r8d
        inc     ecx
        rep movsb
        sub     [input_len],r9d
        mov     ecx,edx
        jmp     .position

; RDI = command, ECX = current byte offset.
preceding_scalar:
        test    ecx,ecx
        jz      .done
        dec     ecx
        mov     al,[rdi+rcx]
        and     al,0xc0
        cmp     al,0x80
        je      preceding_scalar
.done:
        ret

following_scalar:
        cmp     ecx,[input_len]
        jae     .done
        inc     ecx
        mov     al,[rdi+rcx]
        and     al,0xc0
        cmp     al,0x80
        je      following_scalar
.done:
        ret

; Copy only complete glyphs into the line's display buffer.
command_view:
        lea     rdi,[command]
        mov     ecx,[cursor]
        xor     r8d,r8d
.back:
        test    ecx,ecx
        jz      .start
        cmp     r8d,FIELD_COLUMNS-1
        jae     .start
        call    preceding_scalar
        inc     r8d
        jmp     .back
.start:
        lea     rsi,[rdi+rcx]
        mov     edx,FIELD_COLUMNS
.forward:
        cmp     ecx,[input_len]
        je      .copy
        test    edx,edx
        jz      .copy
        call    following_scalar
        dec     edx
        jmp     .forward
.copy:
        add     rcx,rdi
        sub     rcx,rsi
        lea     rdi,[display_command]
        rep movsb
        mov     byte [rdi],0
        mov     eax,r8d
        ret

paste_command:
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jz      .done
        lea     esi,[rax-1]
        mov     r8,rdx
        lea     rdx,[paste_buffer]
        mov     r10d,CLIPBOARD_MAX_BYTES
        call    clipboard_read_snapshot
        test    rax,rax
        js      .bad
        jz      .done
        cmp     edx,CLIPBOARD_TEXT
        jne     .bad
        mov     r12d,eax
        lea     rsi,[paste_buffer]
        cmp     byte [rsi+r12-1],0
        jne     .validate
        dec     r12d
        jz      .done
.validate:
        mov     ecx,r12d
        call    utf8_validate
        test    eax,eax
        jnz     .bad
        lea     rsi,[paste_buffer]
        mov     ecx,r12d
.scan:
        lodsb
        cmp     al,9
        je      .next
        cmp     al,32
        jb      .bad
        cmp     al,127
        je      .bad
.next:
        loop    .scan
        lea     rdi,[command]
        mov     eax,[input_len]
        mov     edx,[cursor]
        cmp     byte [select_all],0
        je      .capacity
        xor     eax,eax
        xor     edx,edx
.capacity:
        lea     ecx,[rax+r12]
        cmp     ecx,MAX_COMMAND
        ja      .bad
        mov     [input_len],ecx
        lea     rsi,[rdi+rax]
        lea     rdi,[rsi+r12]
        mov     ecx,eax
        sub     ecx,edx
        inc     ecx
        std
        rep movsb
        cld
        inc     rdi
        sub     rdi,r12
        lea     rsi,[paste_buffer]
        mov     ecx,r12d
        rep movsb
        lea     rdi,[command]
        mov     ecx,[input_len]
        mov     byte [rdi+rcx],0
        mov     byte [select_all],0
        lea     eax,[rdx+r12]
        mov     [cursor],eax
        mov     qword [error],0
.done:
        ret
.bad:
        lea     rax,[paste_error]
        mov     [error],rax
        ret

cmd_alias:
        cmp     byte [rsi],0
        je      .list
        mov     r12,rsi
.separator:
        lodsb
        test    al,al
        jz      command_usage
        cmp     al,'='
        jne     .separator
        mov     byte [rsi-1],0
        call    trim_command_text
        test    ecx,ecx
        jz      command_usage
        cmp     ecx,ALIAS_FIELD_BYTES
        jae     command_usage
        mov     r14,rsi
        mov     rsi,r12
        call    trim_command_text
        test    ecx,ecx
        jz      command_usage
        cmp     ecx,ALIAS_FIELD_BYTES
        jae     command_usage
        mov     r13,rsi
        call    builtin_lookup
        test    rax,rax
        jnz     .taken
        mov     rsi,r13
        call    alias_lookup
        test    rax,rax
        jnz     .taken
        mov     eax,[alias_count]
        cmp     eax,ALIAS_LIMIT
        jae     .full
        imul    eax,ALIAS_ENTRY_BYTES
        lea     r15,[aliases]
        add     r15,rax
        mov     rdi,r15
        mov     rsi,r13
        call    copy_string
        lea     rdi,[r15+ALIAS_FIELD_BYTES]
        mov     rsi,r14
        call    copy_string
        inc     dword [alias_count]
        ret
.taken:
        lea     rsi,[alias_taken]
        jmp     write_z
.full:
        lea     rsi,[alias_full]
        jmp     write_z
.list:
        mov     ebx,[alias_count]
        lea     r14,[aliases]
.next:
        test    ebx,ebx
        jz      .done
        mov     rsi,r14
        call    write_z
        lea     rsi,[alias_equals]
        call    write_z
        lea     rsi,[r14+ALIAS_FIELD_BYTES]
        call    write_z
        call    newline
        add     r14,ALIAS_ENTRY_BYTES
        dec     ebx
        jmp     .next
.done:
        ret

; RSI points to the full command text. Return its matching entry or zero.
alias_lookup:
        mov     r8,rsi
        mov     ecx,[alias_count]
        lea     rax,[aliases]
.entry:
        test    ecx,ecx
        jz      .missing
        mov     rsi,r8
        mov     rdi,rax
.compare:
        mov     dl,[rsi]
        cmp     dl,[rdi]
        jne     .next
        inc     rsi
        inc     rdi
        test    dl,dl
        jnz     .compare
        ret
.next:
        add     rax,ALIAS_ENTRY_BYTES
        dec     ecx
        jmp     .entry
.missing:
        xor     eax,eax
        ret

; Trim spaces and tabs in place. RSI returns the start and ECX the length.
trim_command_text:
.left:
        cmp     byte [rsi],' '
        je      .skip
        cmp     byte [rsi],9
        jne     .scan
.skip:
        inc     rsi
        jmp     .left
.scan:
        xor     eax,eax
        xor     ecx,ecx
.byte:
        mov     dl,[rsi+rax]
        test    dl,dl
        jz      .end
        inc     eax
        cmp     dl,' '
        je      .byte
        cmp     dl,9
        je      .byte
        mov     ecx,eax
        jmp     .byte
.end:
        mov     byte [rsi+rcx],0
        ret

alias_cycle:
        lea     rsi,[alias_cycle_message]
        jmp     write_z

name_alias          db 'alias',0
alias_equals        db '=',0
alias_taken         db 'Alias name already in use.',10,0
alias_full          db 'Alias table is full.',10,0
alias_cycle_message db 'Alias expansion loop.',10,0

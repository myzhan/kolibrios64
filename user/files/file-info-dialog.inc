begin_file_info:
        mov     rdi,MUTATE_GET_BDFE or MUTATE_PATH_UTF8
        xor     r9d,r9d
        call    file_info_request
        test    rax,rax
        jnz     .failed
        mov     byte [file_info_open],1
        ret
.failed:
        lea     rax,[file_info_unavailable]
        mov     [message],rax
        ret

file_info_key:
        cmp     edx,1
        je      .close
        cmp     edx,1ch
        je      .save
        or      al,20h
        lea     rcx,[file_info_toggle_keys]
        mov     edx,FILE_INFO_READ_ONLY
.toggle:
        cmp     al,[rcx]
        je      .apply
        inc     rcx
        shl     edx,1
        cmp     edx,FILE_INFO_SYSTEM
        jbe     .toggle
        cmp     al,'a'
        jne     .done
        mov     edx,FILE_INFO_ARCHIVE
.apply:
        xor     dword [file_info+BDFE_ATTRIBUTES],edx
.done:
        ret
.save:
        ; Attribute-only edits must preserve timestamps at native precision.
        mov     rdi,MUTATE_SET_BDFE or MUTATE_PATH_UTF8
        mov     r9d,FILE_INFO_SET_ATTRIBUTES
        call    file_info_request
        test    rax,rax
        jz      .saved
        lea     rax,[text_operation_error]
        mov     [message],rax
        jmp     .close
.saved:
        call    reset_marks
        call    load_directory
.close:
        mov     byte [file_info_open],0
        ret

file_info_request:
        lea     rsi,[target]
        lea     rdx,[file_info]
        mov     r10d,BDFE_INFO_SIZE
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        mov     r8,[media_generation]
        mov     eax,SYS_MUTATE
        syscall
        ret

paint_file_info:
        push    r14
        push    r15
        mov     edi,12
        mov     esi,8
        mov     edx,COLOR_TITLE
        lea     rcx,[target]
        call    draw_text
        lea     r14,[file_info_attributes]
        mov     r15d,44
.attribute:
        mov     r12,[r14]
        mov     r13,[r14+8]
        test    r12,r12
        jz      .times
        mov     edi,12
        mov     esi,r15d
        mov     edx,COLOR_TEXT
        mov     rcx,r12
        call    draw_text
        test    dword [file_info+BDFE_ATTRIBUTES],r13d
        lea     rcx,[file_info_off]
        lea     rax,[file_info_on]
        cmovnz  rcx,rax
        mov     edi,152
        mov     esi,r15d
        mov     edx,COLOR_TITLE
        call    draw_text
        add     r14,16
        add     r15d,20
        jmp     .attribute
.times:
        lea     rax,[file_info+BDFE_CREATED]
        lea     rcx,[file_info_created]
        mov     esi,148
        mov     edi,1
        call    paint_file_time
        lea     rax,[file_info+BDFE_MODIFIED]
        lea     rcx,[file_info_modified]
        mov     esi,168
        mov     edi,1
        call    paint_file_time
        lea     rax,[file_info+BDFE_ACCESSED]
        lea     rcx,[file_info_accessed]
        mov     esi,188
        xor     edi,edi
        call    paint_file_time
        test    dword [file_info+BDFE_ATTRIBUTES],FILE_INFO_DIRECTORY
        jnz     .keys
        mov     edi,12
        mov     esi,208
        mov     edx,COLOR_TEXT
        lea     rcx,[file_info_size_label]
        call    draw_text
        mov     rax,qword [file_info+BDFE_SIZE]
        lea     rcx,[file_info_line+23]
        mov     byte [rcx],0
        mov     r8d,10
.size_digit:
        xor     edx,edx
        div     r8
        dec     rcx
        add     dl,'0'
        mov     [rcx],dl
        test    rax,rax
        jnz     .size_digit
        mov     edi,152
        mov     esi,208
        mov     edx,COLOR_MUTED
        call    draw_text
.keys:
        mov     edi,12
        mov     esi,283
        mov     edx,COLOR_MUTED
        lea     rcx,[file_info_keys]
        call    draw_text
        pop     r15
        pop     r14
        ret

; RAX points to BDFE time/date, RCX label, ESI coordinate, EDI displays the time.
paint_file_time:
        mov     r12,rax
        mov     r13d,esi
        mov     r15d,edi
        mov     edi,12
        mov     edx,COLOR_TEXT
        call    draw_text
        lea     rdi,[file_info_line]
        movzx   eax,word [r12+6]
        test    eax,eax
        jz      .missing
        mov     ecx,4
        call    file_info_decimal
        mov     al,'-'
        stosb
        movzx   eax,byte [r12+5]
        mov     ecx,2
        call    file_info_decimal
        mov     al,'-'
        stosb
        movzx   eax,byte [r12+4]
        mov     ecx,2
        call    file_info_decimal
        test    r15d,r15d
        jz      .terminate
        mov     al,' '
        stosb
        movzx   eax,byte [r12+2]
        mov     ecx,2
        call    file_info_decimal
        mov     al,':'
        stosb
        movzx   eax,byte [r12+1]
        mov     ecx,2
        call    file_info_decimal
        mov     al,':'
        stosb
        movzx   eax,byte [r12]
        mov     ecx,2
        call    file_info_decimal
.terminate:
        xor     eax,eax
        stosb
        lea     rcx,[file_info_line]
        jmp     .draw
.missing:
        lea     rcx,[file_info_unknown]
.draw:
        mov     edi,152
        mov     esi,r13d
        mov     edx,COLOR_MUTED
        jmp     draw_text

file_info_decimal:
        add     rdi,rcx
        mov     r8,rdi
        mov     r9d,10
.digit:
        xor     edx,edx
        div     r9d
        add     dl,'0'
        dec     r8
        mov     [r8],dl
        loop    .digit
        ret

file_info_toggle_keys db 'rhs'
file_info_attributes:
        dq file_info_ro,FILE_INFO_READ_ONLY
        dq file_info_hidden,FILE_INFO_HIDDEN
        dq file_info_system,FILE_INFO_SYSTEM
        dq file_info_archive,FILE_INFO_ARCHIVE
        dq 0,0
file_info_ro db 'R  Read-only',0
file_info_hidden db 'H  Hidden',0
file_info_system db 'S  System',0
file_info_archive db 'A  Archive',0
file_info_created db 'Created',0
file_info_modified db 'Modified',0
file_info_accessed db 'Accessed',0
file_info_size_label db 'Size (bytes)',0
file_info_on db 'On',0
file_info_off db 'Off',0
file_info_unknown db '-',0
file_info_keys db 'R / H / S / A Toggle    ENTER Save    ESC Cancel',0
file_info_unavailable db 'File information unavailable.',0

cmd_ls:
        mov     dword [list_column],0
        mov     dword [list_stride],0
        call    next_arg
        test    rax,rax
        jz      .cwd
        cmp     word [rax],'-1'
        jne     .path
        cmp     byte [rax+2],0
        jne     .path
        mov     dword [list_stride],CONSOLE_TEXT_COLUMNS
        call    next_arg
        test    rax,rax
        jz      .cwd
.path:
        mov     rsi,rax
        lea     rdi,[first_path]
        call    canonical_path
        jc      command_usage
        jmp     .open
.cwd:
        lea     rsi,[current_path]
        lea     rdi,[first_path]
        call    copy_string
.open:
        call    open_listing
        js      file_error
        cmp     dword [list_stride],0
        jne     .print

; Measure columns first, then reopen so no directory-wide buffer is needed.
.measure:
        call    read_listing
        js      close_with_error
        jz      .rewind
        call    listing_name
        add     ecx,2
        cmp     ecx,[list_stride]
        cmovb   ecx,[list_stride]
        mov     [list_stride],ecx
        jmp     .measure
.rewind:
        call    close_file
        call    open_listing
        js      file_error
.print:
        call    read_listing
        js      close_with_error
        jz      .finish
        call    listing_name
        mov     r14d,ecx
        cmp     dword [list_column],0
        je      .write
        mov     eax,[list_column]
        add     eax,r14d
        cmp     eax,CONSOLE_TEXT_COLUMNS
        jbe     .pad
        call    newline
        mov     dword [list_column],0
        jmp     .line_name
.pad:
        mov     edx,[list_stride]
        sub     edx,r15d
        lea     rsi,[listing_spaces]
        add     [list_column],edx
        call    write_bytes
.line_name:
        lea     rsi,[line]
.write:
        call    write_z
        add     [list_column],r14d
        mov     r15d,r14d
        mov     eax,[list_column]
        add     eax,[list_stride]
        sub     eax,r14d
        cmp     eax,CONSOLE_TEXT_COLUMNS
        jb      .print
        call    newline
        mov     dword [list_column],0
        jmp     .print
.finish:
        call    close_file
        cmp     dword [list_column],0
        jne     newline
        ret

open_listing:
        lea     rdi,[first_path]
        call    open_file
        mov     r13d,eax
        ret

read_listing:
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     esi,r13d
        lea     rdx,[data]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        ret

; Return the name with directory marker in RSI and its display width in ECX.
listing_name:
        lea     rsi,[data+UTF8_DIRENT_NAME]
        lea     rdi,[line]
        cmp     byte [rsi],0
        je      .alias
        call    copy_string
        dec     rdi
        jmp     .suffix
.alias:
        lea     rsi,[data+16]
        mov     ecx,8
.base:
        lodsb
        cmp     al,' '
        je      .pad
        stosb
.pad:
        loop    .base
        cmp     byte [rsi],' '
        je      .suffix
        mov     al,'.'
        stosb
        mov     ecx,3
.ext:
        lodsb
        cmp     al,' '
        je      .suffix
        stosb
        loop    .ext
.suffix:
        test    byte [data],DIR_ATTRIBUTE
        jz      .length
        mov     al,'/'
        stosb
.length:
        mov     byte [rdi],0
        lea     rsi,[line]
        push    rsi
        xor     ecx,ecx
.next:
        lodsb
        test    al,al
        jz      .out
        and     al,0xc0
        cmp     al,0x80
        je      .next
        inc     ecx
        jmp     .next
.out:
        pop     rsi
        ret

listing_spaces db CONSOLE_TEXT_COLUMNS dup ' '

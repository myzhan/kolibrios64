; Original command-line operations use the native shell's console channel.
virtdisk_cli:
        mov     ax,[r12]
        cmp     byte [r12+2],0
        je      .command
        cmp     byte [r12+2],' '
        jne     .usage
.command:
        add     r12,2
        call    cli_skip_spaces
        cmp     ax,'-a'
        je      .mount
        cmp     ax,'-l'
        je      .list
        cmp     ax,'-d'
        je      .detach
        cmp     ax,'-i'
        je      .info
        jmp     .usage
.list:
        cmp     byte [r12],0
        jne     .usage
        mov     esi,VIRTDISK_LIST
        call    request
        mov     r13d,eax
        test    eax,eax
        jz      .none
        xor     r12d,r12d
.list_entry:
        bt      r13d,r12d
        jnc     .advance
        call    cli_info
.advance:
        inc     r12d
        cmp     r12d,4
        jb      .list_entry
        jmp     .success
.none:
        lea     rsi,[cli_empty]
        call    cli_puts
        jmp     .success
.info:
        call    cli_id
        jc      .usage
        mov     r12d,edx
        mov     [selected],edx
        call    cli_info
        cmp     eax,0
        jl      .error
        jmp     .success
.detach:
        call    cli_id
        jc      .usage
        mov     esi,VIRTDISK_DETACH
        call    request
        test    rax,rax
        js      .error
        lea     rsi,[cli_removed]
        call    cli_puts
        jmp     .success
.mount:
        lea     rdi,[address]
        xor     ecx,ecx
        mov     r13b,' '
        cmp     byte [r12],'"'
        jne     .path
        mov     r13b,'"'
        inc     r12
.path:
        mov     al,[r12]
        cmp     al,r13b
        je      .path_end
        test    al,al
        jz      .end_or_quote
        cmp     ecx,127
        jae     .usage
        stosb
        inc     ecx
        inc     r12
        jmp     .path
.end_or_quote:
        cmp     r13b,'"'
        je      .usage
        jmp     .path_done
.path_end:
        inc     r12
        cmp     r13b,'"'
        jne     .path_done
        cmp     byte [r12],0
        je      .path_done
        cmp     byte [r12],' '
        jne     .usage
.path_done:
        test    ecx,ecx
        jz      .usage
        mov     byte [rdi],0
        mov     r14d,1                  ; original CLI defaults to RW
.option:
        call    cli_skip_spaces
        cmp     byte [r12],0
        je      .attach
        cmp     byte [r12+2],' '
        jne     .usage
        mov     ax,[r12]
        add     r12,2
        call    cli_skip_spaces
        cmp     ax,'-f'
        je      .flags
        cmp     ax,'-s'
        je      .sector
        cmp     ax,'-t'
        je      .type
        jmp     .usage
.flags:
        mov     ax,[r12]
        or      ax,2020h
        and     r14d,not 1
        cmp     ax,'ro'
        je      .flag_end
        cmp     ax,'rw'
        jne     .usage
        inc     r14d
.flag_end:
        add     r12,2
        jmp     .delimiter
.sector:
        mov     eax,dword [r12]
        mov     edx,eax
        and     edx,0ffffffh
        cmp     edx,'512'
        jne     .optical
        and     r14d,not 2
        add     r12,3
        jmp     .delimiter
.optical:
        cmp     eax,'2048'
        jne     .usage
        or      r14d,2
        add     r12,4
        jmp     .delimiter
.type:
        mov     eax,dword [r12]
        or      eax,202020h
        and     eax,0ffffffh
        cmp     eax,'raw'
        jne     .usage
        add     r12,3
.delimiter:
        cmp     byte [r12],0
        je      .attach
        cmp     byte [r12],' '
        je      .option
        jmp     .usage
.attach:
        mov     esi,VIRTDISK_ATTACH
        lea     rdx,[address]
        mov     r10d,r14d
        call    request
        test    rax,rax
        js      .error
        mov     r12d,eax
        mov     [selected],eax
        call    cli_info
.success:
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .panel
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
.usage:
        lea     rsi,[cli_help]
        jmp     .report
.error:
        lea     rsi,[cli_error]
.report:
        call    cli_puts
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .panel_error
        mov     edi,1
        mov     eax,SYS_EXIT
        syscall
.panel_error:
        lea     rax,[operation_failed]
        mov     [status],rax
.panel:
        set_native_caption caption
        jmp     entry.paint

cli_skip_spaces:
        cmp     byte [r12],' '
        jne     .done
        inc     r12
        jmp     cli_skip_spaces
.done:
        ret

; R12 points to a single image digit. EDX = ID, CF on invalid.
cli_id:
        movzx   edx,byte [r12]
        sub     edx,'0'
        cmp     edx,3
        ja      .bad
        inc     r12
        call    cli_skip_spaces
        cmp     byte [r12],0
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

cli_info:
        mov     esi,VIRTDISK_INFO
        mov     edx,r12d
        call    request
        test    rax,rax
        js      .out
        mov     ebx,edx
        mov     dword [label_buffer],'/vd0'
        mov     ecx,r12d
        add     byte [label_buffer+3],cl
        mov     word [label_buffer+4],'/ '
        lea     rsi,[label_buffer]
        call    cli_puts
        lea     rsi,[cli_ro]
        test    ebx,ebx
        jz      .access
        lea     rsi,[cli_rw]
.access:
        call    cli_puts
        mov     esi,VIRTDISK_PATH
        mov     edx,r12d
        lea     r10,[path]
        call    request
        lea     rsi,[path]
        call    cli_puts
        lea     rsi,[cli_newline]
        call    cli_puts
        xor     eax,eax
.out:
        ret

cli_puts:
        xor     edx,edx
.length:
        cmp     byte [rsi+rdx],0
        je      .write
        inc     edx
        jmp     .length
.write:
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        ret

cli_help db 'virtdisk -l | -i ID | -d ID | -a PATH [-s 512|2048] [-t RAW] [-f ro|rw]',13,10,0
cli_error db 'Disk image operation failed.',13,10,0
cli_removed db 'Image detached.',13,10,0
cli_empty db 'No attached disk images.',13,10,0
cli_ro db 'RO ',0
cli_rw db 'RW ',0
cli_newline db 13,10,0

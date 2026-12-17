; programs/other/outdated/cmd/cmd.asm (Chemist).
; Keep CMD's grammar separate from the standard Shell command line.
virtual at aliases+ALIAS_LIMIT*ALIAS_ENTRY_BYTES
classic_stop rb 1
classic_child rb 1
end virtual

classic_terminal:
        lea     rdi,[command]
        lea     rsi,[classic_prefix]
        mov     ecx,classic_prefix.end-classic_prefix
        rep movsb
        mov     rsi,r12
        mov     ecx,PROCESS_ARGUMENT_BYTES-(classic_prefix.end-classic_prefix)
.copy:
        lodsb
        stosb
        test    al,al
        jz      .start
        loop    .copy
        mov     edi,1
        jmp     shell_exit
.start:
        lea     rsi,[terminal_path]
        lea     rdx,[command]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        xor     edi,edi
        test    rax,rax
        sets    dil
        jmp     shell_exit

classic_line:
        lea     rsi,[command]
.skip:
        cmp     byte [rsi],' '
        je      .space
        cmp     byte [rsi],9
        jne     .first
.space:
        inc     rsi
        jmp     .skip
.first:
        cmp     byte [rsi],'/'
        je      classic_script
        mov     byte [classic_child],0
        cmp     byte [rsi],'.'
        jne     .name
        inc     rsi
        mov     byte [classic_child],1
.name:
        mov     rdi,rsi
.scan:
        mov     al,[rdi]
        cmp     al,' '
        jbe     .split
        cmp     al,'&'
        je      .args
        cmp     al,'A'
        jb      .advance
        cmp     al,'Z'
        ja      .advance
        or      byte [rdi],32
.advance:
        inc     rdi
        jmp     .scan
.args:
        mov     byte [rdi],' '
        mov     byte [classic_child],1
.split:
        call    next_arg
        test    rax,rax
        jz      .done
        mov     r13,rax
        mov     r12,rsi
        cmp     byte [classic_child],0
        jne     .external
        lea     r15,[classic_table]
.find:
        mov     rdi,[r15]
        test    rdi,rdi
        jz      .external
        mov     rsi,r13
.compare:
        lodsb
        scasb
        jne     .next
        test    al,al
        jnz     .compare
        mov     rsi,r12
        jmp     qword [r15+8]
.next:
        add     r15,16
        jmp     .find
.external:
        jmp     run_named_command
.done:
        ret

; Probe only the fixed header plus the optional CMD client signature.
; The native loader validates the actual executable when it is started.
classic_launch:
        lea     rdi,[first_path]
        call    open_file
        js      file_error
        mov     r13d,eax
        mov     edi,eax
        lea     rsi,[data]
        mov     edx,32
        mov     eax,SYS_READ
        syscall
        mov     r15,rax
        call    close_file
        mov     rdx,r12
        lea     rsi,[first_path]
        cmp     r15,32
        jne     shell_start_background
        cmp     dword [data+8],24
        jne     shell_start_background
        mov     rax,'CMDIPC64'
        cmp     qword [data+24],rax
        jne     shell_start_background
.launch:
        mov     rdx,r12
        mov     edi,PROC_SPAWN_FOREGROUND
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      file_error
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     file_error
.done:
        ret

classic_script:
        cmp     dword [active_scripts],0
        jne     .nested
        lea     rdi,[first_path]
        mov     ecx,PATH_MAX-5
.copy:
        lodsb
        test    al,al
        jz      .suffix
        stosb
        loop    .copy
        jmp     command_usage
.suffix:
        mov     eax,'.cmd'
        stosd
        mov     byte [rdi],0
        lea     rsi,[first_path]
        call    try_script
        jnc     file_error
        ret
.nested:
        lea     rsi,[classic_nested]
        jmp     write_z

classic_end:
        mov     byte [classic_stop],1
        ret
classic_pause:
        lea     rsi,[classic_press]
        call    write_z
        mov     edi,CONSOLE_READ
        lea     rsi,[input_byte]
        mov     edx,1
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        cmp     rax,1
        jne     disconnected
        cmp     byte [input_byte],27
        jne     newline
        call    classic_end
        jmp     newline
classic_echo:
        call    write_z
        jmp     newline
classic_help:
        lea     rsi,[classic_usage]
        jmp     write_z
classic_ver:
        lea     rsi,[classic_version]
        jmp     write_z
classic_cp:
        mov     ebx,4                    ; copy without replacing an existing file
        jmp     classic_pair
classic_rn:
        mov     ebx,3                    ; rename without replacing an existing file
classic_pair:
        mov     rdi,rsi
.find:
        cmp     byte [rdi],0
        je      command_usage
        cmp     byte [rdi],'+'
        je      .split
        inc     rdi
        jmp     .find
.split:
        mov     byte [rdi],' '
        jmp     cmd_mutate

classic_ls:
        cmp     byte [rsi],0
        jz      cmd_ls
        call    first_argument
        jc      command_usage
        lea     rdi,[first_path]
        lea     rsi,[file_info]
        mov     eax,SYS_STAT
        syscall
        test    rax,rax
        jnz     file_error
        test    byte [file_info+8],DIR_ATTRIBUTE
        jnz     .directory
        lea     rsi,[first_path]
        call    write_z
        jmp     newline
.directory:
        mov     dword [list_column],0
        mov     dword [list_stride],0
        jmp     cmd_ls.open

classic_delete_file:
        call    first_argument
        jc      command_usage
        cmp     byte [r12],0
        jne     command_usage
        mov     edi,2
        lea     rsi,[first_path]
        jmp     apply_mutation

classic_kill:
        ; CMD accepts one numeric process identifier, never a wildcard.
        cmp     byte [rsi],'0'
        jb      command_usage
        cmp     byte [rsi],'9'
        ja      command_usage
        jmp     cmd_kill

classic_table:
        dq name_help,classic_help, name_ver,classic_ver
        dq name_exit,cmd_exit, name_ls,classic_ls
        dq name_cp,classic_cp, classic_rename,classic_rn
        dq name_ps,cmd_ps, name_kill,classic_kill
        dq classic_clear,cmd_clear, classic_delete,classic_delete_file
        dq name_shutdown,cmd_shutdown, classic_wait,classic_pause
        dq name_echo,classic_echo, classic_ends,classic_end
        dq 0,0
classic_rename db 'rn',0
classic_clear db 'cls',0
classic_delete db 'del',0
classic_wait db 'pause',0
classic_ends db 'ends',0
classic_auto db '/AUTOEXEC.CMD',0
classic_prefix db '--exec+ /PROGRAMS/CMD.BIN '
.end:
classic_prompt db 'CMD>>',0
classic_press db 'Press any key to continue (ESC - Cancel)...',0
classic_nested db 'Cannot start another CMD script from a script.',10,0
classic_version db 'Command Line Interpreter version 0.26',10,0
classic_usage db 'CMD - Command line interpreter version 0.26',10
        db 'Copyleft Chemist - dmitry_gt@tut.by',10
        db 'HELP  VER  CLS  EXIT  SHUTDOWN  PS  KILL pid',10
        db 'LS  DEL file  CP source+copy  RN old+new',10
        db 'ECHO text  PAUSE  ENDS  /script  .program  program&parameters',10,0

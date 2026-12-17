load_profile:
        lea     rsi,[local_profile]
        call    try_script
        jc      .done
        lea     rsi,[root_local_profile]
        call    try_script
        jc      .done
        lea     rsi,[system_profile]
        call    try_script
        jc      .done
        lea     rsi,[root_system_profile]
        jmp     try_script
.done:
        ret

local_profile       db '/k/PROGRAMS/.shell',0
root_local_profile  db '/PROGRAMS/.shell',0
system_profile      db '/k/SETTINGS/.shell',0
root_system_profile db '/SETTINGS/.shell',0

; A bare command resolves in the current directory, then the system directory.
; An explicit path has no directory fallback.
run_named_command:
        mov     rsi,r13
        lea     rdi,[first_path]
        call    canonical_path
        jc      .unknown
        call    .exists
        jnc     .run
        mov     rsi,r13
        xor     ecx,ecx
.bare:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .system
        cmp     al,'/'
        je      .unknown
        cmp     al,':'
        je      .unknown
        inc     ecx
        cmp     ecx,PATH_MAX-5
        jae     .unknown
        jmp     .bare
.system:
        lea     rdi,[first_path]
        mov     eax,'/sys'
        stosd
        mov     al,'/'
        stosb
        call    copy_string
        call    .exists
        jnc     .run
        mov     rsi,r13
        xor     ecx,ecx
.program_name:
        cmp     byte [rsi+rcx],0
        je      .programs
        inc     ecx
        cmp     ecx,PATH_MAX-12
        jae     .unknown
        jmp     .program_name
.programs:
        lea     rdi,[first_path]
        mov     rax,'/k/PROGR'
        stosq
        mov     eax,'AMS/'
        stosd
        call    copy_string
        call    .exists
        jnc     .run
        mov     rsi,r13
        lea     rdi,[first_path]
        mov     rax,'/PROGRAM'
        stosq
        mov     ax,'S/'
        stosw
        call    copy_string
        call    .exists
if defined CLASSIC_CMD
        jnc     .run
        lea     rdi,[first_path]
        add     rdi,10
        mov     rsi,r13
        call    copy_string
        lea     rax,[first_path+PATH_MAX-4]
        cmp     rdi,rax
        ja      .unknown
        mov     dword [rdi-1],'.bin'
        mov     byte [rdi+3],0
        call    .exists
end if
        jc      .unknown
.run:
if defined CLASSIC_CMD
        jmp     classic_launch
else
        lea     rsi,[first_path]
        call    try_script
        jc      .done
end if
        lea     rsi,[first_path]
        mov     rdx,r12
        jmp     shell_start_background
.unknown:
        lea     rsi,[unknown]
        jmp     write_z
.done:
        ret
.exists:
        lea     rdi,[first_path]
        lea     rsi,[file_info]
        mov     eax,SYS_STAT
        syscall
        test    rax,rax
        jnz     .no
        test    byte [file_info+8],DIR_ATTRIBUTE
        jnz     .no
        clc
        ret
.no:
        stc
        ret

; RSI = candidate path. Carry means a #SHS file was handled. A probe
; frame is available even at the nesting limit so native apps still run.
try_script:
        push    rbp
        push    rbx
        push    r12
        mov     rdi,rsi
        call    open_file
        js      .not_script
        imul    ecx,[active_scripts],SCRIPT_FRAME_BYTES
        lea     rbp,[script_frames]
        add     rbp,rcx
        mov     [rbp+script_fd],eax
        mov     dword [rbp+script_offset],0
        mov     dword [rbp+script_limit],0
if defined CLASSIC_CMD
        mov     byte [classic_stop],0
        jmp     .begin
end if
        call    script_byte
        cmp     eax,0xef
        jne     .signature
        call    script_byte
        cmp     eax,0xbb
        jne     .wrong_header
        call    script_byte
        cmp     eax,0xbf
        jne     .wrong_header
        call    script_byte
.signature:
        mov     ebx,'#SHS'
.magic:
        movzx   ecx,bl
        cmp     eax,ecx
        jne     .wrong_header
        shr     ebx,8
        call    script_byte
        test    ebx,ebx
        jnz     .magic
.header_done:
        cmp     eax,-1
        je      .handled
        cmp     eax,10
        je      .begin
        cmp     eax,13
        je      .begin
        cmp     eax,32
        je      .header_space
        cmp     eax,9
        jne     .invalid_header
.header_space:
        call    script_byte
        jmp     .header_done
.begin:
        cmp     dword [active_scripts],SCRIPT_DEPTH
        jae     .nesting
        inc     dword [active_scripts]
.line:
        lea     r12,[command]
.next_byte:
        call    script_byte
        cmp     eax,-1
        je      .at_eof
        test    eax,eax
        js      .invalid_line
        cmp     al,10
        je      .dispatch
        cmp     al,13
        je      .dispatch
        cmp     al,9
        je      .store
        cmp     al,32
        jb      .invalid_line
        cmp     al,127
        je      .invalid_line
.store:
        lea     rdx,[command+COMMAND_MAX]
        cmp     r12,rdx
        jae     .invalid_line
        mov     [r12],al
        inc     r12
        jmp     .next_byte
.at_eof:
        call    .execute
        jc      .invalid_line
        dec     dword [active_scripts]
        jmp     .handled
.dispatch:
        call    .execute
        jc      .invalid_line
if defined CLASSIC_CMD
        cmp     byte [classic_stop],0
        je      .line
        dec     dword [active_scripts]
        jmp     .handled
else
        jmp     .line
end if
.execute:
        mov     byte [r12],0
        lea     rsi,[command]
        mov     rcx,r12
        sub     rcx,rsi
        call    utf8_validate
        test    eax,eax
        jnz     .invalid_eof
        call    execute_line
        clc
        ret
.invalid_eof:
        stc
        ret
.invalid_line:
        dec     dword [active_scripts]
        lea     rsi,[script_line_error]
        jmp     .report
.nesting:
        lea     rsi,[script_nesting_error]
        jmp     .report
.invalid_header:
        lea     rsi,[script_header_error]
.report:
        call    write_z
.handled:
        call    close_script
        stc
        jmp     .out
.wrong_header:
        call    close_script
.not_script:
        clc
.out:
        pop     r12
        pop     rbx
        pop     rbp
        ret

close_script:
        mov     edi,[rbp+script_fd]
        mov     eax,SYS_CLOSE
        syscall
        ret

; EAX byte, -1 at EOF, or -2 on I/O error.
script_byte:
        mov     ecx,[rbp+script_offset]
        cmp     ecx,[rbp+script_limit]
        jb      .buffered
        mov     edi,[rbp+script_fd]
        lea     rsi,[rbp+script_buffer]
        mov     edx,READ_CHUNK
        mov     eax,SYS_READ
        syscall
        test    rax,rax
        jz      .eof
        js      .error
        mov     [rbp+script_limit],eax
        xor     ecx,ecx
.buffered:
        movzx   eax,byte [rbp+script_buffer+rcx]
        inc     ecx
        mov     [rbp+script_offset],ecx
        ret
.eof:
        mov     eax,-1
        ret
.error:
        mov     eax,-2
        ret

script_header_error db 'Invalid #SHS header.',10,0
script_line_error db 'Cannot read script line. Check its length and UTF-8 encoding.',10,0
script_nesting_error db 'Shell script nesting limit reached.',10,0

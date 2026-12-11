shell_start_background:
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      file_error
        mov     [last_pid],rax
        mov     r13,rax
        lea     rsi,[started_pid_label]
        jmp     write_pid

cmd_kill:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     rsi,rax
        cmp     dword [rsi],'all'
        je      .all
        call    parse_pid
        jc      command_usage
        mov     rsi,rax
        call    request_termination
        test    rax,rax
        js      file_error
        ret
.all:
        xor     r12d,r12d
        jmp     terminate_snapshot

cmd_pkill:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rax],0
        je      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     r12,rax

; R12 selects a case-insensitive name. Zero selects all other processes.
terminate_snapshot:
        call    process_snapshot
        test    rax,rax
        js      file_error
        mov     r15d,eax
        lea     r14,[process_details]
        xor     ebx,ebx
        test    r12,r12
        jnz     .next
        call    shell_pid
        mov     rbx,rax
.next:
        test    r15d,r15d
        jz      .done
        mov     r13,[r14+SYSTEM_PROCESS_PID]
        test    r12,r12
        jz      .all
        mov     rdi,r12
        lea     rsi,[r14+SYSTEM_PROCESS_NAME]
        call    process_name_matches
        jne     .advance
        mov     ebx,1
        jmp     .terminate
.all:
        cmp     rbx,r13
        je      .advance
.terminate:
        mov     rsi,r13
        call    request_termination
        test    r12,r12
        jz      .advance
        lea     rsi,[terminated_pid_label]
        lea     rdx,[terminate_failed_label]
        test    rax,rax
        cmovs   rsi,rdx
        call    write_pid
.advance:
        add     r14,SYSTEM_PROCESS_DETAILS_SIZE
        dec     r15d
        jmp     .next
.done:
        test    ebx,ebx
        jnz     .return
        lea     rsi,[no_process_match]
        jmp     write_z
.return:
        ret

cmd_waitfor:
        cmp     byte [rsi],0
        je      .last
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     rsi,rax
        call    parse_pid
        jc      command_usage
        jmp     .target
.last:
        mov     rax,[last_pid]
        test    rax,rax
        jz      command_usage
.target:
        mov     r13,rax
        call    shell_pid
        cmp     rax,r13
        je      file_error
        lea     rsi,[waiting_pid_label]
        call    write_pid
.poll:
        call    process_snapshot
        test    rax,rax
        js      file_error
        lea     r14,[process_details]
.find:
        test    eax,eax
        jz      .exited
        cmp     [r14+SYSTEM_PROCESS_PID],r13
        je      .sleep
        add     r14,SYSTEM_PROCESS_DETAILS_SIZE
        dec     eax
        jmp     .find
.sleep:
        mov     esi,10
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      file_error
        jmp     .poll
.exited:
        ; Reap a child record if it exists. Other PIDs are only observed.
        mov     rsi,r13
        mov     edi,PROC_WAIT
        mov     eax,SYS_PROCESS
        syscall
        ret

; RSI = nonzero unsigned decimal PID. Carry marks invalid input.
parse_pid:
        xor     eax,eax
        mov     r9d,10
.digit:
        movzx   ecx,byte [rsi]
        inc     rsi
        test    ecx,ecx
        jz      .done
        sub     ecx,'0'
        cmp     ecx,9
        ja      .invalid
        mul     r9
        test    rdx,rdx
        jnz     .invalid
        add     rax,rcx
        jc      .invalid
        jmp     .digit
.done:
        test    rax,rax
        jz      .invalid
        ret
.invalid:
        stc
        ret

process_snapshot:
        mov     edi,SYSTEM_PROCESS_DETAILS
        lea     rsi,[process_details]
        mov     edx,SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_DETAILS_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret

shell_pid:
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        ret

request_termination:
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        ret

; RSI = status label, R13 = PID.
write_pid:
        call    write_z
        mov     rax,r13
        lea     rdi,[decimal]
        call    format_decimal
        lea     rsi,[decimal]
        call    write_z
        jmp     newline

name_kill              db 'kill',0
name_pkill             db 'pkill',0
name_waitfor           db 'waitfor',0
started_pid_label      db 'Started PID: ',0
waiting_pid_label      db 'Waiting for PID: ',0
terminated_pid_label   db 'Termination requested for PID: ',0
terminate_failed_label db 'Cannot terminate PID: ',0
no_process_match       db 'No matching process.',10,0

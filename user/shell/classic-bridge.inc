; Only /PROGRAMS/CMD.BIN includes this adapter. The original CMD grammar
; keeps the command name in R13 and the tail in RSI, unlike SysV C.
shell_classic_line:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,8
        call    classic_line
        add     rsp,8
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret

macro call_shell_c target
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    target
        mov     rsp,rbp
        pop     rbp
end macro

macro classic_command label_name*, target*
        label_name:
        mov     rdi,rsi
        call_shell_c target
        ret
end macro

classic_command cmd_exit,shell_exit_command
classic_command cmd_ps,shell_proc_ps
classic_command cmd_kill,shell_proc_kill
classic_command cmd_clear,shell_clear
classic_command cmd_shutdown,shell_shutdown
classic_command write_z,print

cmd_ls:
        mov     rdi,rsi
        call_shell_c shell_list
        ret
.open:
        lea     rdi,[first_path]
        xor     esi,esi
        call_shell_c shell_list_path
        ret

cmd_mutate:
        mov     edi,ebx
        call_shell_c shell_transfer
        ret
command_usage:
        call_shell_c shell_usage
        ret
file_error:
        call_shell_c shell_error
        ret
newline:
        lea     rsi,[lf]
        jmp     write_z
disconnected:
        xor     edi,edi
        jmp     shell_exit
open_file:
        call    shell_open
        test    rax,rax
        ret
close_file:
        mov     edi,r13d
        jmp     shell_close
apply_mutation:
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jnz     file_error
        ret

first_argument:
        call    next_arg
        test    rax, rax
        jz      .missing
.resolve:
        mov     r12, rsi
        mov     rsi, rax
        lea     rdi, [first_path]
        jmp     canonical_path
.missing:
        stc
        ret

next_arg:
        push    rdi
        push    rcx
        mov     rdi,rsi
        call_shell_c shell_argument
        mov     rsi,rdx
        pop     rcx
        pop     rdi
        ret

; RSI source, RDI output. Set carry for malformed or oversized paths.
canonical_path:
        lea     rdx,[current_path]
        call_shell_c shell_path
        mov     rdi,rax                 ; destination terminator for cp/mv
        cmp     rax,1
        ret

run_named_command:
        mov     rdi,r13
        mov     esi,1
        call_shell_c shell_find_program
        test    eax,eax
        jnz     classic_launch
        lea     rsi,[unknown]
        jmp     write_z

shell_start_background:
        mov     rdi,rsi
        mov     rsi,rdx
        call_shell_c shell_proc_background
        ret
try_script:
        mov     rdi,rsi
        mov     esi,1
        call_shell_c shell_script
        neg     eax
        ret

terminal_path db '/PROGRAMS/TERM.BIN',0
unknown db 'Unknown command. Type help.',10,0
lf db 10,0
name_help db 'help',0
name_ver db 'ver',0
name_exit db 'exit',0
name_ls db 'ls',0
name_cp db 'cp',0
name_ps db 'ps',0
name_kill db 'kill',0
name_shutdown db 'shutdown',0
name_echo db 'echo',0

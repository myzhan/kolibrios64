; Shell and classic CMD hand the command tail to handlers in RSI.
cmd_kill:
        mov     rdi,rsi
        call_shell_c shell_proc_kill
        ret
cmd_pkill:
        mov     rdi,rsi
        call_shell_c shell_proc_pkill
        ret
cmd_waitfor:
        mov     rdi,rsi
        call_shell_c shell_proc_waitfor
        ret
cmd_ps:
        mov     rdi,rsi
        call_shell_c shell_proc_ps
        ret
cmd_sleep:
        mov     rdi,rsi
        call_shell_c shell_proc_sleep
        ret

; Both a bare program name and run -b pass a resolved path and argument tail.
shell_start_background:
        mov     rdi,rsi
        mov     rsi,rdx
        call_shell_c shell_proc_background
        ret

; SysV adapters. Runtime records are followed by a separate clock sample
; returned in RDX (TSC) and R9 (online CPU count).
assert SYSTEM_MAX_PROCESSES = 11
shell_proc_snapshot:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_PROCESS_RUNTIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        mov     [r10+8],r9
        ret
shell_proc_terminate:
        mov     rsi,rdi
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        ret
shell_proc_self:
        mov     edi,PROCESS_SELF
        jmp     shell_proc_call
shell_proc_pause:
        mov     rsi,rdi
        mov     edi,PROC_SLEEP
        jmp     shell_proc_call
shell_proc_reap:
        mov     rsi,rdi
        mov     edi,PROC_WAIT
        jmp     shell_proc_call
shell_proc_spawn:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_SPAWN_CHECKED
shell_proc_call:
        mov     eax,SYS_PROCESS
        syscall
        ret

name_kill              db 'kill',0
name_pkill             db 'pkill',0
name_waitfor           db 'waitfor',0

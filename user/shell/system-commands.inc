; Shell passes the command tail in RSI. The system query arguments
; already use SysV registers and the two result words are RAX and RDX.
assert SYSTEM_DATE = 0 & SYSTEM_TIME = 3 & EVENT_TICKS_PER_SECOND = 100
assert SYSTEM_MEMORY = 85 & SYSTEM_RAM_INFO = 142 & SYSTEM_TASK_SWITCHES = 143
assert RAM_INFO_SIZE = 72 & SYSTEM_DRIVER_SNAPSHOT = 104
assert DRIVER_RECORD_LIMIT = 40 & DRIVER_RECORD_SIZE = 40

cmd_date:
        call_shell_c shell_date
        ret
cmd_lsmod:
        mov     rdi,rsi
        call_shell_c shell_lsmod
        ret
cmd_uptime:
        call_shell_c shell_uptime
        ret
cmd_free:
        mov     rdi,rsi
        call_shell_c shell_free
        ret

shell_system_query:
        mov     eax,SYS_SYSTEM
        syscall
        ret

shell_clock_sample:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

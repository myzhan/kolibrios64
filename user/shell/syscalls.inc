; SysV x86-64 adapters shared by the C Shell and classic CMD.
; The constants below also appear in files.c, system.c and program.c.
assert MUTATE_COPY_REPLACE = 22 & MUTATE_MOVE_REPLACE = 23
assert PROC_SPAWN = 0 & PROC_SPAWN_FOREGROUND = 30
assert MUTATE_RMDIR = 15 & MUTATE_TOUCH = 16 & MUTATE_RENAME_LOCAL = 37
assert MUTATE_SYMBOLIC_LINK = 20 & MUTATE_HARD_LINK = 21
assert SYSTEM_DATE = 0 & SYSTEM_TIME = 3
assert PATH_MAX = 4096 & DIR_ATTRIBUTE = 16
shell_get_cwd:
        mov     rdx,rsi
        mov     rsi,rdi
        xor     r10d,r10d
        mov     edi,PROCESS_GET_CWD
        mov     eax,SYS_PROCESS
        syscall
        ret

shell_set_cwd:
        mov     rsi,rdi
        xor     edx,edx
        mov     edi,PROCESS_SET_CWD
        mov     eax,SYS_PROCESS
        syscall
        ret

shell_file_clock:
        mov     eax,SYS_SYSTEM
        syscall
        ret

; SYS_MUTATE 40 returns the same pair as a SysV LinkResult in RAX:RDX.
shell_read_symlink:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,MUTATE_READ_SYMLINK
        mov     eax,SYS_MUTATE
        syscall
        ret

shell_mutate:
        mov     r10,rcx
        mov     eax,SYS_MUTATE
        syscall
        ret

; Keep the wire layout and terminal width in list.c in sync with K64.
assert UTF8_DIRENT_LONG_SIZE = 1024 & UTF8_DIRENT_NAME = 32 & UTF8_DIRENT_CREATED = 1016
assert CONSOLE_TEXT_COLUMNS = 74

shell_readdir:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     eax,SYS_SYSTEM
        syscall
        ret

shell_list_resize:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     eax,SYS_PROCESS
        syscall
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

shell_stat:
        mov     eax,SYS_STAT
        syscall
        ret

shell_exec_path:
        mov     rsi,rdi
        mov     edx,PROCESS_PATH_BYTES
        mov     edi,PROCESS_EXEC_PATH
        mov     eax,SYS_PROCESS
        syscall
        ret

shell_child_start:
        jmp     shell_proc_call

; A Child is returned in RAX (error) and RDX (exit status).
shell_child_wait:
        mov     rsi,rdi
        mov     edi,PROC_WAIT_BLOCK
        jmp     shell_proc_call

shell_open:
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        ret
shell_read_file:
        mov     eax,SYS_READ
        syscall
        ret
shell_close:
        mov     eax,SYS_CLOSE
        syscall
        ret

assert SYSTEM_DATE = 0 & SYSTEM_TIME = 3 & EVENT_TICKS_PER_SECOND = 100
assert SYSTEM_MEMORY = 85 & SYSTEM_RAM_INFO = 142 & SYSTEM_TASK_SWITCHES = 143
assert RAM_INFO_SIZE = 72 & SYSTEM_DRIVER_SNAPSHOT = 104
assert DRIVER_RECORD_LIMIT = 40 & DRIVER_RECORD_SIZE = 40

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

assert SYSTEM_POWER = 43 & POWER_OFF = 2 & POWER_RESTART = 3
assert SYSTEM_KERNEL_VERSION = 173 & KERNEL_VERSION_SIZE = 16 & SYSTEM_NATIVE_ABI = 103
assert SYSTEM_GRAPHICS_INFO = 175 & GRAPHICS_OUTPUT = 1
assert SYSTEM_DISPLAY_MODE = 94 & DISPLAY_QUERY = 0

; CPUID leaf zero returns exactly 12 vendor bytes in EBX, EDX, ECX.
shell_cpuid_vendor:
        push    rbx
        xor     eax,eax
        cpuid
        mov     [rdi],ebx
        mov     [rdi+4],edx
        mov     [rdi+8],ecx
        pop     rbx
        ret

shell_attached:
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        sete    al
        movzx   eax,al
        ret

shell_read:
        mov     rsi,rdi
        mov     edi,CONSOLE_READ
        mov     edx,1
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        ret

shell_write_part:
        mov     edx,esi
        mov     rsi,rdi
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        ret

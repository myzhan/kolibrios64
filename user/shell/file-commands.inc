; Hand the writable command tail in RSI to the shared C file handlers.
cmd_cd:
        mov     rdi,rsi
        call_shell_c shell_cd
        ret
cmd_cat:
        mov     rdi,rsi
        call_shell_c shell_cat
        ret
cmd_readlink:
        mov     rdi,rsi
        call_shell_c shell_readlink
        ret
cmd_ln:
        mov     rdi,rsi
        call_shell_c shell_ln
        ret
cmd_rm:
        mov     rdi,rsi
        call_shell_c shell_rm
        ret
cmd_mkdir:
        mov     rdi,rsi
        call_shell_c shell_mkdir
        ret
cmd_touch:
        mov     rdi,rsi
        call_shell_c shell_touch
        ret
cmd_rmdir:
        mov     rdi,rsi
        call_shell_c shell_rmdir
        ret
cmd_ren:
        mov     rdi,rsi
        call_shell_c shell_ren
        ret

cmd_mv:
        mov     ebx,MUTATE_MOVE_REPLACE
        jmp     cmd_mutate
cmd_cp:
        mov     ebx,MUTATE_COPY_REPLACE
cmd_mutate:
        ; Classic CMD also enters here with its own operation in EBX.
        mov     edi,ebx
        call_shell_c shell_transfer
        ret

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

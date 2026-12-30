; Classic CMD retains its separate IPC launch convention.
if defined CLASSIC_CMD
run_named_command:
        mov     rdi,r13
        mov     esi,1
        call_shell_c shell_find_program
        test    eax,eax
        jnz     classic_launch
        lea     rsi,[unknown]
        jmp     write_z
end if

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

; Return the K64 wait result as a SysV pair in RAX and RDX.
shell_spawn_wait:
        mov     eax,edx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROC_SPAWN
        test    eax,eax
        jz      .spawn
        mov     edi,PROC_SPAWN_FOREGROUND
.spawn:
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .done
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
.done:
        ret

; Carry distinguishes a handled script from a native program.
try_script:
        mov     rdi,rsi
        xor     esi,esi
if defined CLASSIC_CMD
        inc     esi
end if
        call_shell_c shell_script
        neg     eax
        ret

shell_open:
        jmp     open_file
shell_read_file:
        mov     eax,SYS_READ
        syscall
        ret
shell_close:
        mov     eax,SYS_CLOSE
        syscall
        ret
shell_utf8:
        mov     rcx,rsi
        mov     rsi,rdi
        jmp     utf8_validate

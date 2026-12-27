; Shell supplies a command tail. CMD can also supply a resolved directory.
cmd_ls:
        mov     rdi,rsi
        call_shell_c shell_list
        ret
.open:
        lea     rdi,[first_path]
        xor     esi,esi
        call_shell_c shell_list_path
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

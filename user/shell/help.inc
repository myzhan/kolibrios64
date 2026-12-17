; The dispatch table holds the documentation for every built-in command.
cmd_help:
        call    next_arg
        cmp     byte [rsi],0
        jne     command_usage
        test    rax,rax
        jz      .list
        mov     r13,rax
        call    builtin_lookup
        test    rax,rax
        jz      .unknown
        mov     rsi,[r15+16]
        jmp     write_z
.unknown:
        lea     rsi,[help_missing]
        call    write_z
        mov     rsi,r13
        call    write_z
        lea     rsi,[help_missing_end]
        call    write_z
.list:
        lea     rdi,[line]
        mov     eax,(commands_visible_end - commands) / 24
        call    format_decimal
        lea     rsi,[line]
        call    write_z
        lea     rsi,[help_available]
        call    write_z
        lea     r15,[commands]
        xor     r14d,r14d
.entry:
        mov     rsi,[r15]
        call    write_z
        add     r15,24
        lea     rax,[commands_visible_end]
        cmp     r15,rax
        je      newline
        inc     r14d
        cmp     r14d,3
        je      .new_row
        mov     rsi,[r15-24]
        xor     eax,eax
.measure:
        cmp     byte [rsi+rax],0
        je      .pad
        inc     eax
        jmp     .measure
.pad:
        mov     edx,16
        sub     edx,eax
        lea     rsi,[help_spaces]
        call    write_bytes
        jmp     .entry
.new_row:
        xor     r14d,r14d
        call    newline
        jmp     .entry

help_missing        db "Command '",0
help_missing_end    db "' not found.",10,0
help_available      db ' commands available:',10,0
help_spaces         db 16 dup ' '
help_help           db 'help [COMMAND]',10,'List built-ins or show help for one command.',10,0
help_about          db 'about',10,'Display information about Shell.',10,0
help_alias          db 'alias [NAME=COMMAND]',10,'List or define command shortcuts for this session.',10,0
help_cat            db 'cat FILE',10,'Print a file to the terminal.',10,0
help_readlink       db 'readlink PATH',10,'Print the stored symbolic link target.',10,0
help_ln             db 'ln [-s] TARGET LINK',10,'Create a hard link, or a symbolic link with -s.',10,0
help_cd             db 'cd DIRECTORY',10,'Change the working directory.',10,0
help_clear          db 'clear',10,'Clear the terminal and its scrollback.',10,0
help_cp             db 'cp SOURCE DESTINATION',10,'Copy a file or directory.',10,'Keep the source name inside an existing directory.',10,0
help_date           db 'date',10,'Display the RTC date and time.',10,0
help_echo           db 'echo TEXT [> FILE | >> FILE]',10,'Print text, replace a file or append to a file.',10,0
help_exit           db 'exit [0..255]',10,'Exit Shell with an optional status code.',10,0
help_free           db 'free [-v]',10,'Display total, free and used physical memory.',10,\
                       '  -v  Include pages, faults, kernel heap and task switches.',10,0
help_history        db 'history',10,'List recent commands. Up and Down recall them.',10,0
help_kfetch         db 'kfetch',10,'Display the KolibriOS logo and system information.',10,0
help_kill           db 'kill PID | kill all',10,'Request that processes exit.',10,0
help_ls             db 'ls [-1] [DIRECTORY]',10,'List directory contents. Use -1 for a single column.',10,0
help_lsmod          db 'lsmod',10,'List active native drivers, their classes and instance counts.',10,0
help_mkdir          db 'mkdir DIRECTORY',10,'Create a directory and any missing parents.',10,0
help_more           db 'more FILE',10,'Print a file. Use Page Up and Page Down to scroll.',10,0
help_mv             db 'mv SOURCE DESTINATION',10,'Move or rename a file or directory.',10,'Keep the source name inside an existing directory.',10,0
help_notify         db '@notify PARAMETER',10,'Show a desktop notification.',10,0
help_pkill          db 'pkill NAME',10,'Request that every process with the given name exit.',10,0
help_ps             db 'ps [NAME]',10,'List processes or remember the PID of the matching process.',10,0
help_pwd            db 'pwd',10,'Print the current working directory.',10,0
help_reboot         db 'reboot',10,'Restart the computer through ACPI.',10,0
help_ren            db 'ren PATH NAME',10,'Rename an entry in its current directory.',10,0
help_rm             db 'rm [-r] PATH',10,'Remove an entry. Use -r to remove a directory tree.',10,0
help_rmdir          db 'rmdir DIRECTORY',10,'Remove an empty directory.',10,0
help_run            db 'run [-b|-c] PATH [ARGUMENTS]',10,'Run a program or a #SHS script. Use -b for background or -c to share this console.',10,0
help_shutdown       db 'shutdown',10,'Power off the computer through ACPI.',10,0
help_sleep          db 'sleep HUNDREDTHS',10,'Pause Shell for the given number of hundredths of a second.',10,0
help_touch          db 'touch FILE',10,'Create an empty file or update its timestamps.',10,0
help_uptime         db 'uptime',10,'Display time elapsed since the system started.',10,0
help_ver            db 'ver [cpu | kernel]',10,'Display the Shell name, CPU vendor or kernel executable ABI.',10,0
help_waitfor        db 'waitfor [PID]',10,'Wait for the given process or the last remembered PID.',10,0

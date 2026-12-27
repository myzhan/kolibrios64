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

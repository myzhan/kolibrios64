cmd_about:
        lea     rsi,[shell_about]
        jmp     write_z

cmd_ver:
        call    next_arg
        cmp     byte [rsi],0
        jne     command_usage
        test    rax,rax
        jz      .version
        cmp     dword [rax],'cpu'
        je      .cpu
        cmp     dword [rax],'kern'
        jne     command_usage
        cmp     dword [rax+3],'nel'
        jne     command_usage
        lea     rsi,[kernel_name]
        call    write_z
        call    format_native_abi
        jmp     write_system_line
.cpu:
        call    format_cpu_vendor
        jmp     write_system_line
.version:
        lea     rsi,[welcome]
        jmp     write_z

cmd_shutdown:
        cmp     byte [rsi],0
        jne     command_usage
        mov     esi,POWER_OFF
        jmp     request_power

cmd_reboot:
        call    next_arg
        cmp     byte [rsi],0
        jne     command_usage
        test    rax,rax
        jz      .restart
        cmp     dword [rax],'kern'
        jne     command_usage
        cmp     dword [rax+3],'nel'
        jne     command_usage
        lea     rsi,[kernel_restart_unavailable]
        jmp     write_z
.restart:
        mov     esi,POWER_RESTART
request_power:
        mov     edi,SYSTEM_POWER
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        ret

cmd_kfetch:
        cmp     byte [rsi],0
        jne     command_usage
        lea     r15,[fetch_rows]
.row:
        mov     rsi,[r15]
        call    write_z
        mov     rax,[r15+8]
        test    rax,rax
        jz      .advance
        call    rax
        call    write_system_line
.advance:
        add     r15,16
        lea     rax,[fetch_rows.end]
        cmp     r15,rax
        jb      .row
        ret

format_os:
        lea     rdi,[line]
        lea     rsi,[os_name]
        call    copy_string
        dec     rdi
        ret

format_native_abi:
        mov     edi,SYSTEM_KERNEL_VERSION
        lea     rsi,[data]
        mov     edx,KERNEL_VERSION_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .legacy
        lea     rdi,[line]
        mov     rax,rdx
        stosq
        mov     ax,' v'
        stosw
        movzx   eax,word [data+KERNEL_VERSION_MAJOR]
        call    format_fetch_decimal
        mov     al,'.'
        stosb
        movzx   eax,byte [data+KERNEL_VERSION_MINOR]
        jmp     format_fetch_decimal
.legacy:
        mov     edi,SYSTEM_NATIVE_ABI
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      format_unknown_machine_value
        lea     rdi,[line]
        stosq
        ret

format_fetch_uptime:
        call    format_uptime
        jc      format_unknown_machine_value
        ret

format_resolution:
        mov     edi,SYSTEM_GRAPHICS_INFO
        mov     esi,GRAPHICS_OUTPUT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .legacy
        mov     r13d,edx
        rol     eax,16
        jmp     .size
.legacy:
        xor     r13d,r13d
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,DISPLAY_QUERY
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jle     format_unknown_machine_value
.size:
        mov     r12d,eax
        movzx   eax,ax
        lea     rdi,[line]
        call    format_decimal
        dec     rdi
        mov     al,'x'
        stosb
        mov     eax,r12d
        shr     eax,16
        call    format_fetch_decimal
        test    r13d,r13d
        jz      .done
        mov     al,' '
        stosb
        mov     eax,r13d
        call    format_fetch_decimal
        mov     dword [rdi],'bpp'
        add     rdi,3
.done:
        ret

format_cpu_vendor:
        push    rbx
        xor     eax,eax
        cpuid
        lea     rdi,[line]
        mov     [rdi],ebx
        mov     [rdi+4],edx
        mov     [rdi+8],ecx
        add     rdi,12
        pop     rbx
        ret

format_fetch_memory:
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     format_unknown_machine_value
        mov     r12,rax
        sub     rax,rdx
        shr     rax,20
        lea     rdi,[line]
        call    format_decimal
        dec     rdi
        lea     rsi,[fetch_memory_separator]
        call    copy_string
        dec     rdi
        mov     rax,r12
        shr     rax,20
        call    format_fetch_decimal
        mov     dword [rdi],' MiB'
        add     rdi,4
        ret

format_fetch_decimal:
        call    format_decimal
        dec     rdi
        ret

format_unknown_machine_value:
        lea     rdi,[line]
        mov     al,'?'
        stosb
        ret

shell_about db 'KolibriOS64 Shell',10,0
kernel_name db 'KolibriOS64, native ABI ',0
kernel_restart_unavailable db 'Kernel-only restart is unavailable.',10,0
os_name db 'KolibriOS64',0
fetch_memory_separator db ' MiB / ',0

include 'kfetch-art.inc'

; A service that accepts one exact long command line, then exits while
; handling its first request. No caller output may be copied in that case.
define DRIVER_INIT check_command
include '../../drivers/service.inc'
service_name db 'oneshot',0
check_command:
        mov     al,'Q'
        mov     ecx,256
        repe scasb
        jne     .wrong
        cmp     dword [rdi],'end'
        jne     .wrong
        xor     eax,eax
        ret
.wrong:
        mov     eax,1
        ret
service_proc:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

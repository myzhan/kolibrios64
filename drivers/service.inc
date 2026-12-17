; Entry for single-threaded native services. The module provides
; service_name (ASCIIZ) and service_proc(packet, result) using SysV AMD64.
; Return the number of bytes written or a negative driver error in EAX.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,driver_start-0x100400000
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../user/common/process.inc'
include '../user/common/system.inc'
include '../user/common/drivers.inc'
virtual at 0x100600000
request rb DRIVER_REQUEST_SIZE
result  rb DRIVER_IO_MAX
driver_bss = $
end virtual

driver_start:
        cld
        and     rsp,-16
if defined DRIVER_INIT
        ; RDI points at the NUL-terminated private argument page.
        call    DRIVER_INIT
        test    eax,eax
        jnz     .failed
end if
        lea     rsi,[service_name]
        mov     edi,SYSTEM_DRIVER_REGISTER
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .failed
.wait:
        lea     rsi,[request]
        mov     edx,DRIVER_REQUEST_SIZE
        mov     edi,SYSTEM_DRIVER_RECEIVE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-3                    ; unload
        je      .done
        test    rax,rax
        js      .failed
        lea     rdi,[request]
        lea     rsi,[result]
        call    service_proc
        movsxd  rdx,eax
        xor     r8d,r8d
        test    eax,eax
        js      .reply
        mov     r8d,eax
        xor     edx,edx
.reply:
        lea     r10,[result]
        mov     rsi,qword [request+DRIVER_REQUEST_ID]
        mov     edi,SYSTEM_DRIVER_REPLY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-3                    ; caller timed out or exited
        je      .wait
        test    rax,rax
        jns     .wait
.failed:
        mov     edi,1
        jmp     .exit
.done:
if defined DRIVER_EXIT
        call    DRIVER_EXIT
end if
        xor     edi,edi
.exit:
        xor     eax,eax
        syscall
        ud2

; Entry for single-threaded native services. The module provides
; service_name (ASCIIZ) and service_proc(packet, result, caller_tid) using SysV AMD64.
; Return the number of bytes written or a negative driver error in EAX.
; DRIVER_SEPARATE_STATUS selects EAX = signed status, EDX = byte count
; for services with positive error codes in the original IOCTL protocol.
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
if defined DRIVER_PUMP
        ; A streaming service must keep supplying DMA while there is no
        ; pending IOCTL. Return to a blocking receive once it goes idle.
        call    DRIVER_PUMP
        test    eax,eax
        jz      .block
        mov     edi,SYSTEM_DRIVER_POLL
        jmp     .take
.block:
end if
        mov     edi,SYSTEM_DRIVER_RECEIVE
.take:
        lea     rsi,[request]
        mov     edx,DRIVER_REQUEST_SIZE
        mov     eax,SYS_SYSTEM
        syscall
if defined DRIVER_PUMP
        test    rax,rax
        jnz     .received
        mov     eax,10
        mov     edi,4
        mov     esi,1
        syscall
        jmp     .wait
.received:
end if
        cmp     rax,-3                    ; unload
        je      .done
        test    rax,rax
        js      .failed
        lea     rdi,[request]
        lea     rsi,[result]
        call    service_proc
if defined DRIVER_SEPARATE_STATUS
        mov     r8d,edx
        movsxd  rdx,eax
else
        movsxd  rdx,eax
        xor     r8d,r8d
        test    eax,eax
        js      .reply
        mov     r8d,eax
        xor     edx,edx
.reply:
end if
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

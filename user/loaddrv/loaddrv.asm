; Native programs/system/loaddrv. Report results on the debug board
; even when launched by Run. -u NAME unloads an existing service.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/process.inc'
include '../common/system.inc'
include '../common/drivers.inc'
include '../common/debuglog.inc'
virtual at 0x100600000
info rb DRIVER_INFO_SIZE
path rb PROCESS_PATH_BYTES
end virtual
start:
        cld
        test    rdi,rdi
        jz      .usage
        cmp     byte [rdi],0
        je      .usage
        mov     rsi,rdi
        cmp     word [rdi],'-u'
        jne     .load
        cmp     byte [rdi+2],' '
        jne     .load
        lea     r12,[rdi+3]
        xor     esi,esi
        mov     ebx,DRIVER_SERVICE_LIMIT+1
.next:
        mov     edi,SYSTEM_DRIVER_INFO
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .error
        cmp     byte [info+DRIVER_INFO_NAME],0
        je      .advance
        mov     rsi,r12
        lea     rdi,[info+DRIVER_INFO_NAME]
        mov     ecx,16
.compare:
        lodsb
        scasb
        jne     .advance
        test    al,al
        jz      .unload
        loop    .compare
.advance:
        mov     rsi,qword [info+DRIVER_INFO_NEXT]
        test    rsi,rsi
        jz      .error
        dec     ebx
        jnz     .next
        jmp     .error
.unload:
        mov     rsi,qword [info+DRIVER_INFO_HANDLE]
        mov     edi,SYSTEM_DRIVER_UNLOAD
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .error
        lea     rsi,[unloaded]
        mov     edx,failed-unloaded
        jmp     .success
.load:
        xor     edx,edx
        mov     edi,SYSTEM_DRIVER_LOAD
        cmp     byte [rsi],'/'
        jne     .request
        lea     rdi,[path]
        mov     ecx,PROCESS_PATH_BYTES
.copy:
        lodsb
        cmp     al,' '
        je      .args
        stosb
        test    al,al
        jz      .path
        loop    .copy
        jmp     .usage
.args:
        mov     byte [rdi],0
        mov     rdx,rsi
.path:
        lea     rsi,[path]
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
.request:
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .error
        lea     rsi,[loaded]
        mov     edx,unloaded-loaded
.success:
        xor     ebx,ebx
        jmp     .log
.error:
        lea     rsi,[failed]
        mov     edx,msg_end-failed
        jmp     .fail
.usage:
        lea     rsi,[usage]
        mov     edx,msg_end-usage
.fail:
        mov     ebx,1
.log:
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2
loaded db 'I: LoadDrv: Driver loaded well',13,10
unloaded db 'I: LoadDrv: Driver unloaded',13,10
failed db 'E: LoadDrv: Driver request failed',13,10
usage db 'I: Usage: loaddrv [-u] <driver_name>',13,10
      db 'I: Names in /sys/drivers/ are case-sensitive.',13,10
msg_end:

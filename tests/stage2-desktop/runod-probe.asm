use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../../user/common/file-write.inc'
include '../../user/common/process.inc'
virtual at 0x100600000
path rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        lea     rsi,[expected]
        mov     ecx,expected.end-expected
        repe cmpsb
        jne     .fail
        mov     eax,10
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[path]
        mov     edx,PROCESS_PATH_BYTES
        syscall
        test    rax,rax
        js      .fail
        lea     rsi,[result]
        cmp     dword [path],'/SYS'
        jne     @f
        lea     rsi,[system_result]
@@:
        cmp     dword [path],'/PRO'
        jne     @f
        lea     rsi,[legacy_result]
@@:
        lea     rdx,[marker]
        mov     r10d,2
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        xor     edi,edi
        jmp     .exit
.fail:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2

expected db '42 "two words"',0
.end:
result db '/RUNOD.OK',0
system_result db '/SYS.OK',0
legacy_result db '/ALIAS.OK',0
marker db 'OK'

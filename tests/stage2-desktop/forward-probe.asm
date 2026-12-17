use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/process.inc'
include '../../user/common/library.inc'
include '../../user/common/console.inc'
include '../../user/common/system.inc'
include '../../user/common/debuglog.inc'

virtual at 0x100600000
stage dd ?
status dq ?
records rb DEBUG_LOG_BYTES
end virtual

macro proc_check op*,value*
        mov     edi,op
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,value
        jne     report
end macro
start:
        mov     dword [stage],'IDX '
        lea     rsi,[bad_index]
        proc_check PROCESS_LIBRARY_OPEN,-1
        mov     dword [stage],'RW  '
        lea     rsi,[bad_rw]
        proc_check PROCESS_LIBRARY_OPEN,-1
        mov     dword [stage],'ORD '
        lea     rsi,[bad_ordinal]
        proc_check PROCESS_LIBRARY_OPEN,-3
        mov     dword [stage],'OPEN'
        mov     ebx,4
.open:
        lea     rsi,[library_path]
        mov     edi,PROCESS_LIBRARY_OPEN
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     r12,rax
        mov     dword [stage],'NAME'
        mov     rsi,r12
        lea     rdx,[name2]
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     r13,rax
        mov     rsi,r12
        mov     edx,1
        proc_check PROCESS_LIBRARY_RESOLVE,r13
        mov     dword [stage],'FREE'
        mov     rsi,r12
        proc_check PROCESS_LIBRARY_CLOSE,0
        mov     rsi,r12
        xor     edx,edx
        proc_check PROCESS_LIBRARY_RESOLVE,-3
        dec     ebx
        jnz     .open
        mov     dword [stage],'EXEC'
        lea     rsi,[exe]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     rsi,rax
        proc_check PROC_WAIT_BLOCK,0
        mov     rax,rdx
        test    rax,rax
        jnz     report
        mov     dword [stage],'PASS'
        mov     edi,SYSTEM_DEBUG_READ
        lea     rsi,[records]
        mov     edx,DEBUG_LOG_BYTES
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
report:
        mov     [status],rax
        mov     r10d,12
        cmp     rax,DEBUG_LOG_RECORDS
        ja      .save
        lea     r10,[rax*2+12]
.save:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
name2 db 'func2',0
library_path db '/PROGRAMS/FORWARDER.K64',0
exe db '/PROGRAMS/FORWARD.BIN',0
bad_index db '/IDX.K64',0
bad_rw db '/RW.K64',0
bad_ordinal db '/ORD.K64',0
marker db '/FWDTEST.BIN',0

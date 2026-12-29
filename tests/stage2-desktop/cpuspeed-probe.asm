use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../../user/common/console.inc'
include '../../user/common/system.inc'
include '../../user/common/file-write.inc'

virtual at 0x100600000
rates dq ?,?
intervals rq 3
report_size = $-rates
end virtual

start:
        mov     edi,SYSTEM_TSC_FREQUENCY
        mov     eax,SYS_SYSTEM
        syscall
        mov     [rates],rax

        call    clock_second
        mov     ebx,eax
        call    next_second
        jc      .write
        call    read_tsc
        mov     r13,rax
        mov     r14,rax
        lea     r15,[intervals]
        mov     r12d,3
.measure:
        call    next_second
        jc      .write
        call    read_tsc
        mov     rdx,rax
        sub     rdx,r14
        mov     [r15],rdx
        add     r15,8
        mov     r14,rax
        dec     r12d
        jnz     .measure
        sub     rax,r13
        xor     edx,edx
        mov     ecx,3
        div     rcx
        mov     [rates+8],rax
.write:
        lea     rsi,[path]
        lea     rdx,[rates]
        mov     r10d,report_size
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

next_second:
        mov     ebp,200
.poll:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        call    clock_second
        cmp     eax,ebx
        jne     .changed
        dec     ebp
        jnz     .poll
        stc
        ret
.changed:
        inc     ebx
        cmp     ebx,60
        jb      .compare
        xor     ebx,ebx
.compare:
        cmp     ebx,eax
        je      .ready
        stc
        ret
.ready:
        clc
        ret

clock_second:
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        movzx   eax,al
        ret

read_tsc:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        ret

path db '/CPURATE.BIN',0

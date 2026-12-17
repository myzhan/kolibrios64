use64
include '../../user/common/console.inc'
include '../../user/common/disk.inc'
include '../../user/common/file-write.inc'
include '../../user/common/process.inc'
include '../../user/common/system.inc'
include '../../user/common/thread-info.inc'
include '../../user/common/tmpdisk.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

virtual at 0x100600000
records rb SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_RUNTIME_SIZE
thread_record rb THREAD_INFO_SIZE
payload rb 4096
end virtual

start:
        mov     ebx,1
        ; One completed two-CPU sample with or without taskbar meters.
        mov     esi,110
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,SYSTEM_IDLE_CYCLES
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     fail
        cmp     rax,rdx
        ja      fail
        cmp     r8,rax
        jb      fail
        cmp     r8,r9
        ja      fail
        add     rdx,rdx
        cmp     r9,rdx
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     r12,rax
        call    runtime
        mov     r13,[rsi+SYSTEM_PROCESS_CYCLES]
        mov     r14,r8
        mov     r15,rdx

        mov     ebx,2
        lea     rsi,[worker]
        xor     edx,edx
        mov     edi,2                  ; create native thread
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,1
        jne     fail
        mov     esi,20
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        mov     rsi,r12
        mov     edx,1
        lea     r10,[thread_record]
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        mov     rbp,qword [thread_record+THREAD_INFO_CYCLES]
        test    rbp,rbp
        jz      fail
        call    runtime
        cmp     rdx,r15
        jbe     fail
        mov     rax,[rsi+SYSTEM_PROCESS_CYCLES]
        sub     rax,r13
        jb      fail
        cmp     rax,rbp
        jb      fail
        sub     r8,r14
        jb      fail
        cmp     r8,rax
        jb      fail

        mov     ebx,3
        mov     esi,TMPDISK_CREATE
        xor     edx,edx
        mov     r10d,33
        call    tmpdisk
        test    rax,rax
        jnz     fail
        call    volume
        cmp     rax,-12                ; the first batch covers only part of the FAT
        jne     fail
        lea     rsi,[path]
        lea     rdx,[payload]
        mov     r10d,4096
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        test    rax,rax
        js      fail
        call    scan
        mov     r13,rax
        sub     rax,rdx
        cmp     rax,4096+512           ; file data and the FAT32 root directory
        jne     fail

        mov     ebx,4
        lea     rsi,[path]
        mov     edi,2                  ; unlink
        mov     eax,11
        syscall
        test    rax,rax
        jnz     fail
        call    volume
        cmp     rax,r13
        jne     fail
        sub     rax,rdx
        cmp     rax,512
        jne     fail
        mov     esi,TMPDISK_REMOVE
        xor     edx,edx
        call    tmpdisk
        test    rax,rax
        jnz     fail
        call    volume
        cmp     rax,-3
        jne     fail
        test    r8,r8
        jnz     fail
        mov     esi,TMPDISK_CREATE
        xor     edx,edx
        mov     r10d,34
        call    tmpdisk
        test    rax,rax
        jnz     fail
        call    scan
        cmp     rax,r13
        jbe     fail
        sub     rax,rdx
        cmp     rax,512
        jne     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

runtime:
        lea     rsi,[records]
        mov     edx,SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_RUNTIME_SIZE
        mov     edi,SYSTEM_PROCESS_RUNTIME
        mov     eax,SYS_SYSTEM
        syscall
        cmp     r9,2
        jne     fail
        cmp     rax,1
        jl      fail
        cmp     rax,SYSTEM_MAX_PROCESSES
        ja      fail
        lea     rsi,[records]
.record:
        cmp     [rsi+SYSTEM_PROCESS_PID],r12
        je      .found
        add     rsi,SYSTEM_PROCESS_RUNTIME_SIZE
        dec     eax
        jnz     .record
        jmp     fail
.found:
        cmp     qword [rsi+SYSTEM_PROCESS_PRIVATE_KIB],0
        je      fail
        ret

scan:
        mov     ecx,64
.batch:
        push    rcx
        call    volume
        pop     rcx
        cmp     rax,-12
        jne     .done
        dec     ecx
        jnz     .batch
.done:
        test    rax,rax
        jle     fail
        cmp     r8,512                 ; temporary FAT32 allocation unit
        jne     fail
        ret

volume:
        mov     r8,-1
        mov     esi,VOLUME_SPACE_TMP_FIRST
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,SYS_SYSTEM
        syscall
        ret

tmpdisk:
        mov     edi,SYSTEM_TMPDISK
        mov     eax,SYS_SYSTEM
        syscall
        ret

worker:
        mov     esi,1000
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,3                  ; exit native thread
        mov     eax,SYS_PROCESS
        syscall
        ud2

path db '/tmp0/SPACE.DAT',0

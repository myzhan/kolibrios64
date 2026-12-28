; Run unmodified TinyCC command lines in separate console sessions. Store
; a signed exit status and byte count before each exact stdout/stderr stream.
use64
org 0x100400000
include '../../user/common/console.inc'
include '../../user/common/file-write.inc'
image:
        db 'K64APP01'
        dd 24,start-image
        dq 0
virtual at 0x100600000
status  dq ?
length  dd ?
output  rb 65536
child_path rb 4096
end virtual
start:
if defined BATCH_STDIN
        lea     r15,[streams]
end if
        lea     r12,[commands]
        mov     ebp,MUTATE_WRITE_FILE
.next:
        cmp     byte [r12],0
        je      .done
        mov     eax,SYS_PROCESS
        mov     edi,PROC_SPAWN_CONSOLE
        lea     rsi,[compiler]
        mov     rdx,r12
        ; !/path [arguments] runs a previously linked program.
        cmp     byte [r12],'!'
        jne     .launch
        lea     rsi,[child_path]
        lea     rdx,[r12+1]
        xor     ecx,ecx
.path:
        mov     bl,[rdx]
        test    bl,bl
        jz      .terminate
        inc     rdx
        cmp     bl,' '
        je      .terminate
        mov     [rsi+rcx],bl
        inc     ecx
        cmp     ecx,4096
        jb      .path
        jmp     .bad
.terminate:
        mov     byte [rsi+rcx],0
.launch:
        syscall
        test    rax,rax
        jle     .bad
        mov     r13,rax
        xor     ebx,ebx
if defined BATCH_STDIN
        mov     r14d,[r15]
        add     r15,4
end if
.drain:
if defined BATCH_STDIN
        ; Interleave input and output. A compiler diagnostic can fill the
        ; return queue even before the frontend has supplied all input.
        test    r14d,r14d
        jz      .output
        mov     edi,CONSOLE_WRITE
        mov     rsi,r15
        mov     edx,r14d
        mov     r10d,CONSOLE_NONBLOCK
        mov     eax,SYS_CONSOLE
        syscall
        cmp     rax,CONSOLE_BUSY
        je      .output
        test    rax,rax
        jle     .bad
        add     r15,rax
        sub     r14d,eax
.output:
end if
        mov     edi,CONSOLE_READ
        lea     rsi,[output]
        add     rsi,rbx
        mov     edx,65536
        sub     edx,ebx
        jbe     .bad
        xor     r10d,r10d
if defined BATCH_STDIN
        test    r14d,r14d
        setnz   r10b
end if
        mov     eax,SYS_CONSOLE
        syscall
if defined BATCH_STDIN
        cmp     rax,CONSOLE_BUSY
        jne     .received
        mov     eax,SYS_PROCESS
        mov     edi,PROC_SLEEP
        mov     esi,1
        syscall
        jmp     .drain
.received:
end if
        test    rax,rax
        js      .bad
        jz      .wait
        add     rbx,rax
        jmp     .drain
.wait:
        mov     eax,SYS_PROCESS
        mov     edi,PROC_WAIT_BLOCK
        mov     rsi,r13
        syscall
        test    rax,rax
        jnz     .bad
        mov     [status],rdx
        mov     [length],ebx
        mov     edi,ebp
        lea     rsi,[report]
        lea     rdx,[status]
        lea     r10,[rbx+12]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .bad
        mov     ebp,MUTATE_APPEND_FILE
.skip:
        inc     r12
        cmp     byte [r12-1],0
        jne     .skip
        jmp     .next
.done:
        xor     edi,edi
        jmp     .exit
.bad:
        mov     eax,11
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[failed]
        mov     rdx,r12
        mov     r10d,1
        syscall
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
compiler db '/PROGRAMS/TCC.BIN',0
report  db '/BATCH.LOG',0
failed  db '/BATCH.ERR',0
commands:
        file 'commands.bin'
        db 0

if defined BATCH_STDIN
streams:
        file 'streams.bin'
end if

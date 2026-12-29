; Exercise the production allocator from ring 3. Each page is identifiable
; in a QEMU physical memory snapshot without disclosing PFNs to userland.
use64
include '../../user/common/system.inc'
include '../../user/common/process.inc'
include '../../user/common/shared-memory.inc'
include '../../user/common/clipboard.inc'
include '../../user/common/futex.inc'
include '../../user/common/pipe.inc'
include '../../user/common/tmpdisk.inc'
org 0x100400000
image:
        db 'K64APP01'
        dd 24,start-image
        dq 0

virtual at 0x100600000
result:
status  dq ?
total   dq ?
high    dq ?
before  dq ?
during  dq ?
after   dq ?
result_size = $ - result
ring dq ?
shared_page dq ?
region dq ?
futex dq ?
pipe_in dq ?
pipe_out dq ?
socket_in dq ?
socket_out dq ?
end virtual
if defined FULL_HEAP
        bytes = HEAP_MAX_BYTES
else if defined HIGH_RAM
        bytes = 96*1024*1024
else
        bytes = 12*1024*1024
end if
start:
        ; Let the startup launcher exit and release its workspace first.
        mov     eax,15
        xor     edi,edi
        mov     esi,25
        syscall
        cld
        mov     edi,SYSTEM_MEMORY
        call    system
        mov     [total],rax
        mov     edi,SYSTEM_HIGH_MEMORY
        call    system
        mov     [high],rax
        mov     [before],rdx
        ; The heap test overwrites reclaimed frames before the host
        ; physical snapshot. Count live physical pages, not mappings.
        include 'highmem-buffers.inc'
        include 'highmem-blocks.inc'
        mov     qword [status],1
        mov     esi,bytes
        call    resize
        test    rax,rax
        js      finish
        mov     r12,rax
        mov     edi,SYSTEM_HIGH_MEMORY
        call    system
        mov     [during],rdx
        mov     esi,HEAP_MAX_BYTES+1
        call    resize
        cmp     rax,-1
        jne     finish
        inc     qword [status]
        mov     rdi,r12
        xor     eax,eax
        mov     ecx,bytes/8
        repe scasq
        jne     finish
        mov     rdi,r12
        mov     rax,'K64-HIGH'
        mov     ecx,bytes/8
        rep stosq
        ; Copy a file name and data through the permanent kernel alias.
        mov     rax,'/MEM.DAT'
        mov     [r12+4092],rax
        mov     byte [r12+4100],0
        lea     rsi,[r12+4092]
        lea     rdx,[r12+8184]
        mov     r10d,8192
        call    write
        test    rax,rax
        js      finish
        inc     qword [status]
        mov     esi,4096
        call    resize
        cmp     rax,r12
        jne     finish
        mov     esi,bytes
        call    resize
        cmp     rax,r12
        jne     finish
        mov     rax,'K64-HIGH'
        cmp     [r12],rax
        jne     finish
        lea     rdi,[r12+4096]
        xor     eax,eax
        mov     ecx,(bytes-4096)/8
        repe scasq
        jne     finish
        inc     qword [status]
        ; A kernel-to-user copy across a page boundary after regrowth.
        mov     edi,SYSTEM_RAM_INFO
        lea     rsi,[r12+8184]
        mov     edx,128
        call    system
        test    rax,rax
        js      finish
        shl     rax,12
        cmp     rax,[total]
        jne     finish
        mov     rdi,r12
        mov     rax,'K64-HIGH'
        mov     ecx,bytes/8
        rep stosq
        xor     esi,esi
        call    resize
        test    rax,rax
        js      finish
        mov     edi,SYSTEM_HIGH_MEMORY
        call    system
        mov     [after],rdx
        mov     qword [status],0
finish:
        lea     rsi,[path]
        lea     rdx,[result]
        mov     r10d,result_size
        call    write
        xor     eax,eax
        xor     edi,edi
        syscall
write:
        mov     eax,11
        xor     edi,edi
        syscall
        ret
resize:
        mov     edi,SYSTEM_HEAP_RESIZE
system:
        mov     eax,SYS_SYSTEM
        syscall
        ret
path db '/RESULT.DAT',0
temp_file db '/tmp9/HIGH.BIN',0

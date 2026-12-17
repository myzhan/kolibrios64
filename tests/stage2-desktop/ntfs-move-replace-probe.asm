use64
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
        result_step rb 1
        result_status rq 1
end virtual

start:
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .done
        inc     ebx
        mov     rdx,[rbp+8]
        mov     edi,[rbp+16]
        mov     eax,11
        syscall
        movsxd  rcx,dword [rbp+20]
        cmp     rax,rcx
        jne     .report
        add     rbp,24
        jmp     .next
.done:
        xor     ebx,ebx
.report:
        mov     [result_step],bl
        mov     [result_status],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result_step]
        mov     r10d,9
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

cases:
if defined NTFS_MOVE_REPLACE_FAULT
        dq source_file,target_file
        dd MUTATE_MOVE_REPLACE,-9   ; the target FILE record write failed
        dq target_file,source_file
        dd MUTATE_MOVE_REPLACE,-9   ; the volume remains fail-stop
        dq 0

source_file db '1:/Grow/Tiny.bin',0
target_file db '1:/Grow/Cut.bin',0
else
        dq source_dir,empty_dir
        dd 3,-4                       ; create-only rename still rejects an existing name
        dq source_file,empty_dir
        dd MUTATE_MOVE_REPLACE,-5     ; a file cannot replace a directory
        dq spare_dir,source_dir
        dd MUTATE_MOVE_REPLACE,-12    ; the target directory contains a file
        dq source_dir,empty_dir
        dd MUTATE_MOVE_REPLACE,0
        dq 0

source_dir  db '2:/Nested/From',0
spare_dir   db '2:/Nested/Spare',0
empty_dir   db '2:/Nested/Empty',0
source_file db '2:/Grow/Tiny.bin',0
end if
marker      db '0:/MOVE.OK',0

use64
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
result rb 1
result_code rq 1
end virtual

start:
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .done
        inc     ebx
        mov     edi,[rbp+8]
        mov     eax,11
        syscall
        movsxd  rcx,dword [rbp+12]
        cmp     rax,rcx
        jne     .report
        add     rbp,16
        jmp     .next
.done:
        xor     ebx,ebx
.report:
        mov     [result],bl
        mov     [result_code],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result]
        mov     r10d,9
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

cases:
if defined NTFS_EMPTY_INDEX
if NTFS_EMPTY_INDEX = 1
        dq drained
        dd MUTATE_RMDIR, 0
        dq drained
        dd MUTATE_RMDIR, -3
        dq leaf_root
        dd MUTATE_RMDIR, 0
        dq resident_bitmap
        dd MUTATE_RMDIR, 0
        dq 0
drained         db '1:/Drained',0
leaf_root       db '2:/Drained',0
resident_bitmap db '3:/Drained',0
else if NTFS_EMPTY_INDEX = 2
        dq nonempty
        dd MUTATE_RMDIR, -12
        dq orphan
        dd MUTATE_RMDIR, -9
        dq unallocated
        dd MUTATE_RMDIR, -9
        dq 0
nonempty      db '1:/Drained',0
orphan        db '2:/Drained',0
unallocated   db '3:/Drained',0
else
        dq overlap
        dd MUTATE_RMDIR, -9
        dq release_fault
        dd MUTATE_RMDIR, -9
        dq 0
overlap       db '1:/Drained',0
release_fault db '2:/Drained',0
end if
else if defined NTFS_DELETE_STREAMS
if NTFS_DELETE_STREAMS = 1
        dq first
        dd 2, 0
        dq first
        dd 2, -3
        dq second
        dd 2, 0
        dq third
        dd 2, -9
else
        dq first
        dd 2, -9
        dq second
        dd 2, -9
        dq third
        dd 2, -9
end if
        dq 0
first  db '1:/Grow/Cut.bin',0
second db '2:/Grow/Cut.bin',0
third  db '3:/Grow/Cut.bin',0
else
        dq nested
        dd MUTATE_RMDIR, -12
        dq cut
        dd MUTATE_RMDIR, -5
        dq trailing
        dd 2, -5
        dq separator
        dd 2, -6
        dq alias
        dd 2, 0
        dq posix
        dd 2, 0
        dq cut
        dd 2, 0
        dq fault
        dd 2, -9
        dq resident
        dd 2, 0
        dq 0

nested    db '1:/Nested/Reused',0
cut       db '1:/Grow/Cut.bin',0
trailing  db '1:/Grow/Cut.bin/',0
separator db '1:/Grow/Zero.bin',0
alias     db '1:/Grow/LARGE~1.BIN',0
posix     db '1:/Grow/Zzz.bin',0
fault     db '2:/Grow/Cut.bin',0
resident  db '3:/Grow/Cut.bin',0
end if
marker    db '0:/NTDEL.OK',0

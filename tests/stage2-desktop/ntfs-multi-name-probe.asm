use64
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
result rb 1
end virtual

start:
        mov     ebx,1
        mov     edi,MUTATE_RESIZE_FILE
        lea     rsi,[stale]
        mov     edx,2059
        mov     eax,11
        syscall
        cmp     rax,-6
        jne     report

        inc     ebx
        mov     edi,MUTATE_RESIZE_FILE
        lea     rsi,[overlap]
        mov     edx,2059
        mov     eax,11
        syscall
        cmp     rax,-9
        jne     report

        inc     ebx
        mov     edi,MUTATE_WRITE_AT
        lea     rsi,[short_name]
        lea     rdx,[payload]
        mov     r10d,11
        mov     r9d,1019
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        cmp     rdx,11
        jne     report

        inc     ebx
        mov     edi,MUTATE_RESIZE_FILE
        lea     rsi,[other_parent]
        mov     edx,2059
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        xor     ebx,ebx
report:
        mov     [result],bl
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result]
        mov     r10d,1
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

stale        db '2:/Grow/Large.bin',0
overlap      db '3:/Grow/Large.bin',0
short_name   db '1:/Grow/LARGE~1.BIN',0
other_parent db '1:/Links/Linked.bin',0
marker       db '0:/NTMULTI.OK',0
payload      db 'NTFS-WRITE!'

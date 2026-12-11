use64
include '../../user/common/disk.inc'
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
result rb 1
end virtual

start:
if defined NTFS_RESIZE_FAULT | defined NTFS_RESIZE_REOPEN
        mov     ebx,1
if defined NTFS_TRUNCATE_FAULT
        lea     rsi,[cut]
        mov     edx,1034
else
        lea     rsi,[large]
        mov     edx,3059
end if
        call    resize
if defined NTFS_RESIZE_FAULT
        cmp     rax,-9
        jne     report
else
        cmp     rax,-5
        jne     report
        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
if defined NTFS_TRUNCATE_FAULT
        cmp     rdx,2048
else
        test    rdx,rdx
end if
        jnz     report
end if
else
        mov     ebx,1
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,2048
        jne     report

        inc     ebx
        lea     rsi,[no_space]
        mov     edx,3059
        call    resize
        cmp     rax,-2
        jne     report

        inc     ebx
        lea     rsi,[large]
        mov     edx,3059
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        test    rdx,rdx
        jnz     report

        inc     ebx
        mov     edi,MUTATE_WRITE_AT
        lea     rsi,[large]
        lea     rdx,[payload]
        mov     r10d,11
        mov     r9d,2064
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        cmp     rdx,11
        jne     report

        inc     ebx
        lea     rsi,[tiny]
        mov     edx,55
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        lea     rsi,[bad_cut]
        mov     edx,1034
        call    resize
        cmp     rax,-9
        jne     report

        inc     ebx
        lea     rsi,[linked]
        mov     edx,1034
        call    resize
        cmp     rax,-9
        jne     report

        inc     ebx
        lea     rsi,[cut]
        mov     edx,1034
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        lea     rsi,[cut]
        mov     edx,1100
        call    resize                   ; old bytes past the cut remain hidden
        test    rax,rax
        jnz     report

        inc     ebx
        lea     rsi,[zero]
        xor     edx,edx
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        lea     rsi,[zero]
        mov     edx,19
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,3072
        jne     report

        inc     ebx
        lea     rsi,[large]
        mov     edx,4096
        call    resize                   ; reuse a cluster released by Cut.bin
        test    rax,rax
        jnz     report

        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,2048
        jne     report
end if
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

resize:
        mov     edi,MUTATE_RESIZE_FILE
        mov     eax,11
        syscall
        ret

space:
        mov     esi,1
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,13
        syscall
        ret

large    db '1:/Grow/Large.bin',0
tiny     db '1:/Grow/Tiny.bin',0
cut      db '1:/Grow/Cut.bin',0
zero     db '1:/Grow/Zero.bin',0
bad_cut  db '3:/Grow/Cut.bin',0
linked   db '3:/Grow/Linked.bin',0
no_space db '2:/Grow/Large.bin',0
if defined NTFS_RESIZE_REOPEN
marker   db '0:/NTRES2.OK',0
else
marker   db '0:/NTRES.OK',0
end if
payload  db 'NTFS-WRITE!'

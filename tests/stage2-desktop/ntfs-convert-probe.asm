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
        mov     ebx,1
if defined NTFS_CONVERT_FAULT | defined NTFS_CONVERT_REOPEN
        lea     rsi,[tiny]
        mov     edx,2059
        call    resize
if defined NTFS_CONVERT_FAULT
        cmp     rax,-9
        jne     report
else
        cmp     rax,-5
        jne     report
        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,2048
        jne     report
end if
else
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,5120
        jne     report

        inc     ebx
        lea     rsi,[full]
        mov     edx,2059
        call    resize
        cmp     rax,-2
        jne     report

        inc     ebx
        lea     rsi,[tiny]
        mov     edx,2059
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        mov     edi,MUTATE_WRITE_AT
        lea     rsi,[tiny]
        lea     rdx,[payload]
        mov     r10d,11
        mov     r9d,1040
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        cmp     rdx,11
        jne     report

        inc     ebx
        lea     rsi,[zero]
        mov     edx,1100
        call    resize
        test    rax,rax
        jnz     report

        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        test    rdx,rdx
        jnz     report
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

tiny     db '1:/Grow/Tiny.bin',0
zero     db '1:/Grow/Zero.bin',0
full     db '2:/Grow/Tiny.bin',0
if defined NTFS_CONVERT_REOPEN
marker   db '0:/CONVOPEN.OK',0
else
marker   db '0:/NTCONV.OK',0
end if
payload  db 'NTFS-WRITE!'

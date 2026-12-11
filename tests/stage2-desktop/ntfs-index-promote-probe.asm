use64
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

virtual at 0x100600000
result rb 1
result_status rq 1
end virtual

start:
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .ok
        inc     ebx
        mov     edi,[rbp+8]
        mov     edx,[rbp+16]
        mov     eax,11
        syscall
        movsxd  rcx,dword [rbp+12]
        cmp     rax,rcx
        jne     .report
        add     rbp,24
        jmp     .next
.ok:
        xor     ebx,ebx
.report:
        mov     [result],bl
        mov     [result_status],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result]
        mov     r10d,9
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

TOUCH_DATE = 0x585d645b
cases:
if defined NTFS_PROMOTE_REOPEN
        dq existing
        dd MUTATE_TOUCH,-5,TOUCH_DATE,0
else
        dq full
if defined NTFS_PROMOTE_OVERLAP
        dd MUTATE_TOUCH,-9,TOUCH_DATE,0
else
        dd MUTATE_TOUCH,-2,TOUCH_DATE,0
end if
        dq first
        dd MUTATE_TOUCH,0,TOUCH_DATE,0
        dq next_dir
        dd 1,0,0,0
        dq broken
        dd MUTATE_TOUCH,-9,TOUCH_DATE,0
end if
        dq 0

if defined NTFS_PROMOTE_REOPEN
existing db '1:/Nested/Small.txt',0
marker   db '0:/NTPREOP.OK',0
else
full     db '3:/Nested/Grow.dat',0
first    db '1:/Nested/Grow.dat',0
next_dir db '1:/Nested/Hall',0
broken   db '2:/Nested/Grow.dat',0
marker   db '0:/NTPROM.OK',0
end if

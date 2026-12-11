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
        mov     rdx,[rbp+16]
        mov     r10d,[rbp+24]
        mov     eax,11
        syscall
        movsxd  rcx,dword [rbp+12]
        cmp     rax,rcx
        jne     .report
        add     rbp,32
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
if defined NTFS_INSERT_EXTRA
        dq full
        dd MUTATE_TOUCH,-6
        dq TOUCH_DATE
        dd 0,0
        dq extension
        dd MUTATE_TOUCH,0
        dq TOUCH_DATE
        dd 0,0
else
        dq lower
        dd MUTATE_TOUCH,0
        dq TOUCH_DATE
        dd 0,0
        dq middle
        dd 1,0
        dq 0,0
        dq upper
        dd MUTATE_WRITE_FILE,0
        dq payload
        dd payload_end-payload,0
        dq duplicate
        dd 1,-4
        dq 0,0
        dq failure
        dd 1,-9
        dq 0,0
        dq unallocated
        dd MUTATE_TOUCH,-9
        dq TOUCH_DATE
        dd 0,0
end if
        dq 0

lower       db '1:/Grow/Maple.txt',0
middle      db '1:/Grow/Yodel',0
upper       db '1:/Grow/Zygo.txt',0
duplicate   db '1:/Grow/MAPLE.TXT',0
failure     db '2:/Grow/FaultDir',0
unallocated db '3:/Grow/Blocked.txt',0
if defined NTFS_INSERT_EXTRA
full        db '1:/Grow/Blocked.txt',0
extension   db '2:/Grow/Middle.bin',0
marker      db '0:/NTEXTRA.OK',0
else
marker      db '0:/NTINSERT.OK',0
end if
payload     db 'external index'
payload_end:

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
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .done
        inc     ebx
        mov     rdx,[rbp+8]
        mov     r10d,[rbp+16]
        mov     edi,MUTATE_WRITE_FILE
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

cases:
if defined NTFS_REPLACE_REOPEN
        dq reopen, payload
        dd 1500, -5
else
        dq full, payload
        dd 1500, -2
        dq fault, payload
        dd 1500, -9
        dq alias, payload
        dd 1500, 0
        dq tiny, revised
        dd revised_end - revised, 0
        dq shrink, revised
        dd revised_end - revised, 0
        dq cut, revised
        dd 0, 0
end if
        dq 0

alias   db '1:/Grow/LARGE~1.BIN',0
tiny    db '1:/Grow/Tiny.bin',0
shrink  db '1:/Grow/Zero.bin',0
cut     db '1:/Grow/Cut.bin',0
full    db '2:/Grow/Large.bin',0
fault   db '3:/Grow/Large.bin',0
if defined NTFS_REPLACE_REOPEN
reopen  db '1:/Grow/Large.bin',0
marker  db '0:/NTOPEN.OK',0
else
marker  db '0:/NTREPL.OK',0
end if
revised db 'new tiny payload'
revised_end:
payload:
        repeat 1500, idx:0
                db (idx*13+21) and 255
        end repeat

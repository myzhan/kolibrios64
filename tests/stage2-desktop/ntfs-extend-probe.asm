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
if defined NTFS_EXTEND_FAULT | defined NTFS_EXTEND_REOPEN
        mov     ebx,1
        lea     rsi,[large]
        mov     r9d,1019
        call    write
if defined NTFS_EXTEND_FAULT
        cmp     rax,-9
        jne     report
if defined NTFS_INDEX_WRITE_FAULT
        cmp     rdx,11                ; file bytes and new EOF reached disk
else
        cmp     rdx,5
end if
        jne     report
else
        cmp     rax,-5
        jne     report
        test    rdx,rdx
        jnz     report
        inc     ebx
        call    space
        cmp     rax,895*1024
        jne     report
        cmp     rdx,5120
        jne     report
if defined NTFS_INDEX_WRITE_FAULT
        inc     ebx
        lea     rdi,[large]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-9                ; mixed-sector INDX must fail validation
        jne     report
end if
end if
else
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .space
        inc     ebx
        mov     r9d,[rbp+8]
        call    write
        movsxd  rcx,dword [rbp+12]
        cmp     rax,rcx
        jne     report
        mov     ecx,11
        xor     r8d,r8d
        test    eax,eax
        cmovnz  ecx,r8d
        cmp     rdx,rcx
        jne     report
        add     rbp,16
        jmp     .next
.space:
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

write:
        mov     edi,MUTATE_WRITE_AT
        lea     rdx,[payload]
        mov     r10d,11
        mov     eax,11
        syscall
        ret

space:
        mov     esi,1
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,13
        syscall
        ret

cases:
        dq full
        dd 2064,-2
        dq tiny
        dd 2064,0
        dq zero
        dd 1089,0
        dq large
        dd 1019,0
        dq short_file
        dd 24,0
        dq reserve
        dd 210,0
        dq 0

tiny       db '1:/Grow/Tiny.bin',0
zero       db '1:/Grow/Zero.bin',0
large      db '1:/Grow/Large.bin',0
short_file db '1:/Grow/Short.bin',0
reserve    db '1:/Grow/Reserve.bin',0
full       db '2:/Grow/Tiny.bin',0
if defined NTFS_EXTEND_REOPEN
marker     db '0:/EXTOPEN.OK',0
else
marker     db '0:/NTEXT.OK',0
end if
payload    db 'NTFS-WRITE!'

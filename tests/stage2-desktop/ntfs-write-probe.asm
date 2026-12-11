use64
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
result  rb 1
tail_read rb 16
end virtual

start:
        xor     ebx,ebx
        lea     rbp,[cases]
.next:
        mov     rsi,[rbp]
        test    rsi,rsi
        jz      .finished
        inc     ebx
        mov     edi,MUTATE_WRITE_AT
        lea     rdx,[payload]
        mov     r10d,[rbp+16]
        mov     r9d,[rbp+8]
        mov     eax,11
        syscall
        movsxd  rcx,dword [rbp+12]
        cmp     rax,rcx
        jne     .report
        mov     ecx,[rbp+16]
        xor     r8d,r8d
        test    eax,eax
        cmovnz  ecx,r8d
        cmp     rdx,rcx
        jne     .report
        add     rbp,20
        jmp     .next
.finished:
if defined NTFS_DIRTY_REOPEN
        inc     ebx
        lea     rdi,[sparse]
        xor     esi,esi
        mov     eax,4                  ; read the file on the write-failed volume
        syscall
        test    rax,rax
        js      .report
        inc     ebx
        mov     r12d,eax
        mov     edi,r12d
        mov     esi,2596
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,2596
        jne     .report
        inc     ebx
        mov     edi,r12d
        lea     rsi,[tail_read]
        mov     edx,16
        mov     eax,5
        syscall
        cmp     rax,16
        jne     .report
        inc     ebx
        cmp     dword [tail_read],0x9291908f
        jne     .report
        cmp     qword [tail_read+4],0
        jne     .report
        cmp     dword [tail_read+12],0
        jne     .report
        mov     edi,r12d
        mov     eax,6
        syscall
end if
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
        macro write_case path, offset, status, length:payload_end-payload
                dq path
                dd offset,status,length
        end macro
if defined NTFS_WRITE_FAULT
        write_case sparse,2650,-9      ; block error before initialized-length publication
        write_case hello,3,-9          ; the affected volume remains write-failed
else if defined NTFS_DIRTY_REOPEN
        write_case sparse,2650,-5      ; the next boot sees the persisted dirty markers
else
        write_case hello,3,0
        write_case resident,363,0
        write_case runs,1019,0
        write_case sparse,2300,0
        write_case sparse,1020,-6       ; spans an allocated run and a hole
        write_case sparse,2650,0        ; initializes the tail in a listed extent
        write_case gap,2060,0           ; exposes a zero gap spanning a hole
        write_case runs,2040,-10        ; extends past EOF
        write_case dirty,3,-5
        write_case hibernated,3,-5
        write_case logfile,3,-3        ; metadata is hidden from user paths
        write_case private,3,-3
        write_case readonly,3,-5
        write_case hello,0,-6,0         ; timestamp-only request
end if
        dq 0

hello        db '1:/Hello.txt',0
resident     db '1:/Resident.bin',0
runs         db '1:/Runs.bin',0
sparse       db '1:/RESUME~1.BIN',0
gap          db '1:/Gap.bin',0
dirty        db '2:/Hello.txt',0
hibernated   db '3:/Hello.txt',0
logfile      db '1:/$LogFile',0
private      db '1:/$Extend/$Private',0
readonly     db '1:/ReadOnly.bin',0
if defined NTFS_DIRTY_REOPEN
marker       db '0:/NTREOPEN.OK',0
else
marker       db '0:/NTWRITE.OK',0
end if
payload      db 'NTFS-WRITE!'
payload_end:

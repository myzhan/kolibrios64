; Hold file descriptors across a removable-media change.
use64
include '../../user/common/console.inc'
include '../../user/common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

virtual at 0x100600000
record rb 64
end virtual

start:
        cld
        xor     ebx,ebx
        cmp     byte [rdi],'l'
        setz    bl                       ; both LUNs are removed
        cmp     byte [rdi],'c'
        jne     .open_primary
        mov     ebx,2                    ; only the card LUN is removed
.open_primary:
        lea     rdi,[device_path]
        call    open
        test    rax,rax
        js      fail
        mov     r12d,eax
        call    read_directory
        cmp     rax,32
        jne     fail
        cmp     byte [record+16],'1'
        jne     fail

        lea     rdi,[file_path]
        call    open
        test    rax,rax
        js      fail
        mov     r13d,eax
        call    read_file
        cmp     rax,1
        jne     fail
        cmp     byte [record],'A'
        jne     fail
        test    ebx,ebx
        jz      .armed
        lea     rdi,[peer_path]
        call    open
        test    rax,rax
        js      fail
        mov     r15d,eax
.armed:
        mov     edi,SYSTEM_NOTIFY
        lea     rsi,[armed]
        mov     edx,armed_bytes
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        mov     r14d,200
.wait:
        mov     esi,10
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        lea     rdi,[device_path]
        lea     rsi,[record]
        mov     eax,8                   ; SYS_STAT
        syscall
        cmp     rax,-3                   ; ENOENT
        je      .detached
        test    rax,rax
        jnz     fail
        dec     r14d
        jnz     .wait
        jmp     fail
.detached:
        call    read_directory
        cmp     rax,-9                   ; mapped I/O error
        jne     fail
        call    read_file
        cmp     rax,-9
        jne     fail
        test    ebx,ebx
        jz      .success
        mov     r13d,r15d
        call    read_file
        cmp     ebx,2
        je      .peer_present
        cmp     rax,-9
        jne     fail
        jmp     .success
.peer_present:
        cmp     rax,1
        jne     fail
        cmp     byte [record],'C'
        jne     fail
.success:
        xor     edi,edi
        jmp     exit

open:
        xor     esi,esi
        mov     eax,4
        syscall
        ret

read_directory:
        mov     edi,r12d
        lea     rsi,[record]
        mov     edx,32
        mov     eax,9                   ; SYS_READDIR
        syscall
        ret

read_file:
        mov     edi,r13d
        lea     rsi,[record]
        mov     edx,1
        mov     eax,5                   ; SYS_READ
        syscall
        ret

fail:
        mov     edi,1
exit:
        xor     eax,eax
        syscall
        ud2

if defined AHCI_ALIAS_PROBE
device_path db '/sd0',0
file_path   db '/sd0/1/USBTEST.TXT',0
peer_path   db '/sd1/1/USBTEST.TXT',0
armed       db 'SATA handles open'
else
device_path db '/usbhd0',0
file_path   db '/usbhd0/1/USBTEST.TXT',0
peer_path   db '/usbhd1/1/USBTEST.TXT',0
armed       db 'USB handles open'
end if
armed_bytes = $ - armed

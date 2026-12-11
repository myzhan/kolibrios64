; Keep descriptors open across an optical tray change.
use64
org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

include '../../user/common/events.inc'
include '../../user/common/dirent.inc'
SYS_EXIT = 0
SYS_OPEN = 4
SYS_READ = 5
SYS_SEEK = 7
SYS_STAT = 8
SYS_MUTATE = 11
SYS_SYSTEM = 13
FS_EIO = -9

virtual at 0x100600000
buffer rb UTF8_DIRENT_SIZE
end virtual

start:
        lea     r12,[ide_root]
        lea     r15,[ide_drive]
        lea     r13,[ide_old]
        lea     r14,[ide_new]
        cmp     byte [rdi],'t'
        cmove   r14,r13                 ; close the tray with the same disc
        cmp     byte [rdi],'s'
        jne     .open
        lea     r12,[sata_root]
        lea     r15,[sata_drive]
        lea     r13,[sata_old]
        lea     r14,[sata_new]
.open:
        mov     rdi,r15
        call    stat
        test    rax,rax
        jnz     fail
        test    byte [buffer+8],0x10
        jz      fail
        mov     rdi,r13
        call    open
        test    rax,rax
        js      fail
        mov     ebx,eax
        call    read_byte
        cmp     rax,1
        jne     fail
        mov     rdi,r12
        call    open
        test    rax,rax
        js      fail
        mov     ebp,eax
        call    readdir
        cmp     rax,UTF8_DIRENT_SIZE
        jne     fail
        lea     rsi,[held]
        call    mark
        mov     rdi,r13
        call    wait_missing
        lea     rsi,[empty]
        call    mark
.new:
        mov     rdi,r14
        call    stat
        test    rax,rax
        jz      .verify
        call    idle_tick
        jmp     .new
.verify:
        mov     edi,ebx
        xor     esi,esi
        xor     edx,edx
        mov     eax,SYS_SEEK
        syscall
        cmp     rax,FS_EIO
        jne     fail
        call    read_byte
        cmp     rax,FS_EIO
        jne     fail
        call    readdir
        cmp     rax,FS_EIO
        jne     fail
        mov     rdi,r14
        call    open
        test    rax,rax
        js      fail
        mov     ebx,eax
        call    read_byte
        cmp     rax,1
        jne     fail
        mov     al,'S'
        lea     rdx,[ide_new]
        cmp     r14,rdx
        je      .byte
        mov     al,'O'
.byte:
        cmp     [buffer],al
        jne     fail
        lea     rsi,[passed]
        call    mark
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

wait_missing:
        call    stat
        test    rax,rax
        jnz     .done
        call    idle_tick
        mov     rdi,r13
        jmp     wait_missing
.done:
        ret
stat:
        lea     rsi,[buffer]
        mov     eax,SYS_STAT
        syscall
        ret
open:
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        ret
read_byte:
        mov     edi,ebx
        lea     rsi,[buffer]
        mov     edx,1
        mov     eax,SYS_READ
        syscall
        ret
readdir:
        mov     edi,SYSTEM_READDIR_UTF8
        mov     esi,ebp
        lea     rdx,[buffer]
        mov     r10d,UTF8_DIRENT_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret
idle_tick:
        xor     edi,edi
        mov     esi,10
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret
fail:
        lea     rsi,[failed]
        call    mark
        mov     edi,1
        mov     eax,SYS_EXIT
        syscall
mark:
        xor     edi,edi
        lea     rdx,[marker]
        mov     r10d,1
        mov     eax,SYS_MUTATE
        syscall
        ret

ide_drive db '/cd0',0
ide_root db '/cd0/1',0
ide_old db '/cd0/1/NOTICE.TXT',0
ide_new db '/cd0/1/JOLIET.TXT',0
sata_drive db '/sr0',0
sata_root db '/sr0/1',0
sata_old db '/sr0/1/JOLIET.TXT',0
sata_new db '/sr0/1/NOTICE.TXT',0
held db '/HELD.TXT',0
empty db '/EMPTY.TXT',0
passed db '/SWAP.OK',0
failed db '/SWAP.ERR',0
marker db '1'

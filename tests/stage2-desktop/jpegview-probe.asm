; Exercise the byte-1 IPC launch protocol as a separate native client.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/process.inc'
include '../../user/common/events.inc'
include '../../user/common/system.inc'
include '../../user/common/screen.inc'

virtual at 0x100600000
queue rb IPC_MAX_BYTES
source rb 8192
end virtual

start:
        lea     rdi,[path]
        lea     rsi,[source]
        mov     edx,8192
        call    load_bounded
        test    rax,rax
        jle     quit
        mov     r12,rax
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[queue]
        mov     edx,IPC_MAX_BYTES
        mov     eax,10
        syscall
        test    rax,rax
        jnz     quit
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        lea     rsi,[app]
        lea     rdx,[args]
        mov     eax,10
        syscall
        test    rax,rax
        js      quit
        mov     r13,rdx
        mov     r14d,100
.retry:
        xor     edi,edi
        mov     esi,1
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     edi,PROCESS_IPC_SEND
        mov     rsi,r13
        lea     rdx,[source]
        mov     r10,r12
        mov     eax,10
        syscall
        cmp     eax,-7
        jne     .result
        dec     r14d
        jnz     .retry
.result:
        test    rax,rax
        jnz     quit
        mov     edi,EVENT_IPC
        mov     esi,500
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_IPC
        jne     quit
        lea     rsi,[queue]
        mov     eax,1
        xchg    eax,[rsi+IPC_LOCK]
        test    eax,eax
        jnz     quit
        add     rsi,IPC_HEADER
        cmp     [rsi+IPC_SENDER],r13
        jne     quit
        cmp     qword [rsi+IPC_LENGTH],8+128*128*3
        jne     quit
        add     rsi,IPC_DATA
        cmp     dword [rsi],128
        jne     quit
        cmp     dword [rsi+4],128
        jne     quit
        ; A flat wallpaper exposes exactly the returned BGR triple.
        add     rsi,8+3*(128*100+100)
        mov     byte [rsi+3],0
        mov     edi,SYSTEM_BACKGROUND
        mov     edx,1 or 1 shl 16
        mov     r10d,BACKGROUND_TILE
        mov     eax,SYS_SYSTEM
        syscall
quit:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
include '../../user/common/fileio.inc'
app db '/PROGRAMS/JPEGVIEW.BIN',0
path db '/P/D.JPEG',0
args db 1,'8192',0

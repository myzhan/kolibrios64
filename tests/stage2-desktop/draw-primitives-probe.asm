use64
include '../../user/common/window.inc'
include '../../user/common/screen.inc'
include '../../user/common/events.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
index rd 1
end virtual

start:
        mov     dword [index],-1
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,320 or (200 shl 16)
        mov     edx,110 or (110 shl 16)
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    rax,rax
        jnz     report
        lea     r15,[commands]
.next:
        mov     edi,[r15]
        test    edi,edi
        jz      .ok
        inc     dword [index]
        mov     esi,[r15+4]
        mov     edx,[r15+8]
        mov     r10d,[r15+12]
        mov     eax,13
        syscall
        add     r15,16
        test    rax,rax
        jz      .next
        jmp     report
.ok:
        mov     dword [index],-2
report:
        xor     edi,edi
        lea     rsi,[result]
        lea     rdx,[index]
        mov     r10d,4
        mov     eax,11
        syscall
.wait:
        mov     edi,EVENT_KEY
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .wait
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
result db '/RESULT.TXT',0
align 4
commands: ; The host appends an array of four-dword drawing requests.

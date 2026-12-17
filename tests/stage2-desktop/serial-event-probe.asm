; Test serial readiness without requiring any window or foreground focus.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/system.inc'
include '../../user/common/serial.inc'
include '../../user/common/events.inc'

if ~ definite PROBE_COM
        PROBE_COM = 2
end if
virtual at 0x100600000
stage   rb 1
buf     rb 4
end virtual

macro expect timeout,events
        mov     edi,EVENT_SERIAL_RX or EVENT_THREAD_MESSAGE
        mov     rsi,timeout
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,events
        jne     fail
end macro

start:
        mov     byte [stage],'X'
        cmp     byte [rdi],'c'
        je      competitor
        cmp     byte [rdi],'o'
        je      owner
        mov     byte [stage],'1'
        expect  1,0
        call    open
        expect  1,0
        mov     byte [stage],'A'
        call    report
        mov     byte [stage],'2'
        expect  800,EVENT_SERIAL_RX
        lea     rdx,[compete]
        call    spawn
        ; Neither waiting nor a different process can consume this byte.
        expect  0,EVENT_SERIAL_RX
        mov     r8d,SERIAL_READ
        lea     rdx,[buf]
        mov     r10d,1
        call    serial
        cmp     rax,1
        jne     fail
        cmp     byte [buf],'a'
        jne     fail
        expect  1,0
        mov     byte [stage],'B'
        call    report
        mov     byte [stage],'3'
        expect  800,EVENT_SERIAL_RX
        mov     r8d,SERIAL_PURGE
        mov     edx,SERIAL_PURGE_RX
        call    checked
        expect  1,0
        mov     byte [stage],'C'
        call    report
        mov     byte [stage],'4'
        expect  800,EVENT_SERIAL_RX
        mov     r8d,SERIAL_CLOSE
        call    checked
        expect  1,0
        mov     byte [stage],'5'
        lea     rdx,[own]
        call    spawn
        ; Spawn again to exercise process slot reuse with stale queue data.
        mov     byte [stage],'6'
        lea     rdx,[compete]
        call    spawn
        call    open
        expect  1,0
        mov     byte [stage],'P'
fail:
        call    report
        xor     edi,edi
        jmp     exit
competitor:
        expect  2,0
        mov     r8d,SERIAL_READ
        lea     rdx,[buf]
        mov     r10d,1
        call    serial
        cmp     rax,-3
        jne     fail
        jmp     success
owner:
        call    open
        expect  1,0
        mov     byte [stage],'D'
        call    report
        mov     byte [stage],'Y'
        expect  EVENT_FOREVER,EVENT_SERIAL_RX
success:
        mov     edi,42
exit:
        xor     eax,eax
        syscall
        ud2
open:
        mov     edx,115200
        mov     r10d,SERIAL_8N1
        mov     r8d,SERIAL_OPEN
checked:
        call    serial
        test    rax,rax
        jnz     fail
        ret
serial:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SERIAL
        mov     esi,PROBE_COM
        syscall
        ret
spawn:
        xor     edi,edi
        lea     rsi,[program]
        mov     eax,10
        syscall
        test    rax,rax
        jle     fail
        mov     rsi,rax
        mov     edi,11
        mov     eax,10
        syscall
        test    rax,rax
        jnz     fail
        cmp     rdx,42
        jne     fail
        ret
report:
        mov     eax,11
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        syscall
        ret
program db '/PROGRAMS/RUN.BIN',0
compete db 'c',0
own     db 'o',0
marker  db '/STAGE.TXT',0

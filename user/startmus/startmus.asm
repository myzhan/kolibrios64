; Native Startmus, with the original STARTMUS.ASM startup sequence.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/console.inc'
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'

start:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_SPEAKER_SEQUENCE
        lea     rsi,[melody]
        mov     edx,(melody_end - melody) / 3
        mov     r10d,SPEAKER_SEQUENCE_IF_IDLE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .failed
        mov     edi,PROC_SLEEP
        mov     esi,1000
        mov     eax,SYS_PROCESS
        syscall
        xor     edi,edi
        jmp     .exit
.failed:
        mov     edi,1
.exit:
        mov     eax,SYS_EXIT
        syscall

macro note duration, pitch
        db duration - 0x81
        if pitch = 0xff
                dw 0
        else
                local divisor
                load divisor word from divisors + ((pitch and 15) - 1) * 2
                dw divisor shr (pitch shr 4)
        end if
end macro

divisors dw 0x4742, 0x4342, 0x3f7c, 0x3bec, 0x388f, 0x3562
         dw 0x3264, 0x2f8f, 0x2ce4, 0x2a5f, 0x2802, 0x25bf

melody:
        note 0x90, 0x31
        note 0x90, 0x33
        note 0x90, 0x35
        note 0x90, 0x36
        note 0xa0, 0xff
        note 0xa0, 0x06
        note 0x90, 0xff
        note 0xa0, 0x06
        note 0x90, 0xff
        note 0x90, 0x33
        note 0x90, 0x35
        note 0x90, 0x37
        note 0x90, 0x38
        note 0xa0, 0xff
        note 0xa0, 0x18
        note 0x90, 0xff
        note 0xa0, 0x18
        note 0x90, 0xff
        note 0x90, 0x33
        note 0x90, 0x35
        note 0x90, 0x37
        note 0x90, 0x38
        note 0xa0, 0xff
        note 0x90, 0x33
        note 0x90, 0x35
        note 0x90, 0x37
        note 0x90, 0x38
        note 0xa0, 0xff
        note 0x90, 0x31
        note 0x90, 0x33
        note 0x90, 0x35
        note 0x90, 0x36
        note 0xa0, 0xff
        note 0xa0, 0x16
        note 0x90, 0xff
        note 0xa0, 0x16
melody_end:
assert (melody_end - melody) / 3 <= SPEAKER_SEQUENCE_LIMIT

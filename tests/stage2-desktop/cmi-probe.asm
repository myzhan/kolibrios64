; Drive the native PCM syscalls in the PCI audio register-model fixtures.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/system.inc'
include '../../user/common/events.inc'

start:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_PCM_VOLUME
        mov     esi, PCM_VOLUME_SET
        mov     edx, PCM_VOLUME_MAX
        xor     r10d, r10d
        syscall
if defined AC97_MIXER_CHECK
        ; Hardware attenuation must not alter samples in the DMA ring.
        ; One left step, two right steps. VIA links both channels.
        mov     ebx,0
.adjust:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_PCM_VOLUME
        mov     esi,PCM_MIXER_DOWN
        xor     edx,edx
        test    ebx,ebx
        setnz   dl
        syscall
        test    rax,rax
        js      fail
        inc     ebx
        cmp     ebx,3
        jb      .adjust
        mov     rdx,(29 shl 32) or 30
        cmp     rax,rdx
        je      .checked
        mov     rdx,(28 shl 32) or 28
        cmp     rax,rdx
        jne     fail
.checked:
end if
        lea     r12, [mono]
        mov     r13d, 2048
        mov     r14d, 1
        mov     r15d, 12
        call    play
        call    drain

        lea     r12, [fault]
        mov     r13d, 4096
        mov     r14d, 2
        mov     r15d, 1
        call    play
        mov     edi, SYSTEM_PCM_PENDING
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jg      fail
        lea     r12, [stereo]
        mov     r15d, 1
        call    play
        call    drain
        xor     edi, edi
        jmp     done
fail:
        mov     edi, 1
done:
        xor     eax, eax
        syscall

play:
        mov     ebx, 300
.try:
        mov     edi, SYSTEM_PCM_WRITE
        mov     rsi, r12
        mov     edx, r13d
        mov     r10d, r14d
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, r13d
        je      .next
        cmp     rax, -12
        jne     fail
        call    tick
        dec     ebx
        jnz     .try
        jmp     fail
.next:
        dec     r15d
        jnz     play
        ret

drain:
        mov     ebx, 300
.try:
        mov     edi, SYSTEM_PCM_PENDING
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jz      .done
        js      fail
        call    tick
        dec     ebx
        jnz     .try
        jmp     fail
.done:
        ret

tick:
        mov     eax, SYS_WAIT_EVENT
        xor     edi, edi
        mov     esi, 1
        syscall
        ret

mono   dw 1024 dup 0x21ab
fault  dd 1024 dup 0x11223344
stereo dd 1024 dup 0x1256fedc

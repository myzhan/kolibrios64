; Native user process and two child roles. QEMU's null input supplies silence.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/system.inc'
include '../../user/common/events.inc'
include '../../kernel/drivers/audio/capture-api.inc'

virtual at 0x100600000
samples rb PCM_CAPTURE_BYTES
stage db ?
end virtual

if ~ defined HDA_RECORD
        HDA_RECORD = 0
end if
if HDA_RECORD = 1
SOURCE = PCM_CAPTURE_LINE
OTHER = PCM_CAPTURE_MIC
else
SOURCE = PCM_CAPTURE_MIC
OTHER = PCM_CAPTURE_LINE
end if

start:
        cmp     byte [rdi],'c'
        je      competitor
        cmp     byte [rdi],'x'
        je      abandon
        mov     byte [stage],'A'
        mov     esi,PCM_CAPTURE_START
        mov     edx,8
        call    capture
        cmp     rax,-1
        jne     report
        call    stop
        cmp     rax,-5
        jne     report
if HDA_RECORD
        mov     byte [stage],'J'
        mov     esi,PCM_CAPTURE_START
        mov     edx,OTHER
        call    capture
        cmp     rax,-3
        jne     report
        call    play
end if
if HDA_RECORD = 3
        call    begin_record
        cmp     rax,-3
        jne     report
        jmp     success
end if
        mov     byte [stage],'B'
        call    begin_record
        test    rax,rax
        jnz     report
        call    begin_record
        cmp     rax,-12
        jne     report
if HDA_RECORD
        call    play
        mov     byte [stage],'L'
        mov     esi,PCM_CAPTURE_GAIN_CAPS
        call    capture
        test    rax,rax
        js      report
        test    eax,0fe808080h
        jnz     report
        movzx   ebp,ah                 ; maximum gain step
        test    ebp,ebp
        jz      report
        and     eax,7fh
        imul    ebx,eax,101h           ; startup at 0 dB
        mov     byte [stage],'M'
        call    get_gain
        cmp     rax,rbx
        jne     report
        mov     byte [stage],'N'
        lea     edx,[rbp+1]
        xor     r10d,r10d
        call    set_gain
        cmp     rax,-1
        jne     report
        mov     rdx,100000001h
        xor     r10d,r10d
        call    set_gain
        cmp     rax,-1
        jne     report
        mov     byte [stage],'O'
        mov     edx,ebp
        xor     r10d,r10d
        call    set_gain
        cmp     rax,rbp
        jne     report
        call    get_gain
        cmp     rax,rbp
        jne     report
else
        call    get_gain
        cmp     rax,-1                 ; AC97 operation set is unchanged
        jne     report
end if
        mov     byte [stage],'C'
        lea     rdx,[compete]
        call    child
        cmp     rdx,41
        jne     report
        mov     byte [stage],'D'
        mov     esi,PCM_CAPTURE_READ
        lea     rdx,[samples]
        mov     r10d,PCM_CAPTURE_BYTES-1
        call    capture
        cmp     rax,-1
        jne     report
        xor     edx,edx
        mov     r10d,PCM_CAPTURE_BYTES
        call    capture
        cmp     rax,-11
        jne     report
        xor     edi,edi
if HDA_RECORD
        mov     esi,100                ; miss a complete cyclic input ring
else
        mov     esi,20                 ; let all four valid descriptors drain
end if
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     ebp,36                 ; more than a complete BDL cycle
        call    record
        mov     byte [stage],'G'
        call    stop
        test    rax,rax
        jnz     report
        call    read
        cmp     rax,-5
        jne     report
if HDA_RECORD
        call    get_gain
        cmp     rax,-5
        jne     report
end if
        mov     byte [stage],'H'
        lea     rdx,[abandon_arg]
        call    child
        cmp     rdx,42
        jne     report
        mov     byte [stage],'I'
        mov     esi,PCM_CAPTURE_START
if HDA_RECORD
        mov     edx,SOURCE
else
        mov     edx,PCM_CAPTURE_LINE
end if
        call    capture
        test    rax,rax
        jnz     report
        mov     ebp,2
        call    record
        call    stop
        test    rax,rax
        jnz     report
if HDA_RECORD
        call    play
end if
success:
        mov     byte [stage],'P'
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
exit:
        xor     eax,eax
        syscall
        ud2

competitor:
        call    begin_record
        cmp     rax,-12
        jne     fail
        call    read
        cmp     rax,-5
        jne     fail
        call    stop
        cmp     rax,-5
        jne     fail
if HDA_RECORD
        call    get_gain
        cmp     rax,-5
        jne     fail
        xor     edx,edx
        xor     r10d,r10d
        call    set_gain
        cmp     rax,-5
        jne     fail
        mov     esi,PCM_CAPTURE_GAIN_CAPS
        call    capture
        cmp     rax,-5
        jne     fail
end if
        mov     edi,41
        jmp     exit
abandon:
        call    begin_record
        test    rax,rax
        jnz     fail
if HDA_RECORD
        xor     edx,edx
        mov     r10d,1
        call    set_gain
        cmp     rax,100h
        jne     fail
end if
        mov     edi,42                 ; deliberately exit without STOP
        jmp     exit
fail:
        mov     edi,1
        jmp     exit
child:
        xor     edi,edi
        lea     rsi,[program]
        mov     eax,10
        syscall
        test    rax,rax
        jle     report
        mov     rsi,rax
        mov     edi,11
        mov     eax,10
        syscall
        test    rax,rax
        jnz     report
        ret
record:
        mov     byte [stage],'E'
        lea     rdi,[samples]
        mov     ecx,PCM_CAPTURE_BYTES/4
        mov     eax,0x7e7e7e7e
        cld
        rep stosd
        mov     ebx,250
.wait:
        call    read
        test    rax,rax
        jnz     .check
        mov     eax,SYS_WAIT_EVENT
        xor     edi,edi
        mov     esi,1
        syscall
        dec     ebx
        jnz     .wait
        jmp     report
.check:
        cmp     rax,PCM_CAPTURE_BYTES
        jne     report
        mov     byte [stage],'F'
        lea     rdi,[samples]
        mov     ecx,PCM_CAPTURE_BYTES/4
        xor     eax,eax
        cld
        repe scasd
        jne     report
        dec     ebp
        jnz     record
        ret
if HDA_RECORD
play:
        mov     byte [stage],'K'
        lea     rdi,[samples]
        xor     eax,eax
        mov     ecx,PCM_CAPTURE_BYTES/4
        cld
        rep stosd
        mov     edi,SYSTEM_PCM_WRITE
        lea     rsi,[samples]
        mov     edx,PCM_CAPTURE_BYTES
        mov     r10d,2
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,PCM_CAPTURE_BYTES
        jne     report
        ret
end if
begin_record:
        mov     esi,PCM_CAPTURE_START
        mov     edx,SOURCE
        jmp     capture
get_gain:
        mov     esi,PCM_CAPTURE_GAIN_GET
        jmp     capture
set_gain:
        mov     esi,PCM_CAPTURE_GAIN_SET
        jmp     capture
stop:
        mov     esi,PCM_CAPTURE_STOP
        jmp     capture
read:
        mov     esi,PCM_CAPTURE_READ
        lea     rdx,[samples]
        mov     r10d,PCM_CAPTURE_BYTES
capture:
        mov     edi,SYSTEM_PCM_CAPTURE
        mov     eax,SYS_SYSTEM
        syscall
        ret
program db '/PROGRAMS/RECPROBE.BIN',0
compete db 'c',0
abandon_arg db 'x',0
marker db '/RECORD.TXT',0

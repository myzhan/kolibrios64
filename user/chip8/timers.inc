; Desktop only. The 100 Hz system clock also drives PIT speaker deadlines.
; Keep the fractional 60 Hz phase across writes to either CHIP-8 timer.
virtual at st_page_end
timer_origin rq 1
sound_notes rb 2*3
assert $ <= CHIP8_STATE_VA + 4096
end virtual

timer_start:
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     [timer_origin],rdx
        ret

timer_update:
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     rax,rdx
        sub     rax,[timer_origin]
        jz      .out
        mov     [timer_origin],rdx
        imul    rax,TIMER_HZ
        mov     ecx,[st_timer_acc]
        add     rax,rcx
        xor     edx,edx
        mov     ecx,TIMER_ACC_BASE
        div     rcx
        mov     [st_timer_acc],edx
        ; Saturating subtraction also handles a long deschedule.
        xor     edx,edx
        movzx   ecx,byte [st_delay]
        sub     rcx,rax
        cmovb   ecx,edx
        mov     [st_delay],cl
        movzx   ecx,byte [st_sound]
        sub     rcx,rax
        cmovb   ecx,edx
        mov     [st_sound],cl
.out:
        ret

; One FX18 update can last up to 425 centiseconds. The speaker driver
; accepts up to 255 per record. Never replace another process's sound.
sound_update:
        movzx   eax,byte [st_sound]
        test    eax,eax
        jz      .stop
        imul    eax,TIMER_ACC_BASE
        sub     eax,[st_timer_acc]
        add     eax,TIMER_HZ-1
        xor     edx,edx
        mov     ecx,TIMER_HZ
        div     ecx
        lea     rsi,[sound_notes]
        mov     edx,1
        cmp     eax,255
        jbe     .last
        mov     byte [rsi],255
        mov     word [rsi+1],CHIP8_DIVISOR
        sub     eax,255
        inc     edx
.last:
        lea     ecx,[rdx+rdx*2]
        mov     [rsi+rcx-3],al
        mov     word [rsi+rcx-2],CHIP8_DIVISOR
        mov     r10d,SPEAKER_SEQUENCE_BOUND
        mov     edi,SYSTEM_SPEAKER_SEQUENCE
        mov     eax,SYS_SYSTEM
        syscall
        ret
.stop:
        mov     edi,SYSTEM_SPEAKER_CONTROL
        mov     esi,SPEAKER_STOP
        mov     eax,SYS_SYSTEM
        syscall
        ret

CHIP8_DIVISOR = (1193182 + 220) / 440

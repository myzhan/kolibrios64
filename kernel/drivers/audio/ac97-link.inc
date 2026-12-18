; ICH, nForce and SiS primary codec startup. Follow ac97.asm init_codec:
; try a warm reset on a live link before cold reset, then reset and
; power the mixer before unmuting. All timer and semaphore waits are bounded.
; ac97_in/out use the full register address for ICH4+ MMIO controllers.
AC97_GLOB_CONTROL = 0x2c
AC97_GLOB_STATUS = 0x30
AC97_SEMAPHORE = 0x34
AC97_PRIMARY_READY = 0x100
AC97_CAP_HEADPHONE = 0x10

ac97_init_codec:
        app_enter
        mov     rdi,[ac97_bus]
        lea     rdx,[rdi+AC97_GLOB_STATUS]
        ac97_in  eax
        cmp     eax,-1
        je      .error
        test    eax,AC97_PRIMARY_READY
        jnz     .reset_codec
        lea     rdx,[rdi+AC97_GLOB_CONTROL]
        ac97_in  eax
        cmp     eax,-1
        je      .error
        test    al,2
        jz      .cold
        mov     eax,6
        ac97_out eax                     ; preserve cold-reset release, request warm reset
        call    ac97_wait_ready
        jnc     .reset_codec
.cold:
        lea     rdx,[rdi+AC97_GLOB_CONTROL]
        xor     eax,eax
        ac97_out eax
        mov     eax,100
        call    pcm_io_delay
        jc      .error
        lea     rdx,[rdi+AC97_GLOB_CONTROL]
        mov     eax,2
        ac97_out eax
        call    ac97_wait_ready
        jc      .error
.reset_codec:
        xor     ebx,ebx                  ; codec reset register
        call    ac97_codec_zero
        jc      .error
        mov     ebx,0x26                 ; power up DAC, ADC, mixer and voltage reference
        call    ac97_codec_zero
        jc      .error
        mov     esi,200
.wait_power:
        mov     eax,5000
        call    pcm_io_delay
        jc      .error
        call    ac97_codec_port
        jc      .error
        ac97_in  ax
        cmp     ax,0xffff
        je      .error
        and     eax,15
        cmp     eax,15
        je      .powered
        dec     esi
        jnz     .wait_power
        jmp     .error
.powered:
        lea     rdx,[rdi+AC97_GLOB_CONTROL]
        mov     eax,2                    ; 16-bit stereo and no AC-link interrupts
        ac97_out eax
        ; a5536/geode.c detects AD1819A by both vendor ID words.
        ; Other codecs, including those lacking an ID, use Extended Audio ID.
        mov     eax,0x7c
        call    ac97_link_read
        jc      .error
        xor     ebx,ebx
        cmp     ax,0x4144
        jne     .rate
        mov     eax,0x7e
        call    ac97_link_read
        jc      .error
        movzx   ebx,ax
        or      ebx,0x41440000
.rate:
        lea     rsi,[ac97_link_read]
        lea     rdi,[ac97_link_write]
        call    ac97_program_rate
        mov     rdi,[ac97_bus]
        test    eax,eax
        jnz     .error
.outputs:
        xor     ebx,ebx                  ; reset register reads back capabilities
        call    ac97_codec_port
        jc      .error
        ac97_in  ax
        cmp     ax,0xffff
        je      .error
        test    ax,AC97_CAP_HEADPHONE
        jz      .master
        mov     ebx,4                    ; auxiliary/headphone volume
        call    ac97_codec_zero
        jc      .error
.master:
        mov     ebx,2
        call    ac97_codec_zero      ; master volume
        jc      .error
        mov     ebx,0x18
        call    ac97_codec_zero      ; PCM volume
        jc      .error
        cmp     byte [ac97_sis],0
        je      .done
        call    ac97_sis_enable_analog
.done:
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; RDI = audio bus base. Wait for codec zero after releasing AC-link reset.
ac97_wait_ready:
        push    rbx
        sub     rsp,32
        mov     ebx,1000
.poll:
        lea     rdx,[rdi+AC97_GLOB_STATUS]
        ac97_in  eax
        cmp     eax,-1
        je      .error
        test    eax,AC97_PRIMARY_READY
        jnz     .ready
        mov     eax,1000
        call    pcm_io_delay
        jc      .error
        dec     ebx
        jnz     .poll
.error:
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp,[rsp+32]
        pop     rbx
        ret

; EBX = codec register offset. Keep the semaphore check next to mixer I/O.
ac97_codec_zero:
        sub     rsp,40
        call    ac97_codec_port
        jc      .out
        xor     eax,eax
        ac97_out ax
        clc
.out:
        lea     rsp,[rsp+40]
        ret

ac97_codec_port:
        sub     rsp,40
        mov     dword [rsp+32],100
.poll:
        mov     rdx,[ac97_bus]
        add     rdx,AC97_SEMAPHORE
        ac97_in  al
        test    al,1
        jz      .ready
        mov     eax,10
        call    pcm_io_delay
        jc      .out
        dec     dword [rsp+32]
        jnz     .poll
        stc
        jmp     .out
.ready:
        mov     rdx,[ac97_mix]
        add     rdx,rbx
        clc
.out:
        lea     rsp,[rsp+40]
        ret

; Adapt the ICH codec semaphore to the shared rate setup callbacks.
; Reacquire before each read or write, including the second half of RMW.
ac97_link_read:
        push    rbx
        sub     rsp,32
        mov     ebx,eax
        call    ac97_codec_port
        jc      .out
        ac97_in  ax
        clc
.out:
        lea     rsp,[rsp+32]
        pop     rbx
        ret

ac97_link_write:
        push    rbx
        sub     rsp,48
        mov     [rsp+32],ax
        shr     eax,16
        mov     ebx,eax
        call    ac97_codec_port
        jc      .out
        mov     ax,[rsp+32]
        ac97_out ax
        clc
.out:
        lea     rsp,[rsp+48]
        pop     rbx
        ret

; drivers/audio/codec.inc set_master_vol: each step attenuates both
; channels by 150 hundredths of a dB. EAX = steps below unity (0..31
; for physical codecs, up to 63 on QEMU). Keep mute and reserved
; bits intact. Mirror the master on a separate headphone amplifier.
ac97_set_attenuation:
        cmp     eax,63
        ja      .invalid
        imul    eax,eax,0x101
        lea     r8,[ac97_link_read]
        lea     r9,[ac97_link_write]
        jmp     ac97_set_stereo
.invalid:
        mov     eax,FS_EIO
        ret

; EAX = left attenuation in AH and right in AL, R8/R9 read/write the
; selected codec. The transports use the ac97_setup_playback contract.
ac97_set_stereo:
        app_enter
        test    eax,not 0x3f3f
        jnz     .error
        mov     r14,r8
        mov     r15,r9
        mov     ebx,eax
        xor     eax,eax
        call    r14
        jc      .error
        cmp     ax,0xffff
        je      .error
        mov     esi,eax
        mov     eax,2
        call    r14
        jc      .error
        cmp     ax,0xffff
        je      .error
        and     eax,0xc0c0
        or      eax,0x00020000
        or      eax,ebx
        mov     edi,eax
        test    esi,AC97_CAP_HEADPHONE
        jz      .master
        mov     eax,4
        call    r14
        jc      .error
        cmp     ax,0xffff
        je      .error
        movzx   ebp,ax
        and     eax,0xc0c0
        or      eax,0x00040000
        or      eax,ebx
        call    r15
        jc      .error
.master:
        mov     eax,edi
        call    r15
        jnc     .done
        ; The master write failed. Try to restore the
        ; previous headphone level before reporting the rejected change.
        test    esi,AC97_CAP_HEADPHONE
        jz      .error
        lea     eax,[rbp+0x00040000]
        call    r15
.error:
        mov     eax,FS_EIO
        jmp     .out
.done:
        xor     eax,eax
.out:
        app_leave
        ret

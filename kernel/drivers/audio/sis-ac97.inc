; SiS 7012 AC-link setup. Streaming reuses the ICH-compatible DMA queue.
AC97_SIS_7012 = 0x70121039
SIS_AC97_GLOB_CONTROL = 0x2c
SIS_AC97_GLOB_STATUS = 0x30
SIS_AC97_SEMAPHORE = 0x34
SIS_AC97_ANALOG = 0x4c
SIS_AC97_PRIMARY_READY = 0x100

ac97_sis_init_codec:
        app_enter
        mov     rdi,[ac97_bus]
        lea     rdx,[rdi+SIS_AC97_GLOB_STATUS]
        ac97_in  eax
        cmp     eax,-1
        je      .error
        test    eax,SIS_AC97_PRIMARY_READY
        jnz     .reset_codec
        lea     rdx,[rdi+SIS_AC97_GLOB_CONTROL]
        ac97_in  eax
        test    al,2
        jz      .cold
        mov     eax,6
        ac97_out eax                     ; preserve cold-reset release, request warm reset
        call    ac97_sis_wait_ready
        jnc     .reset_codec
.cold:
        lea     rdx,[rdi+SIS_AC97_GLOB_CONTROL]
        xor     eax,eax
        ac97_out eax
        mov     eax,100
        call    pcm_io_delay
        jc      .error
        lea     rdx,[rdi+SIS_AC97_GLOB_CONTROL]
        mov     eax,2
        ac97_out eax
        call    ac97_sis_wait_ready
        jc      .error
.reset_codec:
        xor     ebx,ebx                  ; codec reset register
        call    ac97_sis_codec_zero
        jc      .error
        mov     ebx,0x26                 ; power up DAC, ADC, mixer and voltage reference
        call    ac97_sis_codec_zero
        jc      .error
        mov     esi,200
.wait_power:
        mov     eax,5000
        call    pcm_io_delay
        jc      .error
        call    ac97_sis_codec_port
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
        lea     rdx,[rdi+SIS_AC97_GLOB_CONTROL]
        mov     eax,2                    ; 16-bit stereo and no AC-link interrupts
        ac97_out eax
        mov     ebx,2
        call    ac97_sis_codec_zero      ; master volume
        jc      .error
        mov     ebx,0x18
        call    ac97_sis_codec_zero      ; PCM volume
        jc      .error
        lea     rdx,[rdi+SIS_AC97_ANALOG]
        ac97_in  ax
        or      ax,1
        ac97_out ax
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; RDI = audio bus base. Wait for codec zero after releasing AC-link reset.
ac97_sis_wait_ready:
        push    rbx
        sub     rsp,32
        mov     ebx,1000
.poll:
        lea     rdx,[rdi+SIS_AC97_GLOB_STATUS]
        ac97_in  eax
        cmp     eax,-1
        je      .error
        test    eax,SIS_AC97_PRIMARY_READY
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
ac97_sis_codec_zero:
        sub     rsp,40
        call    ac97_sis_codec_port
        jc      .out
        xor     eax,eax
        ac97_out ax
        clc
.out:
        lea     rsp,[rsp+40]
        ret

ac97_sis_codec_port:
        sub     rsp,40
        mov     dword [rsp+32],100
.poll:
        lea     rdx,[rdi+SIS_AC97_SEMAPHORE]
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

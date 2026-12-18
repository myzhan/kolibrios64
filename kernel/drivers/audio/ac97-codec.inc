; FM801, VIA and EMU10K1X primary codec setup, based on drivers/audio/codec.inc.
; RSI reads EAX=register into AX. RDI writes EAX=(register << 16) | value.
; Both transports return CF on timeout. The caller has reset the link.
ac97_setup_playback:
        app_enter
        mov     eax,0x7c
        call    rsi
        jc      .missing
        test    ax,ax
        jz      .missing
        cmp     ax,0xffff
        je      .missing
        movzx   ebx,ax
        mov     eax,0x7e
        call    rsi
        jc      .missing
        cmp     ax,0xffff
        je      .missing
        shl     ebx,16
        mov     bx,ax
        mov     eax,0x00260000         ; power up DAC and analog mixer
        call    rdi
        jc      .missing
        call    ac97_program_rate
        test    eax,eax
        jnz     .missing
        ; codec.inc setup_codec unmutes CODEC_AUX_VOL before the master.
        ; Reset register bit 4 identifies the independent headphone amp.
        ; Leave vendor-specific uses of register 04h alone on other chips.
        xor     eax,eax
        call    rsi
        jc      .missing
        cmp     ax,0xffff
        je      .master
        test    ax,AC97_CAP_HEADPHONE
        jz      .master
        mov     eax,0x00040000
        call    rdi
        jc      .missing
.master:
        mov     eax,0x00020000         ; unmute master volume
        call    rdi
        jc      .missing
        mov     eax,0x00180808         ; unmute PCM at unity gain
        call    rdi
        jc      .missing
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; EBX = vendor ID pair. Shared by ICH, nForce, SiS, FM801 and VIA.
; The link is already powered. Never touch the output volumes here.
ac97_program_rate:
        app_enter
        ; AD1819A uses slot requests and PCM SR0 (a5536/geode.c).
        cmp     ebx,0x41445303
        jne     .generic
        mov     eax,0x74
        call    rsi
        jc      .missing
        cmp     ax,0xffff
        je      .missing
        movzx   eax,ax
        or      eax,0x00740008
        call    rdi
        jc      .missing
        mov     eax,(0x78 shl 16) or 48000
        jmp     .rate
.generic:
        mov     eax,0x28               ; extended audio ID, optional on AC'97 1.x
        call    rsi
        jc      .missing
        cmp     ax,0xffff
        je      .done
        test    al,1
        jz      .done                 ; fixed 48 kHz
        mov     eax,0x2a
        call    rsi
        jc      .missing
        cmp     ax,0xffff
        je      .missing
        and     eax,0xfffc             ; codec.inc setup_codec: clear DRA, set VRA
        or      eax,0x002a0001
        call    rdi
        jc      .missing
        mov     eax,(0x2c shl 16) or 48000
.rate:
        call    rdi
        jc      .missing
.done:
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

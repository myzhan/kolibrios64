; Analog CD input only. Digital audio from applications uses the PCM mixer.
; Read the hardware for every GET, including the readback following a SET.
pcm_cd_control:
        app_enter
        mov     r12,rcx
        mov     r13,rdx
        cmp     rcx,PCM_CD_GET
        je      .probe
        cmp     rcx,PCM_CD_SET
        jne     .invalid
        cmp     rdx,PCM_MIXER_MAX
        ja      .invalid
.probe:
        call    pcm_prepare
        test    eax,eax
        jnz     .error
        movzx   eax,byte [pcm_backend]
        cmp     eax,PCM_SB16
        je      .sb
        lea     r14,[ac97_link_read]
        lea     r15,[ac97_link_write]
        cmp     eax,PCM_AC97
        jne     .other
        ; QEMU hw/audio/ac97.c nam_writew leaves CD_Volume_Mute
        ; read-only at zero. Do not advertise it as a maximum volume.
        cmp     byte [ac97_qemu_ich],0
        jne     .missing
        jmp     .codec
.other:
        lea     r14,[fm801_codec_read]
        lea     r15,[fm801_codec_write]
        cmp     eax,PCM_FM801
        je      .codec
        lea     r14,[via_codec_read]
        lea     r15,[via_codec_write]
        cmp     eax,PCM_VIA_AC97
        je      .codec
        lea     r14,[emu_codec_read]
        lea     r15,[emu_codec_write]
        cmp     eax,PCM_EMU10K1X
        jne     .missing
.codec:
        mov     eax,0x12                ; AC97 CD volume
        call    r14
        jc      .io
        cmp     ax,0xffff
        je      .missing
        cmp     r12d,PCM_CD_GET
        je      .decode
        movzx   ebx,ax
        and     ebx,0x60e0              ; preserve reserved bits
        mov     eax,31
        sub     eax,r13d
        imul    eax,eax,0x101
        or      eax,ebx
        test    r13d,r13d
        jnz     .write
        or      eax,0x8000
.write:
        or      eax,0x00120000
        call    r15
        jc      .io
        mov     eax,0x12
        call    r14
        jc      .io
        cmp     ax,0xffff
        je      .io
.decode:
        test    ax,0x8000
        jnz     .muted
        and     eax,31
        xor     eax,31
        jmp     .finish
.muted:
        xor     eax,eax
        jmp     .finish
.sb:
        cmp     r12d,PCM_CD_GET
        je      .sb_read
        ; CT1745 left and right CD volume, five high bits per channel.
        movzx   edx,word [sb16_base]
        add     edx,4
        shl     r13d,3
        mov     al,0x36
        out     dx,al
        inc     edx
        mov     eax,r13d
        out     dx,al
        dec     edx
        mov     al,0x37
        out     dx,al
        inc     edx
        mov     eax,r13d
        out     dx,al
.sb_read:
        mov     al,0x36
        call    sb16_mixer_read
        movzx   eax,al
        shr     eax,3
.finish:
        cmp     r12d,PCM_CD_SET
        jne     .out
        inc     qword [pcm_volume_sequence]
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .error
.missing:
        mov     eax,APP_ENOENT
        jmp     .error
.io:
        mov     eax,FS_EIO
.error:
        cdqe
.out:
        app_leave
        ret

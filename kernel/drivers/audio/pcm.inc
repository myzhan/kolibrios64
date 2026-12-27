; Select one PCM output device and keep the stream on that adapter.
PCM_AC97 = 1
PCM_SB16 = 2
PCM_HDA = 3
PCM_ES137X = 4
PCM_CMI8X38 = 5
PCM_FM801 = 6
PCM_VIA_AC97 = 7
PCM_EMU10K1X = 8
PCM_GEODE = 9

pcm_prepare:
        cmp     byte [pcm_backend], 0
        jne     .ready
        call    ac97_init
        test    eax, eax
        jnz     .probe_hda
        mov     byte [pcm_backend], PCM_AC97
        ret
.probe_hda:
        push    rax
        call    hda_init
        pop     rdx
        test    eax,eax
        jz      .hda
        cmp     eax,APP_ENOENT
        cmove   eax,edx
        push    rax
        call    es137x_init
        pop     rdx
        test    eax,eax
        jz      .es137x
        cmp     eax,APP_ENOENT
        cmove   eax,edx
        push    rax
        call    cmi_init
        pop     rdx
        test    eax, eax
        jz      .cmi
        cmp     eax, APP_ENOENT
        cmove   eax, edx
        push    rax
        call    fm801_init
        pop     rdx
        test    eax, eax
        jz      .fm801
        cmp     eax, APP_ENOENT
        cmove   eax, edx
        push    rax
        call    via_init
        pop     rdx
        test    eax, eax
        jz      .via
        cmp     eax, APP_ENOENT
        cmove   eax, edx
        push    rax
        call    emu_init
        pop     rdx
        test    eax, eax
        jz      .emu
        cmp     eax, APP_ENOENT
        cmove   eax, edx
        push    rax
        call    geode_init
        pop     rdx
        test    eax,eax
        jz      .geode
        cmp     eax,APP_ENOENT
        cmove   eax,edx
        push    rax
        call    sb16_init
        pop     rdx
        test    eax, eax
        jz      .sb16
        cmp     eax, APP_ENOENT
        cmove   eax, edx                ; return the PCI error if no ISA card exists
        ret
.sb16:
        mov     byte [pcm_backend], PCM_SB16
        jmp     .ready
.es137x:
        mov     byte [pcm_backend], PCM_ES137X
        jmp     .ready
.cmi:
        mov     byte [pcm_backend], PCM_CMI8X38
        jmp     .ready
.fm801:
        mov     byte [pcm_backend], PCM_FM801
        jmp     .ready
.via:
        mov     byte [pcm_backend], PCM_VIA_AC97
        jmp     .ready
.emu:
        mov     byte [pcm_backend], PCM_EMU10K1X
        jmp     .ready
.geode:
        mov     byte [pcm_backend],PCM_GEODE
        jmp     .ready
.hda:
        mov     byte [pcm_backend], PCM_HDA
.ready:
        xor     eax, eax
        ret

; Return pending blocks and their owner in EAX and RDX respectively.
pcm_pending:
        cmp     byte [pcm_backend], PCM_AC97
        je      .ac97
        cmp     byte [pcm_backend], PCM_HDA
        je      .hda
        cmp     byte [pcm_backend], PCM_ES137X
        je      .es137x
        cmp     byte [pcm_backend], PCM_CMI8X38
        je      .cmi
        cmp     byte [pcm_backend], PCM_FM801
        je      .fm801
        cmp     byte [pcm_backend], PCM_VIA_AC97
        je      .via
        cmp     byte [pcm_backend], PCM_EMU10K1X
        je      .buffered_dma
        cmp     byte [pcm_backend], PCM_GEODE
        je      .buffered_dma
        cmp     byte [pcm_backend], PCM_SB16
        jne     .none
        call    sb16_pending
        mov     rdx, [sb16_owner]
        ret
.ac97:
        call    ac97_pending
        mov     rdx, [ac97_owner]
        ret
.hda:
        call    hda_pending
        mov     rdx, [hda_owner]
        ret
.es137x:
        call    es137x_pending
        mov     rdx, [es137x_owner]
        ret
.cmi:
        call    cmi_pending
        mov     rdx, [cmi_owner]
        ret
.fm801:
        call    fm801_pending
        mov     rdx, [fm801_owner]
        ret
.via:
        call    via_pending
        mov     rdx, [via_owner]
        ret
.buffered_dma:
        call    pcm_dma_pending
        mov     rdx,[pcm_dma_owner]
        ret
.none:
        xor     eax, eax
        xor     edx, edx
        ret

; Original DEV_GET_POS returns the offset inside the current playback
; block in stereo frames. Refresh the ring cursors before sampling them.
pcm_position:
        call    pcm_pending
        test    eax,eax
        jle     .out
        movzx   ecx,byte [pcm_backend]
        cmp     ecx,PCM_AC97
        je      .ich
        mov     eax,[hda_read_pos]
        cmp     ecx,PCM_HDA
        je      .bytes
        mov     eax,[es137x_play_pos]
        cmp     ecx,PCM_ES137X
        je      .bytes
        mov     eax,[cmi_play_pos]
        cmp     ecx,PCM_CMI8X38
        je      .bytes
        mov     eax,[fm801_play_pos]
        cmp     ecx,PCM_FM801
        je      .bytes
        mov     eax,[via_play_pos]
        cmp     ecx,PCM_VIA_AC97
        je      .bytes
        cmp     ecx,PCM_SB16           ; ISA exposes completed halves only
        je      .zero
        mov     eax,[pcm_dma_read_pos]
.bytes:
        shr     eax,2
        and     eax,1023
.out:
        ret
.ich:
        ; PICB is a remaining sample count on ICH and a byte count
        ; on SiS. Reject a mixed snapshot if CIV changed under us.
        mov     rdx,[ac97_bus]
        add     rdx,14h
        ac97_in al
        movzx   r8d,al
        cmp     r8d,AC97_SLOTS
        jae     .zero
        movzx   ecx,byte [ac97_sis]
        add     rdx,4
        sub     rdx,rcx
        sub     rdx,rcx
        ac97_in ax
        movzx   r9d,ax
        mov     rdx,[ac97_bus]
        add     rdx,14h
        ac97_in al
        cmp     al,r8b
        jne     .zero
        mov     rdx,[ac97_pages]
        movzx   eax,word [rdx+r8*8+4]
        sub     eax,r9d
        jbe     .zero
        inc     ecx
        shr     eax,cl
        and     eax,1023
        ret
.zero:
        xor     eax,eax
        ret

pcm_write:
        cmp     byte [pcm_backend], PCM_AC97
        je      ac97_write
        cmp     byte [pcm_backend], PCM_HDA
        je      hda_write
        cmp     byte [pcm_backend], PCM_ES137X
        je      es137x_write
        cmp     byte [pcm_backend], PCM_CMI8X38
        je      cmi_write
        cmp     byte [pcm_backend], PCM_FM801
        je      fm801_write
        cmp     byte [pcm_backend], PCM_VIA_AC97
        je      via_write
        cmp     byte [pcm_backend], PCM_EMU10K1X
        je      pcm_dma_write
        cmp     byte [pcm_backend], PCM_GEODE
        je      pcm_dma_write
        jmp     sb16_write

; Only the submitting process may discard its device queue.
pcm_stop:
        app_enter
        mov     r12, rcx
        call    pcm_pending
        test    rdx, rdx
        jz      .done
        cmp     rdx, r12
        jne     .busy
        cmp     byte [pcm_backend], PCM_AC97
        je      .ac97
        cmp     byte [pcm_backend], PCM_HDA
        je      .hda
        cmp     byte [pcm_backend], PCM_ES137X
        je      .es137x
        cmp     byte [pcm_backend], PCM_CMI8X38
        je      .cmi
        cmp     byte [pcm_backend], PCM_FM801
        je      .fm801
        cmp     byte [pcm_backend], PCM_VIA_AC97
        je      .via
        cmp     byte [pcm_backend], PCM_EMU10K1X
        je      .buffered_dma
        cmp     byte [pcm_backend], PCM_GEODE
        je      .buffered_dma
        call    sb16_stop
        mov     dword [sb16_queued], 0
        mov     dword [sb16_head], 0
        mov     qword [sb16_owner], 0
        jmp     .done
.ac97:
        mov     rdx, [ac97_bus]
        add     rdx, 0x1b
        xor     eax, eax
        ac97_out al
        mov     qword [ac97_owner], 0
        jmp     .done
.hda:
        mov     rdx, [hda_stream]
        mov     byte [rdx], 0
        mov     qword [hda_owner], 0
        jmp     .done
.es137x:
        call    es137x_stop
        jmp     .done
.cmi:
        call    cmi_stop
        jmp     .done
.fm801:
        call    fm801_stop
        jmp     .done
.via:
        call    via_stop
        jmp     .out
.buffered_dma:
        call    pcm_dma_stop
        jmp     .out
.done:
        xor     eax, eax
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
.out:
        app_leave
        ret

include 'volume.inc'

; The first valid START selects the same adapter used by playback. READ
; and STOP must never probe a device or change the selected backend.
pcm_capture_control:
        cmp     rdx,PCM_CAPTURE_START
        jne     .dispatch
        test    rcx,rcx
        jz      .dispatch
        cmp     r8,PCM_CAPTURE_MIC
        je      .probe
        cmp     r8,PCM_CAPTURE_LINE
        jne     .dispatch
.probe:
        push    rcx
        push    r8
        sub     rsp,40
        call    pcm_prepare
        add     rsp,40
        pop     r8
        pop     rcx
        xor     edx,edx
        test    eax,eax
        jnz     .out
.dispatch:
        cmp     byte [pcm_backend],PCM_HDA
        je      hda_capture_control
        jmp     ac97_capture_control
.out:
        ret

pcm_capture_release:
        cmp     byte [pcm_backend],PCM_HDA
        je      hda_capture_release
        jmp     ac97_capture_release

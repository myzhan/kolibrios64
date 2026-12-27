; Intel HDA 32-bit CODEC.INC snd_hda_enable_pin_sense and
; hdaudio.asm azx_update_rirb. One monitored jack per codec. Use a fixed
; six-bit tag rather than truncating a seven-bit node ID.
HDA_JACK_TAG = 1
HDA_GET_UNSOL = 0f0800h
HDA_SET_UNSOL = 070800h

; Leave polling enabled for immediate commands, tiny rings and codecs
; that cannot latch an unsolicited tag. The solicited command stream must
; have room to complete even when a pin event arrives in front of it.
hda_jack_subscribe:
        cmp     byte [hda_immediate],0
        jne     .done
        cmp     dword [hda_rirb_mask],15
        jb      .done
        cmp     dword [hda_jack_ctl],0
        je      .done
        cmp     dword [hda_speaker],0
        je      .done
        sub     rsp,40
        mov     ecx,[hda_headphone]
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .out
        test    al,80h                  ; AC_WCAP_UNSOL_CAP
        jz      .out
        mov     ecx,[hda_headphone]
        mov     edx,HDA_SET_UNSOL+80h+HDA_JACK_TAG
        call    hda_verb
        jc      .out
        mov     ecx,[hda_headphone]
        mov     edx,HDA_GET_UNSOL
        call    hda_verb
        jc      .out
        and     al,0bfh
        cmp     al,80h+HDA_JACK_TAG
        jne     .out
        or      dword [r14+8],100h       ; GCTL.UNSOL
        test    dword [r14+8],100h
        setnz   [hda_jack_unsol]
.out:
        add     rsp,40
.done:
        ret

; R14 = MMIO, R8D = accept a solicited reply. Preserve the caller's
; timeout counter ECX and the verb in R11D. Consume one bounded snapshot
; of the DMA ring. CF clear returns a reply from this codec only.
hda_rirb_scan:
        movzx   r10d,word [r14+58h]
        and     r10d,[hda_rirb_mask]
        test    byte [r14+5dh],4        ; RIRB overrun: response order lost
        jnz     .overrun
        mov     edx,[hda_rirb_read]
        cmp     edx,r10d
        je      .empty
        mov     byte [r14+5dh],1
        mov     r9,[hda_dma]
        lfence
.next:
        inc     edx
        and     edx,[hda_rirb_mask]
        mov     [hda_rirb_read],edx
        mov     eax,[r9+HDA_RIRB+rdx*8+4]
        and     eax,1fh
        test    al,10h
        jnz     .event
        test    r8d,r8d
        jz      .advance
        cmp     eax,[hda_codec]
        jne     .advance
        mov     eax,[r9+HDA_RIRB+rdx*8]
        clc
        ret
.event:
        and     eax,15
        ; A DP verb can drain a pending event from the analog codec.
        cmp     byte [hda_dp_busy],0
        je      .analog
        cmp     eax,[hda_dp_saved]
        jmp     .check
.analog:
        cmp     eax,[hda_codec]
.check:
        jne     .advance
        mov     eax,[r9+HDA_RIRB+rdx*8]
        shr     eax,26
        cmp     eax,HDA_JACK_TAG
        jne     .advance
        ; Defer verbs to desktop context. Several changes require one
        ; fresh physical sample, never a recursive verb from this loop.
        mov     byte [hda_jack_pending],1
.advance:
        cmp     edx,r10d
        jne     .next
.empty:
        stc
        ret
.overrun:
        mov     [hda_rirb_read],r10d
        mov     byte [r14+5dh],5
        mov     byte [hda_jack_pending],1
        stc
        ret

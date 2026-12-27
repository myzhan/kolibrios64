; As in hda_generic.inc parse_output_jack and CODEC.INC
; snd_hda_enable_pin_sense, request notifications per detectable output.
; Distinct six-bit tags double as mask bits without truncating a 7-bit NID.
HDA_JACK_TAG = 1
HDA_LINE_TAG = 2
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
        cmp     dword [hda_speaker],0
        je      .done
        sub     rsp,40
        cmp     dword [hda_jack_ctl],0
        je      .line
        mov     ecx,[hda_headphone]
        mov     edx,HDA_JACK_TAG
        call    .pin
.line:
        cmp     byte [hda_line_detect],0
        je      .enable
        mov     ecx,[hda_line_pin]
        mov     edx,HDA_LINE_TAG
        call    .pin
.enable:
        cmp     byte [hda_jack_unsol],0
        je      .out
        or      dword [r14+8],100h       ; GCTL.UNSOL, shared by both pins
        test    dword [r14+8],100h
        jnz     .out
        mov     byte [hda_jack_unsol],0
.out:
        add     rsp,40
.done:
        ret

; A failure here still permits the other output to use notifications.
.pin:
        sub     rsp,40
        mov     [rsp+32],ecx
        mov     [rsp+36],edx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .out
        test    al,80h                  ; AC_WCAP_UNSOL_CAP
        jz      .out
        mov     ecx,[rsp+32]
        mov     edx,[rsp+36]
        or      edx,HDA_SET_UNSOL+80h
        call    hda_verb
        jc      .out
        mov     ecx,[rsp+32]
        mov     edx,HDA_GET_UNSOL
        call    hda_verb
        jc      .out
        and     al,0bfh
        xor     al,80h                  ; must be enabled with the assigned tag
        cmp     al,[rsp+36]
        jne     .out
        or      [hda_jack_unsol],al
        jmp     .out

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
        je      .subscribed
        cmp     eax,HDA_LINE_TAG
        jne     .advance
.subscribed:
        test    [hda_jack_unsol],al
        jz      .advance
        ; Defer verbs to desktop context. Several changes require one
        ; fresh physical sample, never a recursive verb from this loop.
        or      [hda_jack_pending],al
.advance:
        cmp     edx,r10d
        jne     .next
.empty:
        stc
        ret
.overrun:
        mov     [hda_rirb_read],r10d
        mov     byte [r14+5dh],5
        mov     byte [hda_jack_pending],HDA_JACK_TAG or HDA_LINE_TAG
        stc
        ret

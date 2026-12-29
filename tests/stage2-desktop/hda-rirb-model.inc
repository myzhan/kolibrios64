
; Submit a real CORB entry to the fixture codec. A test may inject an
; asynchronous pin event in front of the solicited result of the verb.
hda_model_submit:
        cmp     byte [hda_model_submit_enabled],0
        je      .done
        mov     r9,[hda_dma]
        mov     eax,[r9+rcx*4]
        cmp     eax,300f0000h             ; root vendor query to DP codec 3
        je      hda_model_dp_reply
        mov     edx,eax
        and     edx,0fffffh
        shr     eax,20
        and     eax,0ffh
        mov     ecx,eax
        call    hda_model_verb
        jc      .done
        cmp     byte [hda_model_interleave],0
        je      .reply
        cmp     byte [hda_model_interleave],2
        jne     .event
        ; The sense reply is latched in EAX. The contact has changed
        ; again before that reply makes it into the response ring.
        xor     dword [hda_model_presence],80000000h
.event:
        mov     byte [hda_model_interleave],0
        push    rax
        call    hda_model_insert
        pop     rax
.reply:
        mov     edx,2
        jmp     hda_model_response_push
.done:
        ret

hda_model_insert:
        mov     eax,1 shl 26
        mov     edx,12h
hda_model_response_push:
        movzx   ecx,word [r14+58h]
        inc     ecx
        and     ecx,[hda_rirb_mask]
        mov     r9,[hda_dma]
        mov     [r9+HDA_RIRB+rcx*8],eax
        mov     [r9+HDA_RIRB+rcx*8+4],edx
        mov     [r14+58h],cx
        ret

hda_model_unsol_test:
        app_enter
        mov     byte [hda_immediate],0
        mov     byte [hda_model_submit_enabled],1
        mov     word [r14+58h],0
        mov     byte [r14+5dh],0
        mov     dword [hda_rirb_read],0
        mov     dword [hda_corb_mask],15
        mov     dword [hda_rirb_mask],15
        mov     dword [hda_model_speaker_default],0100000h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],40000000h
        mov     dword [hda_model_vendor],10ec0235h
        mov     dword [hda_model_pins],0
        mov     byte [hda_model_unsol],2   ; ignores SET_UNSOL
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],0
        jne     .fail
        test    dword [r14+8],100h
        jnz     .fail
        mov     bl,[hda_model_reads]
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     bl,[hda_model_reads]
        je      .fail
        mov     byte [hda_model_unsol],1
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],1
        jne     .fail
        cmp     byte [hda_model_latch],81h
        jne     .fail
        test    dword [r14+8],100h
        jz      .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Neither the old timer nor another codec/tag should cause a
        ; presence read once the codec accepts the notification tag.
        mov     bl,[hda_model_reads]
        mov     eax,1 shl 26
        mov     edx,13h
        call    hda_model_response_push
        mov     eax,2 shl 26
        mov     edx,12h
        call    hda_model_response_push
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     bl,[hda_model_reads]
        jne     .fail
        ; Wrap RIRB at entry 15. The event is not an answer to the
        ; current verb and should be acted on only after it completes.
        mov     dword [hda_rirb_read],14
        mov     word [r14+58h],14
        mov     byte [hda_model_interleave],1
        mov     dword [hda_model_presence],80000000h
        mov     ecx,1
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jc      .fail
        cmp     eax,00020005h
        jne     .fail
        cmp     dword [hda_rirb_read],0
        jne     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        call    hda_model_insert
        call    hda_jack_service
        inc     bl
        cmp     bl,[hda_model_reads]
        jne     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        call    hda_model_confirm
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        ; As on the NEC8 ALC235, one primary output and a detectable
        ; headphone jack, with no separate line jack to sample. During
        ; unplug confirmation a reinsertion tag precedes the old reply.
        cmp     dword [hda_line_pin],0
        jne     .fail
        mov     bl,[hda_model_writes]
        mov     dword [hda_model_presence],0
        call    hda_model_insert
        call    hda_jack_service
        cmp     byte [hda_jack_candidate],1
        jne     .fail
        mov     byte [hda_model_interleave],2
        call    hda_model_confirm
        cmp     byte [hda_jack_pending],HDA_JACK_TAG
        jne     .fail
        cmp     byte [hda_jack_candidate],0
        jne     .fail
        cmp     byte [hda_jack_active],2
        jne     .stale
        cmp     bl,[hda_model_writes]
        jne     .fail
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     byte [hda_jack_pending],0
        jne     .fail
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        ; Simulate ring overflow and an output mute failure. No reliable
        ; tag survived. Re-sample and retry only after the retry delay.
        mov     dword [hda_model_presence],0
        mov     byte [hda_model_fail_disable],1
        mov     byte [r14+5dh],4
        call    hda_jack_service
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        call    hda_model_confirm
        cmp     word [hda_model_pins],0c040h
        jne     .fail
        mov     byte [hda_model_fail_disable],0
        call    hda_jack_service
        cmp     word [hda_model_pins],0c040h
        jne     .fail
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Symmetric bounce on insertion. The device is unplugged before
        ; the second positive result, so the speaker must remain live.
        mov     bl,[hda_model_writes]
        mov     dword [hda_model_presence],80000000h
        call    hda_model_insert
        call    hda_jack_service
        cmp     byte [hda_jack_candidate],2
        jne     .fail
        mov     byte [hda_model_interleave],2
        call    hda_model_confirm
        cmp     byte [hda_jack_active],1
        jne     .stale
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     bl,[hda_model_writes]
        jne     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        mov     dword [hda_model_vendor],0
        xor     eax,eax
        jmp     .out
.stale:
        lea     rsi,[.msg]
        call    com1_puts
        mov     eax,[hda_model_pins]
        call    com1_puthex
.fail:
        mov     eax,1
.out:
        app_leave
        ret
.msg    db 'HDA stale headphone reply changed pins ',0

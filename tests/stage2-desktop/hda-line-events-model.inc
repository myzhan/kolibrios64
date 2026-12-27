; One RIRB shared by a display codec at CAD 3 and analog codec at CAD 2.
; Interleave a foreign HP tag and a real Line Out event before the reply.
hda_model_dp_reply:
        mov     eax,1 shl 26
        mov     edx,13h
        call    hda_model_response_push
        call    hda_model_line_insert
        mov     eax,8086280bh
        mov     edx,3
        jmp     hda_model_response_push

hda_model_line_insert:
        mov     eax,2 shl 26
        mov     edx,12h
        jmp     hda_model_response_push

hda_model_line_events:
        app_enter
        mov     ebp,1
        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],0
        mov     dword [hda_model_extra_widget],0400180h
        mov     dword [hda_model_extra_caps],1001ch
        mov     dword [hda_model_presence],0
        mov     dword [hda_model_line_presence],0
        mov     byte [hda_model_trigger_required],0
        mov     byte [hda_model_unsol],1
        mov     byte [hda_model_latch],0
        and     dword [r14+8],not 100h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],3
        jne     .fail
        cmp     byte [hda_model_latch],81h
        jne     .fail
        cmp     byte [hda_line_latch],82h
        jne     .fail
        test    dword [r14+8],100h
        jz      .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        ; A coincidental tag 3 is not a combined HP + Line Out event.
        mov     bl,[hda_model_line_reads]
        mov     eax,3 shl 26
        mov     edx,12h
        call    hda_model_response_push
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     bl,[hda_model_line_reads]
        jne     .fail

        ; Real DP address handoff, command submission and ring wrap.
        ; Keep the fixture BAR in R14 while the command is outstanding.
        inc     ebp
        mov     r12,r14
        mov     dword [hda_rirb_read],14
        mov     word [r14+58h],14
        lea     rax,[hda_line_stream]
        mov     byte [rax],2
        mov     [hda_stream],rax
        mov     qword [hda_owner],42
        mov     dword [hda_model_line_presence],80000000h
        call    hda_dp_begin
        mov     r14,r12
        mov     dword [hda_codec],3
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER
        call    hda_verb
        call    hda_dp_end
        jc      .fail
        cmp     eax,8086280bh
        jne     .fail
        cmp     dword [hda_codec],2
        jne     .fail
        cmp     byte [hda_jack_pending],2
        jne     .fail
        cmp     dword [hda_rirb_read],1
        jne     .fail
        call    hda_model_line_insert
        call    hda_jack_service
        inc     bl
        cmp     bl,[hda_model_line_reads]
        jne     .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail

        ; Simultaneous events must not send headphone audio to either
        ; other pin. A missed line event is recovered by the watchdog.
        inc     ebp
        mov     dword [hda_model_presence],80000000h
        mov     dword [hda_model_line_presence],0
        call    hda_model_insert
        call    hda_model_line_insert
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        call    hda_model_insert
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],40h
        jne     .fail
        mov     dword [hda_model_line_presence],80000000h
        add     dword [r14+30h],HDA_JACK_WATCHDOG
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        cmp     qword [hda_owner],42
        jne     .fail
        cmp     byte [hda_line_stream],2
        jne     .fail
        cmp     byte [hda_model_dac_tag],10h
        jne     .fail
        mov     qword [hda_owner],0
        mov     qword [hda_stream],0

        ; Ignored line SET, stale tag 1. Its notification must not
        ; trigger a read, but the 100 ms safety poll must still switch.
        inc     ebp
        mov     byte [hda_line_latch],81h
        mov     byte [hda_line_ignore],1
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],1
        jne     .fail
        mov     dword [hda_model_line_presence],0
        mov     bl,[hda_model_line_reads]
        call    hda_model_line_insert
        call    hda_jack_service
        cmp     bl,[hda_model_line_reads]
        jne     .fail
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],40h
        jne     .fail

        ; Reverse the failure. The line tag works immediately and HP
        ; insertion must still take priority after the fallback interval.
        inc     ebp
        mov     byte [hda_line_ignore],0
        mov     byte [hda_model_latch],0
        mov     byte [hda_model_unsol],2
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],2
        jne     .fail
        mov     dword [hda_model_line_presence],80000000h
        call    hda_model_line_insert
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],0c000h
        jne     .fail

        ; The line jack is the only detector. Finally disable presence
        ; in its firmware descriptor and ensure no new SET is issued.
        inc     ebp
        mov     dword [hda_model_headphone_default],40200000h
        mov     dword [hda_model_pins],0
        and     dword [r14+8],not 100h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],2
        jne     .fail
        test    dword [r14+8],100h
        jz      .fail
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        mov     dword [hda_model_line_presence],0
        call    hda_model_line_insert
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],40h
        jne     .fail
        cmp     byte [hda_line_sets],4
        jne     .fail
        mov     dword [hda_model_extra_default],100h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_unsol],0
        jne     .fail
        cmp     byte [hda_line_sets],4
        jne     .fail
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_line_error]
        call    com1_puts
        mov     eax,ebp
        call    com1_puthex
        mov     eax,[hda_model_pins]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_line_error db 'HDA line event case/pins ',0

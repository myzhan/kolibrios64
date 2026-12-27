; Advance the codec clock only. No sleeps or host timing assumptions.
hda_model_change:
        call    hda_jack_poll
hda_model_confirm:
        add     dword [r14+30h],HDA_JACK_CONFIRM
        jmp     hda_jack_service

hda_model_line_trigger:
        inc     byte [hda_model_line_triggers]
        test    byte [hda_model_extra_caps],2
        jz      .error
        xor     eax,eax
        ret
.error:
        stc
        ret

hda_model_line_sense:
        inc     byte [hda_model_line_reads]
        cmp     byte [hda_model_line_event],0
        je      .read
        mov     byte [hda_model_line_event],0
        mov     byte [hda_model_interleave],1
        mov     dword [hda_model_presence],80000020h
.read:
        mov     eax,[hda_model_line_presence]
        clc
        ret

; Continue with the subscribed two-pin codec and a verified speaker.
hda_model_stable_test:
        app_enter
        mov     ebp,1
        mov     bl,[hda_model_writes]
        mov     bh,[hda_model_reads]
        mov     dword [hda_model_presence],80000000h
        ; Drop the notification entirely. Cross WALLCLK wrap during
        ; confirmation and queue duplicate tags one tick too early.
        mov     dword [r14+30h],-HDA_JACK_WATCHDOG-100
        mov     dword [hda_jack_polled],-HDA_JACK_WATCHDOG-100
        add     dword [r14+30h],HDA_JACK_WATCHDOG-1
        call    hda_jack_service
        cmp     bh,[hda_model_reads]
        jne     .fail
        inc     dword [r14+30h]
        call    hda_jack_service
        inc     bh
        cmp     bh,[hda_model_reads]
        jne     .fail
        call    hda_model_insert
        call    hda_model_insert
        add     dword [r14+30h],HDA_JACK_CONFIRM-1
        call    hda_jack_service
        cmp     bh,[hda_model_reads]
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        inc     dword [r14+30h]
        call    hda_jack_service
        cmp     word [hda_model_pins],0c000h
        jne     .fail

        ; A false unplug must never enable the speaker, even temporarily.
        inc     ebp
        mov     bl,[hda_model_writes]
        mov     dword [hda_model_presence],0
        call    hda_model_insert
        call    hda_jack_service
        mov     dword [hda_model_presence],80000000h
        call    hda_model_confirm
        cmp     bl,[hda_model_writes]
        jne     .fail
        cmp     byte [hda_jack_candidate],0
        jne     .fail

        ; Both removable outputs now advertise trigger and impedance.
        inc     ebp
        mov     byte [hda_model_trigger_required],2
        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_extra_default],0
        mov     dword [hda_model_extra_widget],0400100h
        mov     dword [hda_model_extra_caps],1001fh
        mov     dword [hda_model_presence],0
        mov     dword [hda_model_line_presence],0
        mov     byte [hda_model_triggers],0
        mov     byte [hda_model_line_triggers],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        mov     bl,[hda_model_writes]
        mov     bh,[hda_model_line_reads]
        mov     dword [hda_model_presence],-1
        call    hda_model_insert
        call    hda_jack_service
        mov     dword [hda_model_presence],7fffffffh
        call    hda_model_confirm
        mov     dword [hda_model_presence],80000020h
        call    hda_model_confirm
        cmp     byte [hda_model_triggers],2
        jne     .fail
        cmp     bh,[hda_model_line_reads]
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        call    hda_model_confirm
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        cmp     byte [hda_model_triggers],3
        jne     .fail

        ; An incomplete line result must not send HP audio to the speaker.
        inc     ebp
        mov     bl,[hda_model_writes]
        mov     dword [hda_model_presence],0
        mov     dword [hda_model_line_presence],7fffffffh
        call    hda_model_insert
        call    hda_jack_service
        mov     dword [hda_model_line_presence],800003e8h
        call    hda_model_confirm
        cmp     byte [hda_model_line_triggers],2
        jne     .fail
        cmp     byte [hda_model_triggers],4
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        ; Line bounces to absent. Confirming the old candidate would
        ; incorrectly release one of the two muted outputs.
        mov     dword [hda_model_line_presence],0
        call    hda_model_confirm
        cmp     bl,[hda_model_writes]
        jne     .fail
        mov     byte [hda_model_line_event],1
        call    hda_model_confirm
        cmp     bl,[hda_model_writes]
        jne     .fail
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     bl,[hda_model_writes]
        jne     .fail

        ; Exhaust the GET budget during confirmation. A fresh trigger
        ; and two new consistent samples are needed after the backoff.
        inc     ebp
        mov     dword [hda_model_presence],0
        mov     dword [hda_model_line_presence],800003e8h
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        mov     dword [hda_model_line_presence],-1
        call    hda_model_confirm
        mov     bh,[hda_model_line_triggers]
        mov     sil,[hda_model_line_reads]
        repeat HDA_SENSE_RECHECKS
                call    hda_model_confirm
                inc     sil
        end repeat
        cmp     bh,[hda_model_line_triggers]
        jne     .fail
        cmp     sil,[hda_model_line_reads]
        jne     .fail
        mov     dword [hda_model_line_presence],800003e8h
        add     dword [r14+30h],HDA_JACK_INTERVAL-1
        call    hda_jack_service
        cmp     sil,[hda_model_line_reads]
        jne     .fail
        inc     dword [r14+30h]
        call    hda_jack_service
        inc     bh
        cmp     bh,[hda_model_line_triggers]
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail

        ; HP wins even when the line measurement is still busy. Do not
        ; finish the stale line request or touch the speaker in between.
        inc     ebp
        mov     bl,[hda_model_writes]
        mov     dword [hda_model_line_presence],7fffffffh
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     byte [hda_sense_nid],6
        jne     .fail
        mov     bh,[hda_model_line_reads]
        mov     dword [hda_model_presence],80000020h
        call    hda_model_insert
        call    hda_model_confirm
        cmp     bl,[hda_model_writes]
        jne     .fail
        call    hda_model_confirm
        cmp     bh,[hda_model_line_reads]
        jne     .fail
        cmp     dword [hda_model_pins],0c000h
        jne     .fail

        ; Reprobe during a deferred HP GET. A trigger-only pin has no
        ; defined impedance field. Its new Execute must not be skipped.
        inc     ebp
        mov     dword [hda_model_presence],-1
        call    hda_model_insert
        call    hda_jack_service
        cmp     byte [hda_sense_nid],5
        jne     .fail
        mov     bh,[hda_model_triggers]
        mov     byte [hda_model_trigger_required],1
        mov     byte [hda_model_unsol],0
        mov     dword [hda_model_extra_default],40000000h
        mov     dword [hda_model_presence],7fffffffh
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        inc     bh
        cmp     bh,[hda_model_triggers]
        jne     .fail
        cmp     byte [hda_jack_unsol],0
        jne     .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_stable_error]
        call    com1_puts
        mov     eax,ebp
        call    com1_puthex
        mov     eax,[hda_model_pins]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_stable_error db 'HDA stable case/pins ',0

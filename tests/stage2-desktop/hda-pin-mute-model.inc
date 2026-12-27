; Mono speaker 4, stereo headphone 5 and undetectable stereo line 6.
; The three independent output amps share one stereo DAC.
hda_model_pin_mute_test:
        app_enter
        mov     byte [hda_model_pin_amps],1
        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],100h
        mov     dword [hda_model_extra_caps],10018h
        mov     dword [hda_model_extra_widget],040010dh
        mov     dword [hda_model_presence],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pin_gain],000b8b0bh
        jne     .fail
        cmp     byte [hda_jack_active],5
        jne     .fail
        mov     ebp,[hda_model_amp_writes]

        ; A headphone amp that only unmuted the left channel is not ready.
        mov     dword [hda_model_presence],80000000h
        mov     byte [hda_model_stuck_right],5
        call    hda_model_change
        cmp     byte [hda_jack_retry],1
        jne     .fail
        cmp     dword [hda_model_pins],00c00040h
        jne     .fail
        cmp     dword [hda_model_pin_gain],000b8b0bh
        jne     .fail
        mov     byte [hda_model_stuck_right],0

        ; A speaker ignoring SET_PIN must stay muted. Finish disabling
        ; line out too, but do not publish the route until verified.
        mov     byte [hda_model_ignore_pin],4
        call    hda_jack_poll
        cmp     dword [hda_model_pins],00c00040h
        jne     .fail
        cmp     dword [hda_model_pin_gain],008b8b8bh
        jne     .fail
        cmp     byte [hda_jack_active],0
        jne     .fail
        cmp     byte [hda_jack_retry],1
        jne     .fail
        cmp     ebp,[hda_model_amp_writes]
        jne     .fail
        mov     byte [pcm_volume_mute],1
        call    hda_mute_tick
        cmp     dword [hda_model_pin_gain],008b8b8bh
        jne     .fail
        mov     byte [pcm_volume_mute],0
        call    hda_mute_tick
        cmp     dword [hda_model_pin_gain],008b8b8bh
        jne     .fail
        cmp     byte [hda_model_amp_gain],17h
        jne     .fail
        mov     byte [hda_model_ignore_pin],0
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        cmp     byte [hda_jack_active],2
        jne     .fail

        ; An invalid snapshot on activation must keep the old headphone
        ; path alive and the unverified speaker amp muted.
        mov     dword [hda_model_presence],0
        mov     byte [hda_model_bad_read],4
        call    hda_model_change
        cmp     byte [hda_jack_active],0
        jne     .fail
        cmp     word [hda_model_pin_gain],0b8bh
        jne     .fail
        cmp     byte [hda_model_pins+1],0c0h
        jne     .fail
        mov     byte [hda_model_bad_read],0
        mov     byte [pcm_volume_mute],1
        call    hda_mute_tick
        call    hda_jack_poll
        cmp     byte [hda_jack_active],5
        jne     .fail
        cmp     dword [hda_model_pin_gain],008b8b8bh
        jne     .fail
        mov     byte [pcm_volume_mute],0
        call    hda_mute_tick
        cmp     dword [hda_model_pin_gain],000b8b0bh
        jne     .fail

        ; Losing an amp response cannot block either pin or its rollback.
        mov     dword [hda_model_presence],80000000h
        mov     byte [hda_model_amp_timeout],4
        mov     bl,[hda_model_writes]
        call    hda_model_change
        add     bl,6
        cmp     bl,[hda_model_writes]
        jne     .fail
        cmp     dword [hda_model_pins],00c00040h
        jne     .fail
        cmp     dword [hda_model_pin_gain],008b8b0bh
        jne     .fail
        cmp     byte [hda_jack_retry],1
        jne     .fail
        mov     byte [hda_model_amp_timeout],0
        call    hda_jack_poll
        cmp     dword [hda_model_pin_gain],008b0b8bh
        jne     .fail
        cmp     byte [hda_jack_retry],0
        jne     .fail
        mov     byte [hda_model_pin_amps],0
        mov     dword [hda_model_presence],0
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,1
.out:
        app_leave
        ret


; Exercise the real GET/SET_POWER verbs through the emulated immediate
; command interface. Replace only the delay so stuck-D3 tests run quickly.
hda_model_power_delay:
        cmp     eax,10000
        je      .hold
        cmp     eax,1000
        jne     .error
        inc     dword [hda_model_power_ticks]
        cmp     byte [hda_model_power_mode],4
        je      .error
        clc
        ret
.hold:
        inc     dword [hda_model_power_hold]
        clc
        ret
.error:
        stc
        ret

hda_model_power_test:
        app_enter
        cmp     dword [hda_model_power_hold],0
        jne     .fail
        mov     dword [hda_model_speaker_default],0100000h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],40000000h
        mov     dword [hda_model_vendor],14f10001h
        mov     dword [hda_model_power_reads],0
        mov     dword [hda_model_power_writes],0
        mov     byte [hda_model_power_mode],3
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_power_ticks],2
        jne     .fail
        cmp     dword [hda_model_power_hold],1
        jne     .fail
        ; AFG 1, DAC 2, selector 3 and pin 5. Pin 4 has no power verb.
        cmp     dword [hda_model_power_writes],02eh
        jne     .fail
        mov     dword [hda_model_power_writes],0
        mov     dword [hda_capture_adc],2
        mov     dword [hda_input_widget],3
        mov     dword [hda_capture_pin],5
        call    hda_power_input
        jc      .fail
        cmp     dword [hda_model_power_writes],02ch
        jne     .fail
        mov     dword [hda_model_power_writes],0
        mov     dword [hda_input_widget],0
        mov     dword [hda_capture_pin],4
        call    hda_power_input
        jc      .fail
        cmp     dword [hda_model_power_writes],4
        jne     .fail

        mov     dword [hda_model_power_ticks],0
        mov     dword [hda_model_power_reads],0
        mov     dword [hda_model_power_writes],0
        mov     dword [hda_model_vendor],0
        mov     byte [hda_model_power_mode],1
        mov     bl,[hda_model_writes]
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     dword [hda_model_power_ticks],499
        jne     .fail
        cmp     dword [hda_model_power_reads],500
        jne     .fail
        cmp     dword [hda_model_power_writes],2
        jne     .fail
        cmp     bl,[hda_model_writes]    ; no route while AFG is unready
        jne     .fail
        mov     byte [hda_model_power_mode],2
        call    hda_power_input
        jnc     .fail
        cmp     dword [hda_model_power_reads],501
        jne     .fail
        cmp     dword [hda_model_power_ticks],499
        jne     .fail
        mov     byte [hda_model_power_mode],4
        mov     ecx,1
        mov     edx,1000
        call    hda_power_d0
        jnc     .fail
        cmp     dword [hda_model_power_reads],501
        jne     .fail
        mov     byte [hda_model_power_mode],0
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,1
.out:
        app_leave
        ret

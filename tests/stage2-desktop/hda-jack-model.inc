; One AFG, stereo DAC 2, selector 3, speaker 4 and headphone 5. Both
; outputs share selector 3. The fixture changes only pin behavior at run time.
hda_model_verb:
        sub     edx,HDA_GET_PARAMETER
        cmp     edx,4
        je      .children
        cmp     edx,5
        je      .group
        cmp     edx,9
        je      .widget
        cmp     edx,0ah
        je      .pcm
        cmp     edx,0ch
        je      .pin_caps
        cmp     edx,0eh
        je      .list_length
        add     edx,HDA_GET_PARAMETER
        cmp     edx,HDA_GET_CONNECTION
        je      .connection
        cmp     edx,HDA_GET_PIN_DEFAULT
        je      .default
        cmp     edx,HDA_GET_PIN_SENSE
        je      .sense
        cmp     edx,HDA_SET_EAPD+2
        je      .eapd
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_PIN
        je      .pin
        cmp     edx,HDA_SET_CONNECTION
        je      .ok
        cmp     edx,HDA_SET_POWER
        je      .ok
        cmp     edx,HDA_SET_FORMAT+HDA_FORMAT
        je      .ok
        cmp     edx,HDA_SET_TAG+(HDA_TAG shl 4)
        jne     .error
        inc     byte [hda_model_tags]
.ok:
        xor     eax,eax
        ret
.children:
        mov     eax,00020004h
        test    ecx,ecx
        jnz     .reply
        mov     eax,00010001h
        ret
.group:
        mov     eax,1
        clc
        ret
.widget:
        mov     eax,1
        cmp     ecx,2
        je      .reply
        mov     eax,0300100h
        cmp     ecx,3
        je      .reply
        mov     eax,0400100h
        jmp     .reply
.pcm:
        mov     eax,020040h
        jmp     .reply
.pin_caps:
        mov     eax,10010h
        cmp     ecx,5
        jne     .reply
        or      eax,0ch
        ret
.list_length:
        mov     eax,1
        jmp     .reply
.connection:
        mov     eax,3
        cmp     ecx,3
        jne     .reply
        mov     eax,2
        ret
.default:
        mov     eax,0100000h
        cmp     ecx,5
        jne     .reply
        mov     eax,[hda_model_headphone_default]
        jmp     .reply
.sense:
        inc     byte [hda_model_reads]
        mov     eax,[hda_model_presence]
        jmp     .reply
.eapd:
        bts     dword [hda_model_eapd],ecx
        jmp     .ok
.pin:
        cmp     ecx,4
        jb      .error
        cmp     ecx,5
        ja      .error
        cmp     byte [hda_model_fail_disable],1
        jne     .write
        test    dl,dl
        jz      .error
.write:
        inc     byte [hda_model_writes]
        mov     byte [hda_model_pins+rcx-4],dl
        jmp     .ok
.reply:
        clc
        ret
.error:
        stc
        ret

hda_model_probe:
        cmp     byte [hda_model_done],0
        jne     .done
        app_enter
        mov     byte [hda_model_done],1
        lea     r14,[hda_model_mmio]
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        cmp     byte [hda_model_tags],2
        jne     .fail
        cmp     dword [hda_model_eapd],30h
        jne     .fail
        cmp     word [hda_route_input+3*2],1
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        call    hda_jack_poll
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     bl,[hda_model_writes]
        call    hda_jack_poll
        cmp     bl,[hda_model_writes]
        jne     .fail
        mov     dword [hda_model_presence],0
        mov     byte [hda_model_fail_disable],1
        call    hda_jack_poll
        cmp     word [hda_model_pins],0c040h
        jne     .fail
        ; The jack is reinserted before a failed mute can be retried.
        mov     dword [hda_model_presence],80000000h
        mov     byte [hda_model_fail_disable],0
        call    hda_jack_poll
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        call    hda_jack_poll
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Firmware disables presence detection. Both pins must remain on.
        or      dword [hda_model_headphone_default],100h
        mov     bl,[hda_model_reads]
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     word [hda_model_pins],0c040h
        jne     .fail
        cmp     bl,[hda_model_reads]
        jne     .fail
        lea     rsi,[hda_model_ok]
        jmp     .report
.fail:
        lea     rsi,[hda_model_error]
.report:
        call    com1_puts
        app_leave
.done:
        ret

hda_model_ok db 'K64-HDA-JACK-OK',13,10,0
hda_model_error db 'K64-HDA-JACK-FAIL',13,10,0

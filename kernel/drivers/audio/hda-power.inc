; intel_hda/CODEC.INC snd_hda_set_power_state. Wait for the actual state,
; not just the requested state. Only wake widgets on the selected route.
HDA_GET_POWER = 0f0500h
HDA_POWER_POLLS = 500
HDA_POWER_ERROR = 1 shl 8

; ECX NID, EDX additional settle time in microseconds for the audio group.
; CF set on a failed verb, a power error, or an expired 500-sample budget.
hda_power_d0:
        app_enter
        mov     ebx,ecx
        mov     esi,edx
        mov     edx,HDA_SET_POWER
        call    hda_verb
        jc      .fail
        mov     edi,HDA_POWER_POLLS
        test    esi,esi
        jz      .sample
        mov     eax,esi
.delay:
        call    pcm_io_delay
        jc      .fail
.sample:
        mov     ecx,ebx
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .fail
        test    eax,HDA_POWER_ERROR
        jnz     .fail
        test    al,al                  ; PS-Act[7:4] and PS-Set[3:0] both D0
        jz      .ready
        dec     edi
        jz      .fail
        mov     eax,1000
        jmp     .delay
.fail:
        app_leave
        stc
        ret
.ready:
        app_leave
        clc
        ret

; Only an explicit capture request reaches this path. Wait for the
; selected ADC, optional selector/mixer and pin before touching the amps.
hda_power_input:
        sub     rsp,40
        mov     ecx,[hda_capture_adc]
        call    .widget
        jc      .out
        mov     ecx,[hda_input_widget]
        test    ecx,ecx
        jz      .pin
        call    .widget
        jc      .out
.pin:
        mov     ecx,[hda_capture_pin]
        call    .widget
.out:
        lea     rsp,[rsp+40]
        ret
.widget:
        sub     rsp,40
        mov     [rsp+32],ecx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        mov     ecx,[rsp+32]
        lea     rsp,[rsp+40]
        jc      .done
        test    eax,400h               ; AC_WCAP_POWER
        jz      .done
        xor     edx,edx
        jmp     hda_power_d0
.done:
        ret

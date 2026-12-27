; ADC 2 -> 4, ADC 3 -> 4 or 5. Pin 4 is shared. A second route to it
; must not cause a second measurement, even during fallback selection.
input_detection_cases:
        sub     rsp,40
        mov     r13d,PCM_CAPTURE_LINE
        mov     dword [pin4_default],00800000h
        mov     dword [pin5_default],00800000h
        mov     byte [triggers],0
        mov     dword [presence4],0
        mov     dword [presence],80000000h
        call    .pin5
        cmp     word [triggers4],0101h
        jne     failed
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        cmp     byte [pin_ctl],20h      ; input enabled without mic bias
        jne     failed
        call    verify_restore
        call    check_clean
        ; New START sees the cable inserted in 4, ADC order breaks ties.
        mov     dword [presence4],80000000h
        call    .pin4
        cmp     word [triggers4],0102h
        jne     failed
        ; A live later jack beats a fixed input. A fixed input beats
        ; an empty jack regardless of enumeration order.
        mov     dword [pin4_default],80800000h
        call    .pin5
        mov     dword [presence],0
        call    .pin4
        mov     dword [pin4_default],00800000h
        mov     dword [pin5_default],80800000h
        mov     dword [presence4],0
        call    .pin5
        mov     dword [pin5_default],00800100h ; firmware: no jack detection
        call    .pin5
        cmp     word [triggers4],0304h
        jne     failed
        ; If neither line jack is plugged, allow recording before insertion.
        mov     dword [pin5_default],00800000h
        call    .pin4
        cmp     word [triggers4],0405h
        jne     failed
        ; Both trigger and impedance are required for a busy reading.
        mov     dword [pin4_default],40800000h
        mov     dword [presence],7fffffffh
        call    .pin5
        cmp     dword [power_delays],0
        jne     failed
        ; D3 Line In: two busy samples (with opposite presence bits)
        ; followed by a real insertion. Use one trigger, restore D3 once.
        mov     byte [power_test],1
        mov     byte [requests+5],3
        mov     dword [pin_caps],1027h
        mov     byte [pending5],2
        mov     dword [presence],80000020h
        call    .pin5
        cmp     byte [triggers],6
        jne     failed
        cmp     dword [power_delays],2
        jne     failed
        call    sleeping_jack.asleep
        ; A mic which reports absent on the final allowed GET is excluded.
        mov     r13d,PCM_CAPTURE_MIC
        mov     dword [pin5_default],00a00000h
        mov     dword [presence],0
        mov     byte [pending5],10
        call    expect_missing
        cmp     dword [power_delays],12
        jne     failed
        call    sleeping_jack.asleep
        mov     byte [pending5],11
        call    .error
        cmp     dword [power_delays],22
        jne     failed
        mov     byte [sense_delay_error],1
        mov     byte [pending5],1
        call    .error
        cmp     dword [power_delays],23
        jne     failed
        cmp     byte [triggers],9
        jne     failed
        mov     byte [sense_delay_error],0
        mov     byte [requests+5],0
        mov     byte [power_test],0
        ; The wait limit applies to the whole search. Five waits on
        ; each jack leave no budget for a sixth wait on the second.
        mov     dword [pin4_default],00a00000h
        mov     byte [pending4],5
        mov     byte [pending5],6
        call    .error
        cmp     dword [power_delays],33
        jne     failed
        cmp     word [triggers4],0a06h
        jne     failed
        mov     dword [power_delays],0
        mov     dword [pin4_default],40a00000h
        mov     dword [pin_caps],1026h
        add     rsp,40
        ret
.error:
        sub     rsp,40
        call    hda_capture_find
        add     rsp,40
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [armed],0
        cmp     byte [power_test],0
        jne     sleeping_jack.asleep
        jmp     check_clean
.pin4:
        sub     rsp,40
        call    hda_capture_find
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     dword [hda_capture_adc],2
        jne     failed
        ret
.pin5:
        sub     rsp,40
        call    hda_capture_find
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     dword [hda_capture_adc],3
        jne     failed
        ret

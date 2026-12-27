; ADC 2 has no external mic. Only pin 5 on ADC 3 needs a measurement.
; It starts in D3 and must be back there before capture owns any pages.
sleeping_jack:
        sub     rsp,40
        and     dword [pin5_default],not 100h
        mov     byte [power_test],1
        mov     byte [requests+5],3
        mov     dword [presence],80000000h
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        call    .asleep
        mov     dword [presence],0
        call    hda_capture_find
        cmp     eax,APP_ENOENT
        jne     failed
        call    .asleep
        mov     dword [presence],-1
        call    hda_capture_find
        cmp     eax,FS_EIO
        jne     failed
        call    .asleep
        ; Both failures happen after the pin accepts the write. The
        ; first must prevent measurement, the second reject a live jack.
        mov     dword [presence],80000000h
        mov     byte [sense_fault],1
        call    hda_capture_find
        cmp     eax,FS_EIO
        jne     failed
        cmp     byte [triggers],7
        jne     failed
        call    .asleep
        mov     byte [sense_fault],2
        call    hda_capture_find
        cmp     eax,FS_EIO
        jne     failed
        call    .asleep
        mov     byte [sense_fault],0
        mov     word [hda_route_input+5*2],1
        call    expect_missing
        cmp     byte [triggers],8
        jne     failed
        cmp     dword [power_order],0
        jne     failed
        mov     word [hda_route_input+5*2],0
        mov     byte [power_test],0
        mov     byte [requests+5],0
        add     rsp,40
        ret
.asleep:
        cmp     dword [power_order],5
        jne     failed
        cmp     byte [requests+5],3
        jne     failed
        mov     dword [power_order],0
        jmp     check_clean

; A nonzero stream, channel and full 16-bit format must survive STOP
; and failed START. The power model checks them before every sleep.
converter_cases:
        sub     rsp,40
        mov     byte [forbid_converter],1
        mov     byte [ignore_mux_gain],1
        call    reject_connect
        call    check_power
        mov     byte [ignore_mux_gain],0
        mov     byte [bad_snapshot],1
        call    reject_connect
        call    check_power
        mov     byte [bad_snapshot],2
        call    reject_connect
        call    check_power
        mov     byte [bad_snapshot],0
        mov     byte [forbid_converter],0
        mov     byte [lose_tag],1
        mov     byte [tag_writes],0
        mov     byte [format_writes],0
        call    reject_connect
        call    check_power
        mov     byte [delay_error],1
        call    reject_connect
        call    check_power
        mov     byte [delay_error],0
        cmp     byte [format_writes],0
        jne     failed
        cmp     byte [tag_writes],4    ; each attempt and its original tag
        jne     failed
        mov     byte [lose_format],1
        call    reject_connect
        call    check_power
        mov     byte [lose_format],0
        cmp     byte [format_writes],2
        jne     failed
        call    connect_awake
        mov     byte [ignore_format],1
        call    verify_restore
        cmp     byte [format_writes],5
        jne     failed
        call    check_power
        call    connect_awake
        mov     byte [lose_tag],1       ; accepted detach, reply lost
        call    hda_input_restore
        cmp     eax,FS_EIO
        jne     failed
        call    check_power
        ; Ignore one pin restore, then both. Keep restoring the rest of
        ; the analog route and power after the second confirmed mismatch.
        call    connect_awake
        mov     byte [ignore_restore],1
        call    verify_restore
        call    check_power
        call    connect_awake
        mov     byte [ignore_restore],2
        mov     byte [allow_dirty_pin],1
        call    hda_input_restore
        mov     byte [allow_dirty_pin],0
        cmp     eax,FS_EIO
        jne     failed
        cmp     byte [ignore_restore],0
        jne     failed
        cmp     byte [pin_ctl],20h
        jne     failed
        mov     byte [pin_ctl],25h
        call    check_power
        ; D0 already requested but D3 still active on the mixer.
        ; The model rejects any redundant SET D0.
        mov     byte [requests+7],0
        mov     word [lag],3
        call    connect_awake
        cmp     dword [power_delays],2
        jne     failed
        call    verify_restore
        cmp     dword [power_order],563h
        jne     failed
        mov     byte [requests+7],2
        call    check_requests
        ; Expire all 500 samples on mixer 7. Do not wake the pin.
        mov     dword [power_delays],0
        mov     word [lag],501         ; snapshot plus 500 samples
        call    reject_connect
        cmp     dword [power_delays],499
        jne     failed
        cmp     dword [power_order],763h
        jne     failed
        call    check_requests
        add     rsp,40
        ret

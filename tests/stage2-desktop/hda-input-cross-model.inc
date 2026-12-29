; CAD 0: ADC 2 -> fixed pin 4; ADC 3 -> self or jack 5. CAD 2 has
; DP converter 3 and pin 5, with a separate active output descriptor.
input_cross_cases:
        sub     rsp,40
        mov     byte [cross_test],1
        mov     byte [hot_test],1
        mov     dword [pin4_default],80a00000h
        mov     dword [pin5_default],00a00000h
        mov     dword [presence],0
        mov     word [first],3
        mov     word [last],5
        mov     byte [tag],0
        mov     dword [cross_resets],0
        mov     byte [hda_dp_owned],2
        mov     dword [hda_dp_address],2
        mov     dword [hda_dp_pin],5
        mov     dword [hda_dp_cvt],3
        lea     rax,[capture_regs+0a0h]
        mov     [hda_stream],rax
        mov     dword [rax],00300002h
        mov     qword [hda_owner],77
        call    .start
        call    .old
        mov     dword [presence],80000020h
        mov     byte [triggers],0
        ; The transport is temporarily addressed to the DP codec.
        mov     byte [hda_dp_busy],1
        mov     dword [hda_codec],2
        call    input_hot_cases.tick
        mov     byte [hda_dp_busy],0
        call    input_hot_cases.tick
        cmp     byte [triggers],0
        jne     failed
        mov     dword [hda_codec],0
        ; A playback claim after START or a busy target must not
        ; interrupt the old stream, even when the new jack is live.
        mov     word [hda_route_input+3*2],1
        call    .twice
        mov     word [hda_route_input+3*2],0
        mov     byte [tag],30h
        call    .twice
        mov     byte [tag],0
        call    .old
        ; 8 - 5 = 3 half-dB steps cannot be represented by ADC 3.
        mov     ecx,1
        mov     edx,PCM_CAPTURE_GAIN_SET
        mov     r8d,8
        mov     r9d,83h
        call    hda_capture_control
        cmp     eax,8308h
        jne     failed
        call    .twice
        cmp     dword [cross_resets],1
        jne     failed
        call    input_hot_cases.gain
        ; Lose the reply after the target has accepted the stream tag.
        ; Recover the old ADC without freeing the caller's ring.
        mov     byte [lose_tag],1
        call    .twice
        cmp     dword [cross_resets],2
        jne     failed
        call    .old
        call    input_hot_cases.tick
        call    .old
        call    input_hot_cases.tick
        call    .new
        cmp     dword [cross_resets],3
        jne     failed
        cmp     byte [hda_hot_drop],1
        jne     failed
        call    .resume
        mov     dword [presence],0
        call    .twice
        call    .old
        call    .resume
        cmp     dword [cross_resets],4
        jne     failed
        call    .stop

        ; Deferred wake on ADC 3: unplug before PS-Act or exit the
        ; process in mid-probe. Both must restore the old D3 request.
        or      dword [widget],400h
        mov     byte [power_test],1
        mov     byte [requests+3],3
        call    .start
        mov     dword [presence],80000020h
        call    .twice
        call    .old
        cmp     byte [requests+3],0
        jne     failed
        cmp     byte [hda_cross_power],1
        jne     failed
        mov     dword [presence],0
        call    input_hot_cases.tick
        cmp     byte [requests+3],3
        jne     failed
        mov     dword [presence],80000020h
        call    .twice
        call    input_hot_cases.tick
        call    .new
        cmp     byte [hda_input_power],1
        jne     failed
        mov     dword [presence],0
        call    .twice
        call    .old
        cmp     byte [requests+3],3
        jne     failed
        mov     dword [presence],80000020h
        call    .twice
        mov     ecx,1
        call    hda_capture_release
        test    eax,eax
        jnz     failed
        call    input_hot_cases.stopped
        cmp     byte [requests+3],3
        jne     failed

        ; Reverse the connections. ADC 2 records the removable mic on
        ; pin 5. The fixed mic on ADC 3 must wait for a D3 -> D0 wake.
        mov     byte [cross_pin],5
        mov     word [last],4
        or      dword [pin_caps],1     ; triggered impedance measurement
        call    .start
        mov     edi,[cross_resets]
        mov     dword [presence],0
        ; Pin 5 now precedes the fixed slot. Each full scan takes a
        ; jack sample followed by a poll that reaches the fallback.
        call    .twice
        call    .twice
        cmp     byte [hda_cross_power],1
        jne     failed
        cmp     byte [requests+3],0
        jne     failed
        ; Reconnect during the wake. Two busy GETs must not retrigger,
        ; discard a DMA page, retag the stream or leave the ADC awake.
        mov     dword [presence],80000020h
        mov     byte [pending5],2
        mov     byte [triggers],0
        call    .twice
        cmp     byte [hda_cross_power],1
        jne     failed
        call    input_hot_cases.tick
        cmp     byte [triggers],1
        jne     failed
        cmp     byte [hda_cross_power],0
        jne     failed
        cmp     byte [requests+3],3
        jne     failed
        cmp     [cross_resets],edi
        jne     failed
        cmp     byte [hda_hot_drop],0
        jne     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     byte [cross_tag],20h
        jne     failed
        cmp     word [cross_gain],8309h
        jne     failed
        call    .running
        ; A subsequent sustained unplug must still switch and restore
        ; the original power request on STOP.
        mov     dword [presence],0
        call    .twice
        call    .twice
        cmp     [cross_resets],edi
        jne     failed
        call    input_hot_cases.tick
        inc     edi
        cmp     [cross_resets],edi
        jne     failed
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     byte [tag],20h
        jne     failed
        call    .running
        call    .stop
        cmp     byte [requests+3],3
        jne     failed
        mov     byte [cross_pin],4
        mov     word [last],5
        and     dword [pin_caps],not 1
        cmp     dword [power_delays],0
        jne     failed
        and     dword [widget],not 400h
        mov     byte [power_test],0
        mov     byte [requests+3],0

        ; Without a confirmed detach on rollback, stop instead of
        ; driving the same stream from two ADCs. DP stays untouched.
        mov     dword [presence],0
        call    .start
        mov     dword [presence],80000020h
        mov     byte [lose_tag],2
        call    .twice
        cmp     eax,FS_EIO
        jne     failed
        call    input_hot_cases.stopped
        call    .output
        mov     byte [cross_test],0
        mov     byte [hot_test],0
        mov     dword [pin4_default],40a00000h
        mov     word [first],4
        mov     word [last],8005h
        mov     byte [tag],53h
        add     rsp,40
        ret
.start:
        sub     rsp,40
        call    input_hot_cases.mic
        mov     byte [forbid_converter],0
        call    input_hot_cases.gain
        add     rsp,40
        cmp     byte [hda_hot_count],2
        jne     failed
        ret
.twice:
        sub     rsp,40
        call    input_hot_cases.tick
        add     rsp,40
        jmp     input_hot_cases.tick
.resume:
        ; The very same caller receives page 1 on the restarted BDL.
        ; Page 0 is the one which was filling during the transition.
        sub     rsp,40
        mov     dword [hot_copies],0
        mov     dword [capture_regs+84h],4096
        call    input_hot_cases.read
        test    eax,eax
        jnz     failed
        cmp     dword [hot_copies],0
        jne     failed
        mov     dword [capture_regs+84h],8192
        call    input_hot_cases.read
        cmp     eax,4096
        jne     failed
        cmp     dword [hot_copies],1
        jne     failed
        add     rsp,40
        ret
.old:
        cmp     dword [hda_capture_adc],2
        jne     failed
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     byte [cross_tag],20h
        jne     failed
        cmp     byte [tag],0
        jne     failed
        cmp     word [cross_gain],8309h
        jne     failed
        cmp     word [cross_format],11h
        jne     failed
        cmp     word [adc_format],4011h
        jne     failed
        cmp     byte [pin_ctl],24h
        jne     failed
        jmp     .running
.new:
        cmp     dword [hda_capture_adc],3
        jne     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     byte [cross_tag],0
        jne     failed
        cmp     byte [tag],20h
        jne     failed
        cmp     word [adc_format],11h
        jne     failed
        cmp     word [cross_format],4011h
        jne     failed
        cmp     word [cross_gain],4241h
        jne     failed
        cmp     byte [selector],1
        jne     failed
        cmp     byte [pin5_ctl],21h
        jne     failed
        mov     ecx,1
        mov     edx,PCM_CAPTURE_GAIN_GET
        sub     rsp,40
        call    hda_capture_control
        add     rsp,40
        cmp     eax,8609h                ; same +/-2 dB, right muted
        jne     failed
.running:
        cmp     byte [capture_regs+80h],2
        jne     failed
        cmp     qword [hda_capture_owner],1
        jne     failed
        cmp     dword [hot_pages],HDA_SLOTS
        jne     failed
        lea     rax,[hot_pcm]
        cmp     [hda_capture_samples],rax
        jne     failed
.output:
        cmp     qword [hda_owner],77
        jne     failed
        lea     rax,[capture_regs+0a0h]
        cmp     [hda_stream],rax
        jne     failed
        cmp     dword [rax],00300002h
        jne     failed
        cmp     dword [hda_dp_pin],5
        jne     failed
        cmp     dword [hda_dp_cvt],3
        jne     failed
        cmp     byte [hda_dp_owned],2
        jne     failed
        ret
.stop:
        sub     rsp,40
        call    input_hot_cases.stop
        add     rsp,40
        cmp     byte [cross_tag],0
        jne     failed
        cmp     word [cross_format],4011h
        jne     failed
        cmp     word [cross_gain],4241h
        jne     failed
        jmp     .output

; Single-input ADC 2 with independent amplifier, tag and format.
cross_adc:
        mov     eax,010010bh
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,80011f05h
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        mov     eax,1
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        movzx   eax,byte [cross_pin]
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        movzx   eax,[cross_tag]
        cmp     edx,HDA_GET_CONV
        je      .ok
        movzx   eax,[cross_format]
        cmp     edx,HDA_GET_FORMAT
        je      .ok
        movzx   eax,byte [cross_gain]
        cmp     edx,HDA_GET_AMP+2000h
        je      .ok
        movzx   eax,byte [cross_gain+1]
        cmp     edx,HDA_GET_AMP
        je      .ok
        mov     eax,edx
        and     eax,0fc000h
        cmp     eax,HDA_SET_AMP+4000h
        jne     .converter
        test    edx,2000h
        jz      .right
        mov     byte [cross_gain],dl
.right:
        test    edx,1000h
        jz      .ok
        mov     byte [cross_gain+1],dl
        jmp     .ok
.converter:
        cmp     byte [capture_regs+80h],0
        jne     failed
        cmp     byte [tag],0
        jne     failed
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_TAG
        jne     .format
        mov     [cross_tag],dl
        jmp     .ok
.format:
        cmp     byte [settled],1
        jne     failed
        mov     byte [settled],0
        cmp     edx,HDA_SET_FORMAT+11h
        je      .save
        cmp     edx,HDA_SET_FORMAT+4011h
        jne     failed
.save:
        mov     [cross_format],dx
.ok:
        clc
        ret

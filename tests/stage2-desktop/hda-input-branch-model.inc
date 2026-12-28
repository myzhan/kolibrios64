; CAD 0 ADC 3 keeps running. CAD 2 plays DP at the overlapping NIDs
; used by input_cross_cases. Use the real capture API and DMA positions.
input_branch_cases:
        sub     rsp,40
        mov     byte [branch_test],1
        mov     byte [cross_test],1
        mov     byte [hot_test],1
        mov     byte [tag],0
        mov     dword [hda_first_node],3
        mov     dword [hda_end_node],8
        mov     dword [pin4_default],80a00000h
        mov     dword [pin5_default],00a00000h
        mov     dword [presence],0
        mov     dword [mux_caps],0300100h
        mov     dword [hda_codec_id],14f15047h
        mov     byte [shared_adc],0
        ; 3 -> selector 6 -> fixed mic 4 OR mixer 7 -> detachable 5.
        ; A common ADC and selector already own D0 snapshots. Mixer 7
        ; must join and leave without bouncing either of them to D3.
        mov     word [first],3
        mov     word [last],6
        mov     word [mux_inputs],0704h
        mov     byte [power_test],1
        or      dword [widget],400h
        mov     byte [requests+3],3
        mov     byte [requests+6],1
        mov     byte [requests+7],2
        mov     r8d,PCM_CAPTURE_MIC
        call    .start
        mov     byte [branch_protect],1
        mov     dword [presence],80000020h
        mov     byte [triggers],0
        mov     byte [hda_dp_busy],1
        mov     dword [hda_codec],2
        call    input_cross_cases.twice
        cmp     byte [triggers],0
        jne     failed
        mov     byte [hda_dp_busy],0
        mov     dword [hda_codec],0
        ; A late playback claim on either the new exclusive mixer or
        ; the shared selector must leave all recording controls alone.
        mov     word [hda_route_input+7*2],1
        call    input_cross_cases.twice
        mov     word [hda_route_input+7*2],0
        mov     word [hda_route_input+6*2],1
        call    input_cross_cases.twice
        mov     word [hda_route_input+6*2],0
        cmp     byte [requests+7],2
        jne     failed
        call    .fixed
        ; Lose the selected mixer gain reply after muting the other
        ; input and changing the upstream selector.
        mov     byte [mix_error],1
        call    input_cross_cases.twice
        cmp     byte [hda_cross_power],1
        jne     failed
        call    .fixed
        call    input_hot_cases.tick
        call    .fixed
        cmp     byte [mix_error],0
        jne     failed
        cmp     dword [mix_gain],92831425h
        jne     failed
        cmp     dword [power_order],7
        jne     failed
        call    .audio
        call    input_cross_cases.twice
        call    input_hot_cases.tick
        call    .external
        cmp     dword [hda_input_depth],3
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        cmp     byte [hda_input_power],3
        jne     failed
        cmp     dword [hda_input_power+2],01060303h
        jne     failed
        cmp     word [hda_input_power+6],0207h
        jne     failed
        call    .audio
        mov     dword [presence],0
        call    input_cross_cases.twice
        call    .fixed
        cmp     dword [hda_input_depth],2
        jne     failed
        cmp     dword [power_order],77h
        jne     failed
        call    .audio
        call    .stop
        cmp     dword [power_order],7763h
        jne     failed
        mov     dword [power_order],0
        mov     qword [requests],0
        and     dword [widget],not 400h
        mov     byte [power_test],0

        ; 3 -> stereo mixer 7 -> fixed Line In 4 OR selector 6 -> 5.
        ; Roll back a pin write that succeeded without a reply. Verify
        ; isolation in each direction and no bias on the new line input.
        mov     word [last],7
        mov     byte [mix_first],4
        mov     byte [mix_source],6
        mov     word [mux_inputs],0507h
        mov     dword [pin4_default],80800000h
        mov     dword [pin5_default],00800000h
        mov     r8d,PCM_CAPTURE_LINE
        call    .start
        mov     byte [branch_protect],1
        mov     dword [presence],80000020h
        mov     byte [pin5_lost],1
        call    input_cross_cases.twice
        call    .fixed
        cmp     byte [pin_ctl],20h
        jne     failed
        cmp     dword [mix_gain],80800c0ch
        jne     failed
        call    .audio
        call    input_cross_cases.twice
        call    .external
        cmp     byte [pin5_ctl],20h
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        call    .audio
        mov     dword [presence],0
        call    input_cross_cases.twice
        call    .fixed
        cmp     dword [mix_gain],80800c0ch
        jne     failed
        call    .audio
        call    .stop

        ; 3 -> fixed mic 4 OR selector 6 -> jack 5. Only here does the
        ; ADC input index change. Preserve the pair on both amp designs.
        mov     word [first],4
        mov     word [last],6
        mov     word [mux_inputs],0503h
        mov     dword [pin4_default],80a00000h
        mov     dword [pin5_default],00a00000h
        call    .adc_switch
        mov     dword [hda_codec_id],14f15045h
        mov     byte [shared_adc],1
        call    .adc_switch
        ; ADC 2 advertises pin 5 first. Starting with the fixed pin on
        ; ADC 3 must still prefer its own selector path when 5 appears.
        mov     dword [hda_first_node],2
        mov     byte [cross_pin],5
        mov     r8d,PCM_CAPTURE_MIC
        call    .start
        mov     dword [presence],80000020h
        call    input_cross_cases.twice
        call    .external
        cmp     byte [cross_tag],0
        jne     failed
        call    .audio
        call    .stop
        mov     dword [hda_first_node],3
        mov     byte [cross_pin],4
        mov     dword [presence],0
        ; A failed pin undo must release the descriptor and leave the
        ; independent DP owner, codec and output registers intact.
        mov     r8d,PCM_CAPTURE_MIC
        call    .start
        mov     byte [forbid_converter],0
        mov     dword [presence],80000020h
        mov     byte [pin5_lost],2
        call    input_cross_cases.twice
        cmp     eax,FS_EIO
        jne     failed
        call    input_hot_cases.stopped
        call    input_cross_cases.output

        mov     dword [pin4_default],40a00000h
        mov     dword [hda_first_node],2
        mov     dword [hda_end_node],6
        mov     word [last],8005h
        mov     word [mux_inputs],0703h
        mov     dword [mux_caps],030010eh
        mov     byte [mix_first],6
        mov     byte [mix_source],5
        mov     byte [tag],53h
        mov     byte [cross_test],0
        mov     byte [hot_test],0
        mov     byte [branch_test],0
        add     rsp,40
        ret
.adc_switch:
        sub     rsp,40
        mov     r8d,PCM_CAPTURE_MIC
        call    .start
        mov     dword [presence],80000020h
        call    input_cross_cases.twice
        call    .external
        mov     eax,83098304h
        cmp     byte [shared_adc],0
        je      .indexed
        mov     eax,12218309h
.indexed:
        cmp     [amps],eax
        jne     failed
        call    .audio
        mov     dword [presence],0
        call    input_cross_cases.twice
        call    input_hot_cases.pin4
        cmp     dword [amps],12218309h
        jne     failed
        call    .audio
        call    .stop
        add     rsp,40
        ret
.start:
        sub     rsp,40
        mov     dword [cross_resets],0
        call    input_hot_cases.start
        call    input_hot_cases.gain
        add     rsp,40
        cmp     byte [hda_hot_count],2
        jne     failed
        ret
.stop:
        mov     byte [branch_protect],0
        jmp     input_hot_cases.stop
.fixed:
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     byte [mux_sel],0
        jne     failed
        jmp     .active
.external:
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     byte [mux_sel],1
        jne     failed
.active:
        cmp     dword [hda_capture_adc],3
        jne     failed
        cmp     dword [cross_resets],1
        jne     failed
        sub     rsp,40
        call    input_hot_cases.verify
        add     rsp,40
        jmp     input_cross_cases.running
.audio:
        ; Fill the page that spanned the switch with garbage and the
        ; next complete page with this pin's number. READ must return
        ; only the second page, without restarting the DMA ring.
        sub     rsp,40
        cmp     byte [hda_hot_drop],1
        jne     failed
        mov     dword [hot_copies],0
        mov     ebx,dword [capture_regs+84h]
        lea     rdi,[hot_pcm+rbx]
        mov     eax,0eeeeeeeeh
        mov     ecx,PCM_CAPTURE_BYTES/4
        rep stosd
        add     ebx,PCM_CAPTURE_BYTES
        mov     dword [capture_regs+84h],ebx
        mov     [branch_offset],ebx
        call    input_hot_cases.read
        test    eax,eax
        jnz     failed
        cmp     dword [hot_copies],0
        jne     failed
        lea     rdi,[hot_pcm+rbx]
        mov     eax,[hda_capture_pin]
        mov     ecx,PCM_CAPTURE_BYTES/4
        rep stosd
        add     ebx,PCM_CAPTURE_BYTES
        mov     dword [capture_regs+84h],ebx
        call    input_hot_cases.read
        cmp     eax,PCM_CAPTURE_BYTES
        jne     failed
        cmp     dword [hot_copies],1
        jne     failed
        cmp     dword [cross_resets],1
        jne     failed
        mov     eax,[hda_capture_pin]
        lea     rdi,[branch_sink]
        mov     ecx,PCM_CAPTURE_BYTES/4
        repe scasd
        jne     failed
        add     rsp,40
        ret

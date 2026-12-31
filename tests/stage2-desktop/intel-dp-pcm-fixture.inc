; CAD 3 follows the Intel display codec. Analog AFG 1 has a fixed speaker
; on pin 3, connected to DAC 2. Fail after tagging the DAC on request.
fixture_analog_verb:
        cmp     dword [hda_codec],3
        jne     .bad
        cmp     byte [hda_dp_busy],0
        jne     .bad
        mov     eax,0x10ec0256
        cmp     edx,HDA_GET_PARAMETER
        je      .ok
        cmp     edx,HDA_GET_PARAMETER+4
        je      .bounds
        mov     eax,1
        cmp     edx,HDA_GET_PARAMETER+5
        je      .ok
        cmp     edx,HDA_GET_PARAMETER+14
        je      .ok
        cmp     edx,HDA_GET_PARAMETER+9
        je      .widget
        mov     eax,0x80100000
        cmp     edx,HDA_GET_PIN_DEFAULT
        je      .ok
        mov     eax,0x10
        cmp     edx,HDA_GET_PARAMETER+12
        je      .ok
        mov     eax,2
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        mov     eax,0x20040
        cmp     edx,HDA_GET_PARAMETER+10
        je      .ok
        xor     eax,eax
        cmp     edx,HDA_SET_POWER
        je      .ok
        cmp     edx,HDA_GET_POWER
        je      .ok
        cmp     edx,HDA_SET_FORMAT+HDA_FORMAT
        je      .ok
        mov     eax,11h
        cmp     edx,0a0000h             ; GET_STREAM_FORMAT
        je      .ok
        movzx   eax,byte [fixture_analog_tag]
        cmp     edx,0f0600h             ; GET_CONV
        je      .ok
        cmp     edx,HDA_SET_TAG+16
        je      .tag
        cmp     edx,HDA_SET_TAG
        je      .detach
        cmp     edx,HDA_SET_PIN
        je      .close
        cmp     edx,HDA_SET_PIN+25h
        je      .restore
        mov     eax,64
        cmp     edx,0f0700h             ; GET_PIN_WIDGET_CONTROL
        je      .control
        cmp     edx,HDA_SET_PIN+64
        jne     .bad
        cmp     byte [fixture_analog_fail],0
        je      .ok
        inc     byte [fixture_analog_fail] ; prove the failed probe reached SET_PIN
        stc
        ret
.control:
        cmp     byte [fixture_analog_fail],0
        je      .ok
        cmp     byte [fixture_analog_fail],2
        je      .ok
        xor     eax,eax
        cmp     byte [fixture_analog_fail],3
        je      .ok
        mov     eax,25h                 ; original input and VREF
        jmp     .ok
.close:
        cmp     byte [fixture_analog_fail],2
        jne     .bad
        cmp     byte [fixture_analog_tag],16
        jne     .bad
        inc     byte [fixture_analog_fail]
        jmp     .ok
.restore:
        cmp     byte [fixture_analog_fail],3
        jne     .bad
        cmp     byte [fixture_analog_tag],0
        jne     .bad
        inc     byte [fixture_analog_fail]
        jmp     .ok
.detach:
        cmp     byte [fixture_analog_tag],16
        jne     .bad
.tag:
        mov     [fixture_analog_tag],dl
        jmp     .ok
.bounds:
        mov     eax,0x10001
        test    ecx,ecx
        jz      .ok
        mov     eax,0x20002
        jmp     .ok
.widget:
        cmp     ecx,2
        je      .ok
        mov     eax,0x400100
.ok:
        clc
        ret
.bad:
        inc     dword [fixture_error]
        stc
        ret

; Substitute just the user address translation during the boot fixture.
fixture_dp_copy:
        cmp     byte [fixture_in_test],0
        je      app_copy_from_user
        cmp     byte [fixture_hda_case],9
        je      .fault
        inc     dword [fixture_copies]
        mov     eax,[rcx]
        mov     [rdx],eax
        xor     eax,eax
        ret
.fault:
        mov     eax,APP_EFAULT
        ret

fixture_dp_write:
        app_enter
        lea     rsi,[fixture_sample]
        mov     r13d,4
        mov     r14d,2
        mov     r15d,42
        call    pcm_write
        app_leave
        ret

fixture_cnp_replay db 0
fixture_cnp_ready db 'CNP-LATE-AUDIO-OK',13,10,0
fixture_hda_ready db 'CNP-STREAM-OK',13,10,0
fixture_hda_case db 0
fixture_hda_reads db 0

; A stuck handshake. Shorten only the modeled timeout, retaining the
; production poll, status read and error path for each phase.
fixture_hda_reset:
        cmp     byte [fixture_in_test],0
        je      .out
        cmp     byte [fixture_hda_case],r11b
        jne     .out
        mov     ecx,2
        cmp     r11b,1
        je      .stop
        xor     byte [rdx],1
        ret
.stop:
        mov     byte [rdx],2
.out:
        ret

; The synthetic CNP takes one poll to latch RUN and another to fill
; the FIFO. On failure, advance WALLCLK across wrap in 500 us steps.
fixture_hda_run:
        cmp     byte [fixture_in_test],0
        je      .out
        inc     byte [fixture_hda_reads]
        cmp     byte [fixture_hda_case],11
        je      .legacy
        cmp     byte [fixture_hda_case],0
        je      .delayed
        cmp     dword [r8+38h],0x180    ; ISS=8, unrelated stream 7 held
        jne     .bad
        cmp     byte [fixture_hda_case],4
        je      .no_run
        cmp     byte [fixture_hda_case],7
        je      .timeout
        cmp     byte [fixture_hda_case],5
        je      .fifo
        cmp     byte [fixture_hda_case],6
        jne     .delayed
        mov     byte [rdx],0           ; DESE clears RUN in hardware
        mov     byte [rdx+3],18h
        ret
.fifo:
        mov     byte [rdx+3],8
        ret
.no_run:
        mov     byte [rdx],0
.timeout:
        add     dword [r8+30h],12000
        ret
.legacy:
        cmp     dword [r8+38h],0x80
        jne     .bad
        ; Legacy RUN can also latch late, with no FIFORDY.
.delayed:
        mov     byte [rdx],0
        cmp     byte [fixture_hda_reads],1
        je      .out
        mov     byte [rdx],2
        cmp     byte [fixture_hda_reads],3
        jb      .out
        mov     byte [rdx+3],20h
.out:
        ret
.bad:
        inc     dword [fixture_error]
        ret

; Same DP-only PCM path as the first user write. Use descriptor 8 here
; and 4 in the rest of the fixture, independently of stream tag 3.
fixture_hda_cases:
        app_enter
        lea     rax,[r14+0x180]
        mov     [hda_stream],rax
        mov     dword [r14+38h],0x80
        lea     rdi,[.failures]
.next:
        mov     ebx,[rdi]
        mov     [fixture_hda_case],bl
        mov     dword [r14+30h],-2400
        mov     byte [r14+0x183],0
        call    fixture_dp_write
        cmp     eax,FS_EIO
        jne     .bad
        cmp     byte [r14+0x180],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        cmp     dword [r14+38h],0x80
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,ebx
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,ebx                ; reading a failure cannot clear it
        jne     .bad
        add     rdi,4
        cmp     dword [rdi],0
        jne     .next
        cmp     byte [fixture_hda_reads],2
        jne     .bad
        mov     byte [fixture_hda_case],9
        call    fixture_dp_write
        cmp     eax,APP_EFAULT
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,9
        jne     .bad

        mov     byte [fixture_hda_case],10
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [fixture_hda_reads],3
        jne     .bad
        cmp     dword [r14+38h],0x80
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        test    eax,eax
        jnz     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        mov     qword [hda_owner],43
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,10
        jne     .bad
        cmp     qword [hda_owner],43
        jne     .bad
        mov     byte [r14+0x183],8     ; error after a successful start
        call    pcm_pending
        cmp     eax,FS_EIO
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,0x020805
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad

        mov     byte [fixture_hda_case],11
        mov     dword [hda_controller_id],0x26688086
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [fixture_hda_reads],2
        jne     .bad
        mov     ecx,42
        call    pcm_stop
        test    eax,eax
        jnz     .bad
        cmp     dword [fixture_copies],9
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     byte [fixture_hda_case],0
        mov     dword [fixture_copies],0
        mov     dword [hda_controller_id],HDA_CNL_H
        mov     dword [r14+38h],0
        mov     dword [r14+30h],0
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        lea     rsi,[fixture_hda_ready]
        call    com1_puts
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret
.failures:
        dd 0x020001,0x000002,0x010003,0x000004,0x020805,0x001806,0x020007,0

fixture_dp_pcm:
        sub     rsp,40
        mov     ebp,35
        mov     byte [fixture_pin],5
        mov     byte [fixture_cvt],2
        mov     byte [fixture_sel],1
        mov     dword [hda_codec_mask],4
        mov     dword [hda_controller_id],0x26688086
        call    hda_select_codec
        cmp     eax,FS_EIO
        jne     .bad
        mov     dword [hda_controller_id],HDA_CNL_LP
        mov     dword [hda_controller_bdf],0x8000fa00
        call    hda_select_codec
        cmp     eax,FS_EIO
        jne     .bad
        cmp     byte [hda_dp_deferred],0  ; never defer a different PCI function
        jne     .bad
        mov     dword [hda_controller_bdf],0x8000fb00
        ; A DP-only codec was found before the GOP pipe. Keep the real
        ; negative cache across requests while the display is unavailable.
        mov     eax,[ac97_probed]
        mov     [rsp+32],eax
        mov     eax,[hda_probed]
        mov     [rsp+36],eax
        mov     dword [ac97_probed],APP_ENOENT
        mov     dword [hda_probed],0
        mov     byte [pcm_backend],0
        mov     byte [fixture_cnp_replay],1
        mov     byte [hda_dp_auto],1
        mov     byte [cfl_active],0
        call    hda_init
        cmp     eax,FS_EIO
        jne     .bad
        cmp     byte [hda_dp_deferred],1
        jne     .bad
        call    hda_init
        cmp     eax,FS_EIO
        jne     .bad
        mov     byte [cfl_active],1
        mov     byte [cfl_sink],3
        mov     ecx,1
        call    hda_dp_control
        cmp     eax,APP_EINVAL
        jne     .bad
        mov     ecx,4
        call    hda_dp_control
        call    hda_dp_autostart
        cmp     byte [fixture_cnp_replay],2
        jne     .bad
        cmp     byte [hda_dp_auto],1
        jne     .bad
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        cmp     dword [hda_probed],FS_EIO
        jne     .bad
        mov     byte [cfl_sink],7
        call    hda_dp_autostart
        call    hda_dp_autostart
        cmp     byte [fixture_cnp_replay],3
        jne     .bad
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        cmp     byte [hda_dp_only],1
        jne     .bad
        cmp     byte [pcm_backend],PCM_HDA
        jne     .bad
        cmp     dword [hda_probed],1
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     byte [fixture_cnp_replay],0
        mov     byte [hda_dp_deferred],0
        mov     byte [hda_dp_only],0
        mov     eax,[rsp+32]
        mov     [ac97_probed],eax
        mov     eax,[rsp+36]
        mov     [hda_probed],eax
        lea     rsi,[fixture_cnp_ready]
        call    com1_puts

        mov     ebp,36
        mov     dword [hda_codec_mask],12
        call    hda_select_codec
        test    eax,eax
        jnz     .bad
        cmp     dword [hda_codec],3
        jne     .bad
        cmp     dword [hda_speaker],3
        jne     .bad
        cmp     byte [fixture_analog_tag],16
        jne     .bad
        cmp     byte [hda_dp_only],0
        jne     .bad
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        call    pcm_pending
        test    eax,eax
        jnz     .bad

        ; A fresh desktop waits for link lock before mirroring the
        ; analog stream. Query must not disarm it. Explicit off must.
        mov     byte [hda_dp_auto],1
        xor     ecx,ecx
        call    hda_dp_control
        mov     byte [cfl_sink],0
        call    hda_dp_autostart
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        mov     byte [cfl_sink],7
        call    hda_dp_autostart
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     byte [fixture_tag],16
        jne     .bad
        cmp     byte [fixture_analog_tag],16
        jne     .bad
        cmp     dword [hda_codec],3
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    hda_dp_autostart
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        call    fixture_dp_original
        jne     .bad

        mov     ebp,37
        mov     byte [fixture_analog_fail],1
        mov     byte [fixture_analog_tag],0 ; no pre-existing analog stream
        mov     dword [hda_controller_id],HDA_CNL_H
        call    hda_select_codec
        test    eax,eax
        jnz     .bad
        cmp     byte [fixture_analog_fail],4
        jne     .bad
        cmp     byte [fixture_analog_tag],0 ; detached before DP-only playback
        jne     .bad
        cmp     byte [hda_dp_only],1
        jne     .bad
        cmp     dword [hda_codec],2
        jne     .bad
        cmp     dword [hda_codec_id],0x8086280b
        jne     .bad
        mov     eax,[hda_speaker]
        or      eax,[hda_line_pin]
        or      eax,[hda_headphone]
        or      al,[hda_jack_active]
        jnz     .bad
        mov     byte [hda_mute_retries],1
        call    hda_jack_tick
        mov     byte [hda_mute_retries],0
        mov     ecx,42
        mov     edx,PCM_CAPTURE_START
        mov     r8d,PCM_CAPTURE_MIC
        call    pcm_capture_control
        cmp     eax,APP_ENOENT
        jne     .bad
        cmp     qword [hda_capture_owner],0
        jne     .bad

        ; No user copy or stream access until the first frame after EDID.
        mov     ebp,38
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        mov     ecx,5
        call    hda_dp_control
        cmp     eax,8
        jne     .bad
        ; The final AUX read advances to 0xffffffff. Only the wrap to
        ; zero below is a new frame since enabling audio presence.
        mov     dword [r14+0x70040],-2
        call    fixture_dp_scan
        cmp     dword [r14+0x70040],-1
        jne     .bad
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     dword [fixture_copies],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     byte [fixture_tag],48
        jne     .bad

        ; Use the unused low pages of the modeled BAR for DMA memory.
        mov     ebp,39
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        lea     rax,[r14+0x1000]
        xor     ecx,ecx
.pages:
        mov     [hda_dma+rcx*8],rax
        add     rax,4096
        inc     ecx
        cmp     ecx,1+HDA_SLOTS
        jb      .pages
        mov     eax,[pcm_volume_level]
        mov     [rsp+32],eax
        mov     dword [pcm_volume_level],10
        call    fixture_hda_cases
        jc      .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     dword [fixture_copies],1
        jne     .bad
        cmp     dword [r14+0x2000],0x76541234
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     byte [r14+0x102],48
        jne     .bad
        cmp     word [r14+0x112],HDA_FORMAT
        jne     .bad
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        cmp     rdx,42
        jne     .bad

        call    fixture_dp_resample
        jc      .bad

        ; Lose only Maud between polls while presence and HPD stay high.
        ; Reject the write before copying, release DMA, then re-arm.
        mov     ebp,85
        xor     dword [r14+0x65028],1
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_copies],1
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        cmp     dword [r14+0x65028],0
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     dword [fixture_copies],2
        jne     .bad

        ; Lose just the starting channel between desktop polls. A due
        ; WRITE must detect this before copying, even with a live clock.
        mov     ebp,98
        mov     byte [fixture_tag],0x31
        add     qword [fixture_time],25
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_copies],2
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [fixture_tag],0x30
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     dword [fixture_copies],3
        jne     .bad

        ; HPD drops between desktop polls. Stop, forget the old queue,
        ; reprobe and restart at byte zero. F7 off must stay off.
        mov     ebp,40
        mov     dword [r14+0xc4000],0
        call    fixture_dp_write
        cmp     eax,APP_ENOENT
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     dword [r14+0xc4000],1 shl 21
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        neg     dword [fixture_sample]
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        mov     eax,[fixture_sample]
        cmp     [r14+0x2000],eax
        jne     .bad

        ; A muted right channel is invisible to the clock and tag checks.
        ; PENDING must stop DP-only DMA before the next mixer submission.
        mov     ebp,100
        or      byte [fixture_dp_gain+1],0x80
        add     qword [fixture_time],25
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     dword [fixture_copies],4
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     word [fixture_dp_gain],0x0707
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_copies],5
        jne     .bad

        ; A KAE change alone is harmless. If ICT then changes without
        ; disturbing DIG1, stop before copying and keep the new KAE bit.
        mov     ebp,101
        cmp     byte [fixture_dig3],0x80
        jne     .bad
        mov     byte [fixture_dig3],0
        add     qword [fixture_time],25
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        cmp     byte [fixture_dig3],0
        jne     .bad
        mov     byte [fixture_dig3],1
        add     qword [fixture_time],25
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     dword [fixture_copies],5
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        cmp     byte [fixture_dig3],1
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [fixture_dig3],0
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     dword [fixture_copies],6
        jne     .bad
        mov     byte [fixture_dig3],0x80   ; KAE changed again before F7 off
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,APP_ENOENT
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad

        ; Duplicate left into the right slot without changing the stream,
        ; amp or clocks. The due write must not consume the next sample.
        mov     ebp,110
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        mov     byte [fixture_slots+1],0
        add     qword [fixture_time],24
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        inc     qword [fixture_time]
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     dword [fixture_copies],7
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     word [fixture_slots],0x1000
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad

        ; Only the Audio InfoFrame transmitter stops. HPD, clocks, pin,
        ; slot map and PCM format are still correct.
        mov     ebp,111
        mov     byte [fixture_xmit],0
        add     qword [fixture_time],24
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        inc     qword [fixture_time]
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_copies],8
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [fixture_xmit],0xc0
        jne     .bad
        call    fixture_dp_packet_ok
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_copies],9
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad

        ; Only the Intel codec, no analog CAD. Exhaust both failure paths.
        mov     ebp,41
        mov     byte [hda_dp_only],0
        mov     dword [hda_codec_mask],4
        call    hda_select_codec
        test    eax,eax
        jnz     .bad
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        lea     rax,[fixture_empty]
        mov     [fixture_data],rax
        mov     ebx,DP_ROUTE_ATTEMPTS
.empty:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        dec     ebx
        jnz     .empty
        call    fixture_dp_write
        cmp     eax,APP_ENOENT
        jne     .bad
        mov     edi,[fixture_reads]
        add     qword [fixture_time],IRQ_TICK_HZ*120
        call    fixture_dp_poll
        cmp     [fixture_reads],edi
        jne     .bad
        mov     ebp,42
        mov     ecx,2
        call    hda_dp_control
        mov     ecx,1
        call    hda_dp_control
        lea     rax,[fixture_single]
        mov     [fixture_data],rax
        mov     byte [fixture_bad_format],1
        mov     ebx,DP_ROUTE_ATTEMPTS
.failed_readback:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        dec     ebx
        jnz     .failed_readback
        call    pcm_pending
        cmp     eax,FS_EIO
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EIO
        jne     .bad
        cmp     dword [fixture_copies],9
        jne     .bad

        ; A fresh single-CAD sink can play. Suppressing audio presence
        ; without dropping HPD must not reset the retry count indefinitely.
        mov     ebp,43
        mov     byte [fixture_bad_format],0
        mov     byte [fixture_dp_fault],1
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        mov     dword [r14+0xc4000],1 shl 21
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,FS_EBUSY               ; right still muted, preserve first sample
        jne     .bad
        cmp     dword [fixture_copies],9
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        mov     byte [fixture_dp_fault],0
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [fixture_tag],48
        jne     .bad
        and     dword [r14+DP_AUD_PIN],not 4
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        mov     ebx,DP_ROUTE_ATTEMPTS-2    ; amp mismatch and presence loss
.dropped:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        and     dword [r14+DP_AUD_PIN],not 4
        call    fixture_dp_poll
        dec     ebx
        jnz     .dropped
        call    fixture_dp_write
        cmp     eax,FS_EIO
        jne     .bad
        cmp     dword [fixture_copies],10
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     ecx,2
        call    hda_dp_control

        ; Converter 2 drops to D3 without losing its registers. It was
        ; already D0 at startup, so there was no power change to undo.
        mov     ebp,140
        mov     dword [fixture_dp_power_order],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [hda_dp_power],0
        jne     .bad
        mov     byte [fixture_dp_power+2],0x33
        add     qword [fixture_time],24
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        inc     qword [fixture_time]
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_copies],11
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        cmp     dword [fixture_dp_power_order],0
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     dword [fixture_dp_power_order],2
        jne     .bad
        cmp     byte [fixture_dp_power+2],0
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_copies],12
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        cmp     dword [fixture_dp_power_order],0x22
        jne     .bad
        cmp     byte [fixture_dp_power+2],3
        jne     .bad
        mov     byte [fixture_dp_power+2],0
        call    fixture_dp_wake_pcm
        jc      .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     eax,[rsp+32]
        mov     [pcm_volume_level],eax
        xor     eax,eax
        mov     [hda_dp_only],al
        mov     [hda_codec],eax
        mov     [hda_codec_id],eax
        mov     [hda_stream],rax
        mov     [hda_write_pos],eax
        mov     [r14+0x70040],eax
        lea     rdi,[hda_dma]
        mov     ecx,1+HDA_SLOTS
        rep     stosq
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

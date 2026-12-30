; Model an E-DDC sink. MOT states: idle, segment selected, reading.
; A STOP discards the segment, including after a NACK or a short read.
fixture_edid_data:
        cmp     byte [fixture_abort_expected],0
        jne     .abort
        mov     eax,[rsi+8]
        shr     eax,24
        cmp     ebx,0x40003000
        jne     .offset
        cmp     r13d,0xde50023f
        jne     .bad
        cmp     byte [fixture_mot],0
        jne     .bad
        test    eax,eax
        jz      .bad
        mov     [fixture_segment],al
        mov     byte [fixture_mot],1
        inc     dword [fixture_segments]
        cmp     byte [fixture_nack],0
        je      .ack
        dec     byte [fixture_nack]
        mov     byte [fixture_abort_expected],1
        mov     dword [rsi],0x40100000
        mov     dword [rsi+4],0x40000000
        ret
.offset:
        cmp     ebx,0x40005000
        jne     .read
        cmp     r13d,0xde50023f
        jne     .bad
        cmp     byte [fixture_mot],2
        je      .bad
        mov     byte [fixture_slice],0
        mov     ah,[fixture_segment]
        mov     edx,eax
        shr     edx,7
        mov     r8,[fixture_data]
        cmp     dl,[r8-1]                   ; last physical extension
        ja      .bad
        cmp     edx,255
        ja      .bad
        mov     byte [fixture_mot],2
        inc     dword [fixture_reads]
        mov     [fixture_offset],eax
.ack:
        mov     dword [rsi],0x40100000
        mov     dword [rsi+4],0
        ret
.abort:
        cmp     ebx,0x10005000
        jne     .bad
        mov     byte [fixture_abort_expected],0
        cmp     byte [fixture_mot],0
        je      .bad
        inc     dword [fixture_aborts]
        mov     byte [fixture_mot],0
        mov     byte [fixture_segment],0
        mov     dword [rsi],0x40200000
        mov     dword [rsi+4],0
        ret
.read:
        cmp     byte [fixture_mot],2
        jne     .bad
        cmp     r13d,0xde40023f
        jne     .bad
        mov     eax,[fixture_offset]
        inc     byte [fixture_slice]
        cmp     byte [fixture_slice],8
        ja      .bad
        movzx   r9d,bl
        inc     r9d
        cmp     r9d,16
        ja      .bad
        mov     edx,eax
        and     edx,127
        add     edx,r9d
        cmp     edx,128
        ja      .bad
        cmp     byte [fixture_ddc_compact],0
        je      .mot
        cmp     edx,128
        je      .stop
        cmp     byte [fixture_slice],8
        je      .stop
.mot:
        mov     ecx,0x50005000
        jmp     .verify
.stop:
        mov     ecx,0x10005000
        mov     byte [fixture_mot],0
        mov     byte [fixture_segment],0
.verify:
        or      cl,bl
        cmp     ecx,ebx
        jne     .bad
        mov     r8,[fixture_data]
        add     r8,rax
        cmp     dword [fixture_short],-2     ; asleep, ACK without data
        je      .empty
        cmp     eax,[fixture_short]
        jne     .overrun
        mov     dword [fixture_short],-1
.empty:
        xor     r9d,r9d
        jmp     .fault
.overrun:
        cmp     eax,[fixture_overrun]
        jne     .limited
        inc     r9d
.fault:
        cmp     byte [fixture_mot],0
        setne   [fixture_abort_expected]
        jmp     .length
.limited:
        cmp     eax,[fixture_truncate]
        jne     .cap
        dec     r9d
.cap:
        movzx   ecx,byte [fixture_cap]
        cmp     r9d,ecx
        cmova   r9d,ecx
        add     [fixture_offset],r9d
.length:
        inc     r9d
        shl     r9d,20
        or      r9d,0x40000000
        mov     [rsi],r9d
.payload:
        ; Scanout crosses a frame boundary during the final AUX read
        ; of the single-CTA sink, before AUDIO_OUTPUT_ENABLE is set.
        lea     rax,[fixture_single+240]
        cmp     r8,rax
        jne     .bytes
        mov     rax,[cfl_pipe_base]
        inc     dword [rax+0x40]
.bytes:
        mov     eax,[r8]
        bswap   eax
        shr     eax,8
        mov     [rsi+4],eax
        mov     ecx,8
.copy:
        mov     eax,[r8+rcx-5]
        bswap   eax
        mov     [rsi+rcx],eax
        add     ecx,4
        cmp     ecx,20
        jb      .copy
        movzx   eax,byte [r8+15]
        shl     eax,24
        mov     [rsi+20],eax
        ret
.bad:
        inc     dword [fixture_error]
        mov     dword [rsi],0
        ret

fixture_dp_verb:
        cmp     dword [hda_codec],2
        jne     fixture_analog_verb
        xor     eax,eax
        cmp     edx,HDA_GET_PARAMETER+4
        je      .root
        cmp     edx,HDA_GET_PARAMETER
        je      .id
        cmp     byte [hda_dp_busy],0
        je      .failed
        cmp     edx,0xf0500
        je      .power_get
        mov     eax,edx
        and     eax,0xfff00
        cmp     eax,0x70500
        je      .power_set
        xor     eax,eax
        cmp     edx,HDA_GET_PARAMETER+9
        je      .widget
        cmp     edx,HDA_GET_PARAMETER+10
        je      .pcm
        cmp     edx,HDA_GET_PARAMETER+11
        je      .linear
        cmp     edx,HDA_GET_PARAMETER+12
        je      .caps
        cmp     edx,HDA_GET_PARAMETER+14
        je      .count
        cmp     edx,0xf0015
        je      .devices
        cmp     edx,HDA_GET_CONNECTION
        je      .nodes
        cmp     edx,0xf0012
        je      .amp_caps
        cmp     edx,0xba000
        je      .left
        cmp     edx,0xb8000
        je      .right
        mov     eax,edx
        shr     eax,16
        cmp     eax,3
        je      .amp
        jmp     fixture_dp_control_verb
.root:  mov     eax,0x10001
        jmp     .ok
.id:    mov     eax,0x8086280b
        cmp     byte [fixture_dp_fault],6   ; sleeping iDisp, stale STATESTS
        je      .reject
        cmp     byte [fixture_dp_fault],4
        jne     .ok
        inc     byte [fixture_dp_fault]
        mov     eax,0x10ec0235
        jmp     .ok
.power_get:
        cmp     byte [fixture_ctl],0x40   ; inject only after opening the pin
        jne     .actual
        shl     dword [fixture_power_reads],4
        or      [fixture_power_reads],ecx
        cmp     cl,[fixture_power_nid]
        jne     .actual
        mov     eax,[fixture_power_reply]
        cmp     eax,-2
        je      .reject
        jmp     .ok
.actual:
        movzx   eax,byte [fixture_dp_power+rcx]
        cmp     al,0x30                      ; requested D0, actual D3
        jne     .ok
        inc     dword [fixture_power_wait_reads]
        cmp     byte [fixture_dp_power_fault],4
        je      .reject
        jmp     .ok
.power_set:
        shl     dword [fixture_dp_power_order],4
        or      [fixture_dp_power_order],ecx
        mov     byte [fixture_dp_power+rcx],dl
        test    dl,dl
        jz      .wake
        call    fixture_dp_original
        jne     .failed
        cmp     word [fixture_dp_gain],0x8582
        jne     .failed
        cmp     byte [fixture_dp_power_fault],1
        jne     .ok
        cmp     ecx,5
        je      .reject
        jmp     .ok
.wake:
        cmp     byte [fixture_dp_power_fault],3
        jne     .vendor
        mov     byte [fixture_dp_power+rcx],0x30
.vendor:
        cmp     byte [fixture_vendor],0x13  ; vendor enables before AFG D0
        jne     .failed
        cmp     ecx,1
        jne     .widget_wake
        cmp     byte [fixture_dp_power_fault],2
        je      .reject                    ; D0 applied, response lost
        and     byte [fixture_vendor],0xfc ; D0 reloaded power-on defaults
        jmp     .ok
.widget_wake:
        cmp     byte [fixture_dp_power_fault],1
        jne     .ok
        cmp     ecx,2
        je      .reject
        jmp     .ok
.widget:
        cmp     byte [fixture_vendor],0x13
        jne     .failed
        mov     eax,[fixture_dp_wcap]
        cmp     cl,[fixture_pin]
        je      .ok
        mov     eax,[fixture_dp_cvt_wcap]
        jmp     .ok
.pcm:   mov     eax,0x20040
        jmp     .ok
.linear:
        mov     eax,1
        jmp     .check_cvt
.caps:  mov     eax,0x1000010
        jmp     .ok
.devices:
        cmp     byte [fixture_fixed],0
        jne     .check_pin                 ; one device, no selector verbs
        mov     eax,2                      ; zero-based last entry
        jmp     .check_pin
.count:
        cmp     byte [fixture_device],0
        jne     .failed
        mov     eax,3
        cmp     byte [fixture_fixed],0
        je      .ok
        mov     eax,1
        jmp     .ok
.nodes:
        mov     eax,0x040203
        cmp     byte [fixture_fixed],0
        je      .ok
        mov     eax,2
        jmp     .ok
.amp_caps:
        test    byte [fixture_dp_wcap],4
        jz      .failed
        mov     eax,[fixture_dp_amp_caps]
        test    byte [fixture_dp_wcap],8
        jnz     .check_pin
        cmp     ecx,1
        jne     .failed
        jmp     .ok
.left:
        test    byte [fixture_dp_wcap],4
        jz      .failed
        movzx   eax,byte [fixture_dp_gain]
        jmp     .check_pin
.right:
        test    byte [fixture_dp_wcap],1
        jz      .failed
        mov     eax,-1
        cmp     byte [fixture_dp_fault],3
        je      .check_pin
        movzx   eax,byte [fixture_dp_gain+1]
        jmp     .check_pin
.amp:
        test    byte [fixture_dp_wcap],4
        jz      .failed
        mov     [fixture_dp_last_set],edx
        inc     byte [fixture_dp_sets]
        cmp     dh,0x90
        je      .write_right
        cmp     dh,0xa0
        je      .write_left
        cmp     dh,0xb0
        jne     .failed
        mov     byte [fixture_dp_gain],dl
        cmp     byte [fixture_dp_fault],1   ; ACK but leave right muted
        je      .check_pin
.write_right:
        test    byte [fixture_dp_wcap],1
        jz      .failed
        mov     byte [fixture_dp_gain+1],dl
        cmp     dh,0xb0
        jne     .check_pin
        cmp     byte [fixture_dp_fault],2   ; command applied, response lost
        je      .reject
        jmp     .check_pin
.write_left:
        mov     byte [fixture_dp_gain],dl
        cmp     byte [fixture_dp_fault],2   ; recovery must still restore right
        je      .reject
        jmp     .check_pin
.check_pin:
        cmp     cl,[fixture_pin]
        jne     .failed
        jmp     .ok
.check_cvt:
        cmp     cl,[fixture_cvt]
        jne     .failed
.ok:    clc
        ret
.failed:
        inc     dword [fixture_error]
.reject:
        stc
        ret

fixture_dp_poll:
        inc     qword [fixture_time]
        jmp     hda_dp_poll

; Drive one scan to completion with a guard against block index wrap.
fixture_dp_scan:
        sub     rsp,40
        mov     r12d,260
.next:
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .done
        dec     r12d
        jnz     .next
        inc     dword [fixture_error]
.done:
        add     rsp,40
        ret

; ECX = expected reason. The new query must agree with every existing
; state, codec and AHL bit, and operation 3 must retain its zero padding.
fixture_dp_reason:
        push    rbx
        sub     rsp,32
        mov     ebx,ecx
        shl     ebx,11
        mov     ecx,3
        call    hda_dp_control
        test    eax,0xf800
        jnz     .out
        or      ebx,eax
        mov     ecx,4
        call    hda_dp_control
        cmp     eax,ebx
.out:
        lea     rsp,[rsp+32]
        pop     rbx
        ret

fixture_dp_audio:
        sub     rsp,40
        lea     rsi,[fixture_controls]
        lea     rdi,[fixture_original]
        mov     ecx,4
        rep     movsq
        mov     ebp,24
        mov     byte [pcm_backend],PCM_HDA
        mov     dword [hda_controller_id],HDA_CNL_H
        mov     dword [hda_controller_bdf],0x8000fb00
        mov     dword [hda_codec_mask],5
        mov     dword [r14+DP_AUD_PIN],0x40
        ; A diagnostic must not consume autostart, touch the sink or
        ; mistake a codec address mask for a count.
        mov     ecx,3
        call    hda_dp_control
        cmp     eax,0x00050700
        jne     .bad
        mov     ebp,186
        ; Distinguish a powered-down display from a disabled DDI, even
        ; after another caller has invalidated the live Intel snapshot.
        mov     ebx,[r14+0x45404]
        and     dword [r14+0x45404],not (1 shl 30)
        call    cfl_frame
        mov     [r14+0x45404],ebx
        mov     ecx,2
        call    fixture_dp_reason
        jne     .bad
        ; Race a manual enable with power loss after the panel snapshot.
        ; The rejected request must leave the pending boot probe intact.
        mov     ecx,1
        call    hda_dp_control
        cmp     eax,APP_EINVAL
        jne     .bad
        cmp     byte [hda_dp_auto],1
        jne     .bad
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        mov     byte [cfl_active],1
        mov     dword [r14+0x45404],-1
        call    cfl_frame
        mov     [r14+0x45404],ebx
        mov     ecx,3
        call    fixture_dp_reason
        jne     .bad
        mov     byte [cfl_active],1
        mov     ebx,[r14+0x64100]
        mov     dword [r14+0x64100],0
        call    cfl_frame
        mov     [r14+0x64100],ebx
        mov     ecx,1
        call    fixture_dp_reason
        jne     .bad
        mov     byte [cfl_active],1
        mov     byte [cfl_phase],CFL_CHECK
        mov     ecx,4
        call    fixture_dp_reason
        jne     .bad
        mov     byte [cfl_phase],CFL_IDLE
        mov     byte [cfl_sink],1
        mov     ecx,7
        call    fixture_dp_reason
        jne     .bad
        mov     byte [cfl_sink],7
        xor     ecx,ecx
        call    fixture_dp_reason
        jne     .bad
        mov     ebp,24
        cmp     byte [hda_dp_auto],1
        jne     .bad
        cmp     dword [fixture_reads],0
        jne     .bad
        call    hda_dp_autostart
        cmp     byte [hda_dp_auto],0
        jne     .bad
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        inc     byte [fixture_single+255]     ; invalid checksum
        call    fixture_dp_poll
        cmp     dword [fixture_reads],1       ; base only
        jne     .bad
        mov     ecx,10
        call    fixture_dp_reason
        jne     .bad
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        mov     ecx,3
        call    hda_dp_control
        cmp     eax,0x00050604
        jne     .bad
        mov     ecx,11
        call    fixture_dp_reason
        jne     .bad
        cmp     dword [fixture_reads],4
        jne     .bad
        dec     byte [fixture_single+255]
        call    fixture_dp_poll               ; still in backoff
        cmp     dword [fixture_reads],4
        jne     .bad
        mov     ebp,25
        or      dword [r14+DP_AUD_PIN],1    ; keep ELD valid until next frame
        mov     dword [r14+0x65000],0x10000000
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        cmp     dword [fixture_segments],0
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x45
        jne     .bad
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x45
        jne     .bad
        cmp     dword [r14+0x65000],0x10000000
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     ebp,26
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x44
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        cmp     byte [fixture_tag],16
        jne     .bad
        cmp     word [fixture_dp_gain],0x0707
        jne     .bad
        cmp     dword [r14+0x65000],0x3020bf20  ; 540 MHz, N = 11250
        jne     .bad
        cmp     dword [r14+0x65028],0x300200
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        mov     ebp,27
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        cmp     dword [r14+0x65000],0x10000000
        jne     .bad
        cmp     dword [r14+0x65028],0
        jne     .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        mov     ecx,5
        call    fixture_dp_reason
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     dword [r14+0xc4000],1 shl 21
        lea     rax,[fixture_multi]
        mov     [fixture_data],rax
        mov     byte [fixture_nack],1         ; first segment write fails
        mov     dword [fixture_short],6*128+32
        mov     dword [fixture_reads],0
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        cmp     dword [fixture_reads],10      ; 0..6, two bad sums, one empty read
        jne     .bad
        cmp     dword [fixture_segments],9    ; every attempt on blocks 2..6
        jne     .bad
        cmp     dword [fixture_aborts],2
        jne     .bad
        cmp     dword [fixture_offset],7*128
        jne     .bad
        mov     ebp,155
        call    fixture_dp_short_reads
        jc      .bad
        mov     ebp,0x727
        call    fixture_ddc_transactions
        jc      .bad
        mov     ebp,28
        mov     byte [fixture_reject],1
        mov     dword [r14+0x70040],0
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        mov     ebp,29
        mov     byte [fixture_reject],0
        lea     rax,[fixture_basic]
        mov     [fixture_data],rax
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad

        ; Switch from B/A to C/C without an intervening offline poll.
        ; Detach the old nodes first, then require a fresh EDID.
        mov     ebp,30
        mov     byte [cfl_port],2
        mov     byte [cfl_pipe],2
        lea     rax,[r14+0x72000]
        mov     [cfl_pipe_base],rax
        mov     dword [r14+0x72008],0xc0000000
        mov     dword [r14+0x64200],0x80000006
        mov     dword [r14+0x64240],0x80040300  ; enabled C, enhanced SST
        or      dword [r14+0x45404],1 shl 6
        mov     dword [r14+0xc4000],1 shl 22
        call    fixture_dp_poll
        call    fixture_dp_original
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        mov     byte [fixture_pin],6
        mov     byte [fixture_cvt],4
        mov     byte [fixture_sel],2
        lea     rax,[fixture_invalid]
        mov     [fixture_data],rax
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad

        mov     ebp,31
        ; A valid checksum cannot rescue a corrupt base header.
        lea     rax,[fixture_single]
        mov     [fixture_data],rax
        inc     byte [rax]
        dec     byte [rax+127]
        mov     dword [fixture_reads],0
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     dword [fixture_reads],3
        jne     .bad
        dec     byte [fixture_single]
        inc     byte [fixture_single+127]
        lea     rax,[fixture_empty]
        mov     [fixture_data],rax
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     dword [fixture_reads],4       ; exhausted, no fourth scan
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad

        mov     ebp,32
        mov     byte [cfl_phase],CFL_CHECK
        call    fixture_dp_poll
        mov     byte [cfl_phase],CFL_IDLE
        lea     rax,[fixture_max]
        mov     [fixture_data],rax
        mov     dword [fixture_reads],0
        mov     dword [fixture_segments],0
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        cmp     dword [fixture_reads],256
        jne     .bad
        cmp     dword [fixture_segments],254
        jne     .bad
        cmp     dword [fixture_offset],32768
        jne     .bad

        ; Unplug during a partial base block, then disconnect during sync.
        mov     ebp,33
        add     qword [fixture_time],IRQ_TICK_HZ
        mov     byte [fixture_cap],3
        call    fixture_dp_poll
        cmp     byte [hda_dp_block_used],24
        jne     .bad
        cmp     byte [fixture_mot],0
        jne     .bad
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        cmp     byte [hda_dp_block_used],0
        jne     .bad
        mov     byte [fixture_cap],16
        lea     rax,[fixture_single]
        mov     [fixture_data],rax
        mov     dword [r14+0xc4000],1 shl 22
        mov     dword [fixture_reads],0
        call    fixture_dp_scan
        cmp     dword [fixture_reads],2
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x440
        jne     .bad
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        mov     dword [r14+0xc4000],1 shl 22
        call    fixture_dp_scan
        mov     ebp,34
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll               ; stopped frame counter
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x72040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     dword [r14+0x65200],0x3020bf20
        jne     .bad
        cmp     dword [r14+0x65228],0x300200
        jne     .bad
        cmp     dword [r14+0x65000],0x10000000
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     byte [cfl_port],1
        mov     byte [cfl_pipe],0
        lea     rax,[r14+0x70000]
        mov     [cfl_pipe_base],rax
        mov     dword [r14+0x70040],0
        mov     dword [r14+0xc4000],1 shl 21
        and     dword [r14+0x45404],not (1 shl 6)
        mov     dword [r14+0x64200],0
        mov     dword [r14+0x64240],0
        mov     dword [r14+0x72008],0
        mov     byte [fixture_pin],5
        mov     byte [fixture_cvt],2
        mov     byte [fixture_sel],1
        ; A DisplayID-only sink plays. Swap it for a sink with valid
        ; EDID checksums but no trustworthy embedded PCM descriptor.
        mov     ebp,86
        lea     rax,[fixture_displayid13]
        mov     [fixture_data],rax
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        mov     ebp,87
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        call    fixture_dp_original
        jne     .bad
        lea     rax,[fixture_displayid_bad]
        mov     [fixture_data],rax
        mov     dword [fixture_reads],0
        mov     dword [fixture_bind_writes],0
        mov     dword [r14+0xc4000],1 shl 21
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        movzx   eax,byte [fixture_displayid_bad+126]
        inc     eax
        cmp     [fixture_reads],eax
        jne     .bad
        cmp     dword [fixture_bind_writes],0
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        ; Retry past a bad section into a full-length DisplayID 2.0
        ; section with a second CTA collection on the next DDC segment.
        mov     ebp,88
        lea     rax,[fixture_displayid20]
        mov     [fixture_data],rax
        mov     dword [fixture_reads],0
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     dword [fixture_reads],3
        jne     .bad
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        ; A sink may expose more or fewer blocks than its base header
        ; indicates. Run the real AUX scan, frame wait and HDA binding.
        mov     ebp,160
        lea     rdi,[fixture_overrides]
.override:
        lea     rax,[rdi+4]
        mov     [fixture_data],rax
        mov     dword [fixture_reads],0
        mov     dword [fixture_bind_writes],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        mov     al,[rdi]
        cmp     [hda_dp_last_block],al
        jne     .bad
        cmp     [hda_dp_block_no],al
        jne     .bad
        movzx   eax,byte [rdi+1]
        cmp     [fixture_reads],eax
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        cmp     byte [rdi+2],0
        je      .no_override_pcm
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        jmp     .next_override
.no_override_pcm:
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        cmp     dword [fixture_bind_writes],0
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
.next_override:
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        movzx   eax,byte [rdi+3]
        shl     eax,7
        lea     rdi,[rdi+rax+4+128]
        inc     ebp
        lea     rax,[fixture_overrides_end]
        cmp     rdi,rax
        jb      .override
        lea     rax,[fixture_single]
        mov     [fixture_data],rax
        call    fixture_dp_firmware
        jc      .bad
        call    fixture_dp_codec_wake
        jc      .bad
        call    fixture_dp_late_codec
        jc      .bad
        call    fixture_dp_live_wake
        jc      .bad
        call    fixture_dp_clocks
        jc      .bad
        call    fixture_dp_wake_mirror
        jc      .bad
        call    fixture_dp_slow_power
        jc      .bad
        call    fixture_dp_amp
        jc      .bad
        call    fixture_dp_route_faults
        jc      .bad
        call    fixture_dp_pcm
        jc      .bad
        mov     byte [pcm_backend],0
        mov     dword [hda_controller_id],0
        mov     dword [hda_controller_bdf],0
        mov     dword [hda_codec_mask],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Firmware scans out a locked DP-B link but never enabled PCH HPD.
; Audio must not need authorization to change the link's training.
fixture_dp_firmware:
        sub     rsp,40
        mov     ebp,171
        mov     ebx,[fixture_writes]
        mov     dword [r14+0xc4000],0
        mov     byte [cfl_has_hpd],0
        mov     byte [cfl_audio_hpd],0
        mov     word [cfl_link_config],0
        mov     byte [hda_dp_auto],1
        call    cfl_probe_sink
        lea     rdi,[r14+0x64100]
        mov     esi,1
        call    cfl_aux_select
        jc      .bad
        call    cfl_arm
        cmp     word [cfl_link_config],0
        jne     .bad
        cmp     word [cfl_sink_config],0x8414
        jne     .bad
        call    hda_dp_autostart
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        ; Losing symbol lock between the base and CTA reads must
        ; reject the cached sample before asserting audio presence.
        call    fixture_dp_poll
        mov     dword [fixture_lock],0x00773701
        call    fixture_dp_poll
        cmp     word [cfl_sink_config],0
        jne     .bad
        mov     ecx,8
        call    fixture_dp_reason
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        mov     dword [fixture_lock],0x00777701
        call    cfl_probe_sink
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        ; AUX disappears after enable and before the next frame.
        inc     ebp
        mov     byte [fixture_dpcd_partial],1
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        mov     byte [fixture_dpcd_partial],0
        mov     ecx,6
        call    fixture_dp_reason
        jne     .bad
        call    cfl_probe_sink
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        ; Even a single observed HPD high between video polls must
        ; make the next falling edge authoritative. DPCD remains cached.
        inc     ebp
        mov     dword [r14+0xc4000],1 shl 21
        call    fixture_dp_poll
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     edi,[fixture_reads]
        call    fixture_dp_poll
        cmp     edi,[fixture_reads]
        jne     .bad
        cmp     word [cfl_link_config],0
        jne     .bad
        cmp     ebx,[fixture_writes]
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     dword [r14+0xc4000],1 shl 21
        lea     rdi,[r14+0x64100]
        mov     esi,1
        call    cfl_aux_select
        jc      .bad
        call    cfl_arm
        cmp     word [cfl_link_config],0x8414
        jne     .bad
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Sample the actual signal at each 1 ms interval. Starting with a sentinel
; 1, a complete low / high / low pulse must leave binary 1010.
fixture_wake_trace db 0
fixture_wake_fault db 0
fixture_dp_wake_interval:
        bt      dword [fixture_regs+0x65f10],15
        rcl     byte [fixture_wake_trace],1
        cmp     byte [fixture_wake_fault],3
        jne     .high
        and     dword [fixture_regs+0x45404],not (1 shl 30)
        jmp     .ok
.high:
        cmp     byte [fixture_wake_trace],5
        jne     .ok
        cmp     byte [fixture_wake_fault],1
        je      .fail
        cmp     byte [fixture_wake_fault],2
        jne     .ok
        mov     dword [fixture_regs+0xc4000],0
.ok:
        clc
        ret
.fail:
        stc
        ret

fixture_dp_codec_wake:
        sub     rsp,40
        mov     ebp,177
        mov     byte [fixture_wake_trace],1
        mov     word [r14+0x0e],1
        mov     dword [r14+0x65f10],0x84208001   ; already in use
        call    hda_dp_wake_begin
        call    hda_dp_wake_end
        cmp     dword [r14+0x65f10],0x84208001
        jne     .bad
        mov     dword [r14+0x65f10],0x84200001
        mov     word [r14+0x0e],5               ; CAD 2 already signaled
        call    hda_dp_wake_begin
        mov     word [r14+0x0e],1
        mov     dword [hda_controller_bdf],0x8000fa00
        call    hda_dp_wake_begin
        mov     dword [hda_controller_bdf],0x8000fb00
        mov     dword [r14+0xc4000],0
        call    hda_dp_wake_begin
        mov     dword [r14+0xc4000],1 shl 21
        cmp     byte [fixture_wake_trace],1
        jne     .bad
        inc     ebp
        call    hda_dp_wake_begin
        cmp     byte [fixture_wake_trace],5
        jne     .bad
        cmp     dword [r14+0x65f10],0x84208001
        jne     .bad
        or      dword [r14+0x65f10],0x40       ; unrelated firmware update
        call    hda_dp_wake_end
        cmp     dword [r14+0x65f10],0x84200041
        jne     .bad
        cmp     byte [fixture_wake_trace],10
        jne     .bad
        ; Roll back on a failed delay or a falling HPD after assertion.
        inc     ebp
.fault:
        mov     byte [fixture_wake_trace],1
        inc     byte [fixture_wake_fault]
        call    hda_dp_wake_begin
        cmp     byte [fixture_wake_trace],10
        jne     .bad
        cmp     byte [hda_dp_wake_owned],0
        jne     .bad
        cmp     dword [r14+0x65f10],0x84200041
        jne     .bad
        cmp     byte [fixture_wake_fault],2
        jb      .fault
        mov     byte [fixture_wake_fault],0
        mov     dword [r14+0xc4000],1 shl 21
        ; Losing PW2 must defer cleanup even if DP was never enabled.
        inc     ebp
        mov     byte [fixture_wake_trace],1
        call    hda_dp_wake_begin
        and     dword [r14+0x45404],not (1 shl 30)
        call    hda_dp_wake_end
        or      dword [r14+0x45404],1 shl 30
        call    fixture_dp_poll
        cmp     dword [r14+0x65f10],0x84208041
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     byte [fixture_wake_trace],10
        jne     .bad
        cmp     dword [r14+0x65f10],0x84200041
        jne     .bad
        cmp     byte [hda_dp_wake_owned],0
        jne     .bad
        ; No AUX traffic or wake write after PW2 disappears during
        ; the low interval on a firmware-only route.
        mov     ebp,185
        mov     byte [fixture_wake_trace],1
        mov     byte [fixture_wake_fault],3
        mov     word [cfl_link_config],0
        mov     byte [fixture_dpcd_partial],1
        call    hda_dp_wake_begin
        cmp     byte [fixture_wake_trace],2
        jne     .bad
        cmp     byte [cfl_sink],7
        jne     .bad
        cmp     byte [hda_dp_wake_owned],0
        jne     .bad
        cmp     dword [r14+0x65f10],0x84200041
        jne     .bad
        or      dword [r14+0x45404],1 shl 30
        mov     byte [cfl_active],1
        mov     byte [fixture_dpcd_partial],0
        mov     word [cfl_link_config],0x8414
        mov     byte [fixture_wake_fault],0
        mov     byte [fixture_wake_trace],0
        mov     dword [r14+0x65f10],0
        mov     word [r14+0x0e],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; The CNP controller booted with just an analog codec at CAD 0.
; No additional reset is allowed when the display codec wakes later.
fixture_dp_late_codec:
        sub     rsp,40
        mov     ebp,174
        mov     dword [hda_codec_mask],1
        mov     qword [hda_owner],42
        mov     byte [fixture_dp_fault],4
        mov     word [r14+0eh],0xffff       ; unavailable MMIO, no vendor probe
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     byte [fixture_dp_fault],4
        jne     .bad
        mov     ecx,13
        call    fixture_dp_reason
        jne     .bad
        inc     ebp
        mov     word [r14+0eh],0x0c         ; SDI 2 and unrelated SDI 3
        call    fixture_dp_poll
        cmp     byte [fixture_dp_fault],4   ; no probe before retry deadline
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     qword [hda_dp_wake_due],0   ; never pulse a wrong vendor
        jne     .bad
        cmp     byte [fixture_dp_fault],5   ; wrong vendor, no binding
        jne     .bad
        mov     ecx,14
        call    fixture_dp_reason
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [hda_codec_mask],1
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        inc     ebp
        mov     byte [fixture_dp_fault],0
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        cmp     word [r14+0eh],0x0c
        jne     .bad
        cmp     dword [hda_codec_mask],5
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        cmp     qword [hda_owner],42
        jne     .bad
        mov     qword [hda_owner],0
        mov     word [r14+0eh],0
        call    fixture_dp_original
        jne     .bad
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Drive TSC deadlines explicitly so the low / high phases cannot
; depend on the speed of emulation. Keep analog DMA running throughout.
fixture_dp_live_wake:
        push    qword [irq_tsc_hz]
        sub     rsp,32
        mov     qword [irq_tsc_hz],1000000000
        mov     ebp,191
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        mov     byte [rax],2
        mov     qword [hda_owner],42
        mov     dword [hda_codec_mask],1
        mov     word [r14+0eh],1
        mov     dword [r14+0x65f10],0x41
        call    .enable
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    .high
        jc      .bad
        mov     word [r14+0eh],5             ; codec now reports its CAD
        call    .expire
        cmp     dword [r14+0x65f10],0x41
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    .attach
        call    fixture_dp_active
        jne     .bad
        ; Restore the budget after a stable second, then lose the
        ; binding with HPD and the CAD 2 status bit still asserted.
        inc     ebp
        add     qword [fixture_time],IRQ_TICK_HZ
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        mov     byte [fixture_xmit],0x80
        add     qword [fixture_time],IRQ_TICK_HZ/4
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        mov     byte [fixture_dp_fault],6
        add     qword [fixture_time],IRQ_TICK_HZ
        call    .attach
        call    .high
        jc      .bad
        call    .expire
        add     qword [fixture_time],IRQ_TICK_HZ
        call    .attach
        cmp     qword [hda_dp_wake_due],0     ; no second pulse on timeout
        jne     .bad
        cmp     byte [hda_dp_cooldown],5
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     byte [fixture_dp_fault],0
        add     qword [fixture_time],IRQ_TICK_HZ*5
        call    .attach
        call    fixture_dp_active
        jne     .bad
        call    .disable
        inc     ebp
        mov     dword [hda_codec_mask],1
        mov     word [r14+0eh],1
        call    .enable
        call    .disable                     ; F7 during low
        cmp     qword [hda_dp_wake_due],0
        jne     .bad
        call    .enable
        mov     word [r14+0eh],5             ; appeared during low
        call    .expire
        cmp     dword [r14+0x65f10],0x41
        jne     .bad
        call    .disable
        mov     word [r14+0eh],1
        call    .enable
        mov     dword [r14+0xc4000],0        ; lost HPD during low
        call    .expire
        mov     dword [r14+0xc4000],1 shl 21
        cmp     dword [r14+0x65f10],0x41
        jne     .bad
        call    .disable
        inc     ebp
        call    .enable
        call    .high
        jc      .bad
        call    .disable                     ; F7 during high
        cmp     dword [r14+0x65f10],0x41
        jne     .bad
        call    .enable
        call    .high
        jc      .bad
        and     dword [r14+0x45404],not (1 shl 30)
        call    .expire
        call    .disable
        cmp     dword [r14+0x65f10],0x8041   ; don't touch unpowered PW2
        jne     .bad
        or      dword [r14+0x45404],1 shl 30
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     dword [r14+0x65f10],0x41
        jne     .bad
        cmp     byte [hda_dp_wake_owned],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     dword [hda_codec_mask],5
        mov     word [r14+0eh],0
        mov     dword [r14+0x65f10],0
        mov     byte [r14+0x100],0
        mov     qword [hda_stream],0
        mov     qword [hda_owner],0
        add     rsp,32
        pop     qword [irq_tsc_hz]
        clc
        ret
.bad:
        add     rsp,32
        pop     qword [irq_tsc_hz]
        stc
        ret
.disable:
        mov     ecx,2
        jmp     hda_dp_control
.enable:
        sub     rsp,40
        mov     ecx,1
        call    hda_dp_control
        add     rsp,40
.attach:
        sub     rsp,40
        call    fixture_dp_scan
        add     rsp,40
        inc     dword [r14+0x70040]
        jmp     fixture_dp_poll
.expire:
        mov     qword [hda_dp_wake_due],1
        jmp     fixture_dp_poll
.high:
        sub     rsp,40
        cmp     qword [hda_dp_wake_due],0
        je      .fail
        mov     qword [hda_dp_wake_due],-1
        call    fixture_dp_poll
        cmp     dword [r14+0x65f10],0x41
        jne     .fail
        call    .expire
        cmp     dword [r14+0x65f10],0x8041
        jne     .fail
        cmp     qword [hda_dp_wake_due],0
        je      .fail
        add     rsp,40
        clc
        ret
.fail:
        add     rsp,40
        stc
        ret

; Literal register images independent of the driver's masks/packing.
; Exercise the full scan, SYNC, codec attach and F7 release for each rate.
fixture_dp_clocks:
        sub     rsp,40
        mov     ebp,80
        lea     rdi,[.rates]
.next:
        mov     eax,[rdi]
        mov     [cfl_clock],eax
        mov     dword [r14+0x65000],0x9abcdef5
        mov     dword [r14+0x65028],0x80434567
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        mov     eax,[rdi+4]
        cmp     [r14+0x65000],eax
        jne     .bad
        mov     eax,[rdi+8]
        cmp     [r14+0x65028],eax
        jne     .bad
        ; Live unrelated bits must survive both polling and restore.
        xor     dword [r14+0x65000],0x40000001
        xor     dword [r14+0x65028],0x40000000
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        cmp     dword [r14+0x65000],0xdabcdef4
        jne     .bad
        cmp     dword [r14+0x65028],0xc0434567
        jne     .bad
        add     rdi,12
        inc     ebp
        cmp     dword [rdi],0
        jne     .next
        ; An inaccessible M must leave N alone and never start the codec.
        mov     dword [r14+0x65028],-1
        mov     dword [fixture_bind_writes],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_bind_writes],0
        jne     .bad
        cmp     dword [r14+0x65000],0xdabcdef4
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     dword [r14+0x65000],0x10000000
        mov     dword [r14+0x65028],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.rates:
        dd 162000,0xb000d2f5,0x80700200
        dd 270000,0xb0105f95,0x80700200
        dd 324000,0xaab0def5,0x80400000     ; automatic, retain unused N
        dd 540000,0xb020bf25,0x80700200
        dd 0

; AFG, pin and converter complete D0 on different desktop ticks. A
; repeated SET would both restart the transition and corrupt undo order.
fixture_power_wait_reads dd 0
fixture_dp_slow_power:
        sub     rsp,40
        mov     ebp,197
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        mov     byte [rax],2
        mov     qword [hda_owner],42
        mov     word [fixture_dp_power+1],0x0103
        mov     byte [fixture_dp_power+5],2
        call    .begin
        mov     edi,1
        call    .step
        jc      .bad
        mov     edi,5
        call    .step
        jc      .bad
        mov     edi,2
        call    .step
        jc      .bad
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        cmp     dword [fixture_dp_power_order],0x152
        jne     .bad
        call    .disable
        jc      .bad
        cmp     dword [fixture_dp_power_order],0x152251
        jne     .bad
        ; Cancel at the pin. The converter must remain untouched.
        inc     ebp
        call    .begin
        mov     edi,1
        call    .step
        jc      .bad
        call    .disable
        jc      .bad
        cmp     dword [fixture_dp_power_order],0x1551
        jne     .bad
        ; Drop HPD after the SST device changed but before DIP setup.
        inc     ebp
        call    .begin
        mov     edi,1
        call    .step
        jc      .bad
        mov     edi,5
        call    .step
        jc      .bad
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        mov     dword [r14+0xc4000],1 shl 21
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        cmp     dword [fixture_dp_power_order],0x152251
        jne     .bad
        call    .disable
        jc      .bad
        ; A stuck AFG consumes 500 ms of elapsed time, not 500 synchronous
        ; calls. A lost GET response aborts before the deadline.
        inc     ebp
        call    .begin
        add     qword [fixture_time],IRQ_TICK_HZ/2-2
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_power_wait_reads],3
        jne     .bad
        mov     ecx,15
        call    fixture_dp_reason
        jne     .bad
        call    .disable
        jc      .bad
        cmp     dword [fixture_dp_power_order],0x11
        jne     .bad
        inc     ebp
        call    .begin
        mov     byte [fixture_dp_power_fault],4
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    .disable
        jc      .bad
        cmp     dword [fixture_dp_power_order],0x11
        jne     .bad
        mov     byte [fixture_dp_power_fault],0
        mov     qword [fixture_dp_power],0
        mov     qword [hda_stream],0
        mov     qword [hda_owner],0
        mov     byte [r14+0x100],0
        add     rsp,40
        clc
        ret
.begin:
        sub     rsp,40
        mov     byte [fixture_dp_power_fault],3
        mov     dword [fixture_dp_power_order],0
        mov     dword [fixture_power_wait_reads],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        add     rsp,40
        ret
.step:
        sub     rsp,40
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        cmp     byte [hda_dp_power_nid],dil
        jne     .bad
        mov     ebx,[fixture_power_wait_reads]
        call    hda_dp_poll                  ; same tick, no extra verb
        cmp     ebx,[fixture_power_wait_reads]
        jne     .bad
        call    fixture_dp_poll
        inc     ebx
        cmp     ebx,[fixture_power_wait_reads]
        jne     .bad
        cmp     byte [hda_dp_busy],0
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        mov     byte [fixture_dp_power+rdi],0
        call    fixture_dp_poll
        add     rsp,40
        clc
        ret
.disable:
        sub     rsp,40
        mov     ecx,2
        call    hda_dp_control
        cmp     byte [hda_dp_power_nid],0
        jne     .bad
        cmp     byte [hda_dp_power],0
        jne     .bad
        cmp     word [fixture_dp_power+1],0x0103
        jne     .bad
        cmp     byte [fixture_dp_power+5],2
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Keep a running analog owner through failed mirror setup and F7 off.
fixture_dp_amp:
        sub     rsp,40
        mov     ebp,44
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        mov     byte [rax],2
        mov     qword [hda_owner],42
        mov     word [fixture_dp_power+1],0x0103
        mov     byte [fixture_dp_power+5],2
        mov     byte [fixture_dp_fault],1
        mov     ecx,1
        call    hda_dp_control
.retry:
        mov     dword [fixture_dp_power_order],0
        mov     byte [fixture_dp_sets],0
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    .power_restored
        jc      .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     byte [fixture_dp_fault],3
        je      .invalid
        cmp     byte [fixture_dp_sets],3    ; combined SET, two restores
        jne     .bad
        inc     byte [fixture_dp_fault]
        jmp     .retry
.invalid:
        cmp     byte [fixture_dp_sets],0    ; invalid initial GET, no SET
        jne     .bad
        mov     byte [fixture_dp_fault],0
        mov     ebp,46
        mov     byte [fixture_dp_power_fault],1
        mov     dword [fixture_dp_power_order],0
        call    .reconnect
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        call    .power_restored
        jc      .bad
        mov     byte [fixture_dp_power_fault],2
        mov     dword [fixture_dp_power_order],0
        call    .reconnect
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     dword [fixture_dp_power_order],0x11
        jne     .bad
        cmp     byte [fixture_dp_power+1],3
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        mov     byte [fixture_dp_power_fault],0
        mov     dword [fixture_dp_power_order],0
        mov     ebp,45
        mov     dword [fixture_dp_wcap],0x400604  ; mono, AFG amp caps
        call    .reconnect
        cmp     word [fixture_dp_gain],0x8507
        jne     .bad
        cmp     qword [fixture_dp_power],0
        jne     .bad
        ; Only the left amp exists. A gain change alone invalidates it.
        mov     byte [fixture_dp_gain],6
        add     qword [fixture_time],24
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    .power_restored
        jc      .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        cmp     byte [fixture_dp_sets],2
        jne     .bad
        mov     dword [fixture_dp_power_order],0
        mov     dword [fixture_dp_wcap],0x400601  ; no amp
        mov     ecx,1
        call    hda_dp_control
        call    .reconnect
        add     qword [fixture_time],24
        call    fixture_dp_poll             ; no amp verbs on a bare pin
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        call    .power_restored
        jc      .bad
        mov     dword [r14+0xc4000],1 shl 21
        mov     qword [fixture_dp_power],0
        mov     ecx,2
        call    hda_dp_control
        cmp     byte [fixture_dp_sets],2
        jne     .bad
        ; Firmware reports both channels unmuted on a mute-only pin.
        ; Each attachment still needs a stereo SET, healthy polls do not.
        mov     ebp,99
        mov     dword [fixture_dp_wcap],0x40060d
        mov     dword [fixture_dp_amp_caps],0x80000000
        mov     word [fixture_dp_gain],0
        mov     byte [fixture_dp_sets],0
        mov     ecx,1
        call    hda_dp_control
        call    .reconnect
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     dword [fixture_dp_last_set],0x3b000
        jne     .bad
        add     qword [fixture_time],24
        call    fixture_dp_poll
        cmp     byte [fixture_dp_sets],1
        jne     .bad
        mov     byte [fixture_dp_gain+1],0x80
        add     qword [fixture_time],23
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     word [fixture_dp_gain],0
        jne     .bad
        cmp     byte [fixture_dp_sets],3
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     byte [fixture_dp_sets],4
        jne     .bad
        cmp     dword [fixture_dp_last_set],0x3b000
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        cmp     word [fixture_dp_gain],0
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     dword [fixture_dp_amp_caps],0x80000f07
        mov     word [fixture_dp_gain],0x8582
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        mov     qword [hda_owner],0
        mov     qword [hda_stream],0
        mov     byte [r14+0x100],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.power_restored:
        cmp     dword [fixture_dp_power_order],0x152251
        jne     .wrong
        cmp     word [fixture_dp_power+1],0x0103
        jne     .wrong
        cmp     byte [fixture_dp_power+5],2
        jne     .wrong
        cmp     byte [hda_dp_power],0
        jne     .wrong
        cmp     dword [hda_codec],0
        jne     .wrong
        cmp     dword [fixture_error],0
        jne     .wrong
        clc
        ret
.wrong:
        stc
        ret
.reconnect:
        sub     rsp,40
        mov     dword [r14+0xc4000],0
        call    fixture_dp_poll
        mov     dword [r14+0xc4000],1 shl 21
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        add     rsp,40
        ret

; The same sink has a segment-3 CTA at odd block 7. Limit every read
; to 1..15 bytes. Compare all 128 bytes, including the final checksum.
fixture_dp_short_reads:
        app_enter
        mov     esi,1
        call    cfl_aux_select
        jc      .bad
        mov     byte [fixture_dpcd_partial],1
        mov     eax,0x90000002
        call    cfl_aux_read
        cmp     eax,-1
        jne     .bad
        mov     byte [fixture_dpcd_partial],0
        mov     byte [hda_dp_block_no],7
        mov     byte [fixture_cap],1
.limit:
        mov     ebx,16
.poll:
        call    hda_dp_block
        cmp     byte [fixture_mot],0
        jne     .bad
        cmp     eax,-2
        jne     .done
        movzx   ecx,byte [hda_dp_block_used]
        add     ecx,7*128
        cmp     ecx,[fixture_offset]
        jne     .bad
        dec     ebx
        jnz     .poll
        jmp     .bad
.done:
        test    eax,eax
        jnz     .bad
        cmp     dword [fixture_offset],8*128
        jne     .bad
        cmp     byte [hda_dp_block_used],0
        jne     .bad
        push    rsi
        lea     rsi,[fixture_multi+7*128]
        lea     rdi,[hda_dp_edid]
        mov     ecx,128
        repe cmpsb
        pop     rsi
        jne     .bad
        inc     byte [fixture_cap]
        cmp     byte [fixture_cap],16
        jb      .limit

        ; The last transaction already sent STOP. Resume at offset 255.
        mov     dword [fixture_truncate],7*128+112
        call    hda_dp_block
        cmp     eax,-2
        jne     .bad
        cmp     byte [hda_dp_block_used],127
        jne     .bad
        mov     dword [fixture_truncate],-1
        call    hda_dp_block
        test    eax,eax
        jnz     .bad
        cmp     dword [fixture_offset],8*128
        jne     .bad
        ; Overlong response on a continuation must discard the prefix.
        mov     byte [fixture_cap],5
        call    hda_dp_block
        cmp     eax,-2
        jne     .bad
        mov     byte [fixture_cap],16
        mov     dword [fixture_overrun],7*128+40
        call    hda_dp_block
        cmp     eax,-1
        jne     .bad
        cmp     byte [hda_dp_block_used],0
        jne     .bad
        cmp     byte [fixture_mot],0
        jne     .bad
        mov     dword [fixture_overrun],-1
        mov     byte [hda_dp_block_no],6
        call    hda_dp_block
        test    eax,eax
        jnz     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret

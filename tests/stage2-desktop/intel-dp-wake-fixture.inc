; Keep HPD high through a long sleep, including partial reads, and
; verify that a working analog owner never loses the shared stream.
fixture_dp_wake_mirror:
        sub     rsp,40
        mov     ebp,144
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        mov     byte [rax],2
        mov     qword [hda_owner],42
        mov     dword [fixture_short],-2
        mov     ecx,1
        call    hda_dp_control
        mov     ebx,DP_ROUTE_ATTEMPTS
.burst:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        dec     ebx
        jnz     .burst
        ; A single retry at each deadline, never a second burst, even
        ; if a scheduled poll is late. No probe on an earlier poll.
        mov     ebp,145
        lea     rdi,[.seconds]
.delay:
        movzx   eax,byte [rdi]
        cmp     al,[hda_dp_cooldown]
        jne     .bad
        imul    eax,IRQ_TICK_HZ
        add     rax,[fixture_time]
        cmp     rax,[hda_dp_ticks]
        jne     .bad
        sub     rax,2
        mov     [fixture_time],rax
        mov     ebx,[fixture_reads]
        call    fixture_dp_poll
        cmp     ebx,[fixture_reads]
        jne     .bad
        call    fixture_dp_scan
        add     ebx,DP_BLOCK_ATTEMPTS
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     byte [fixture_mot],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        inc     rdi
        cmp     byte [rdi],0
        jne     .delay
        ; The base block is now readable. A corrupt extension must
        ; not be mistaken for an authoritative no-audio EDID.
        mov     ebp,146
        mov     dword [fixture_short],-1
        inc     byte [fixture_single+255]
        add     qword [fixture_time],IRQ_TICK_HZ*60
        call    fixture_dp_scan
        dec     byte [fixture_single+255]
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        cmp     byte [hda_dp_cooldown],30
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ*30
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        ; A frozen pipe must only detach the digital mirror.
        mov     ebp,153
        add     qword [fixture_time],IRQ_TICK_HZ-1
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     byte [hda_dp_stalled],1
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        ; The failed attach never earned a new burst. A resumed
        ; counter may wake the 30-second recovery path early.
        cmp     byte [hda_dp_cooldown],30
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        mov     ebp,195
        call    fixture_dp_base_only
        jc      .bad
        call    fixture_dp_active
        jne     .bad
        ; Change TP first while the mirror is live. Never retrain
        ; over AUX or interrupt the analog owner during either switch.
        mov     ebp,0x754
        mov     ebx,[fixture_writes]
.reframe:
        xor     dword [r14+0x64140],1 shl 18
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        xor     dword [fixture_link_reply],0x8000
        call    fixture_cfl_rebind.sample
        cmp     byte [cfl_recovered],0
        jne     .bad
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        mov     ax,[cfl_link_config]
        cmp     ax,[hda_dp_config]
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     ebx,[fixture_writes]
        jne     .bad
        inc     ebp
        cmp     ebp,0x756
        jb      .reframe
        lea     rsi,[.framed]
        call    com1_puts
        ; A new link rate on the same pipe needs new N/M values even
        ; though none of the old registers have been lost.
        mov     ebp,147
        movzx   ebx,word [cfl_link_config]
        mov     dword [cfl_clock],270000
        mov     byte [cfl_link_config],10
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        cmp     byte [hda_dp_cooldown],0
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        cmp     dword [r14+DP_AUD_CFG],0x30105f90
        jne     .bad
        cmp     dword [r14+DP_AUD_CFG+DP_AUD_M],0x300200
        jne     .bad
        ; Changing only the negotiated lane configuration also
        ; invalidates the old route and its presence bit.
        xor     byte [cfl_link_config+1],80h
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_WAIT
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],40h
        jne     .bad
        mov     word [cfl_link_config],bx
        mov     dword [cfl_clock],540000
        mov     ecx,2
        call    hda_dp_control
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.framed db 'CFL-FRAMING-OK',13,10,0
.seconds db 5,10,20,30,30,0

; HPD never drops. A previously stable receiver loses its audio
; presence, then supplies only the base EDID for multiple seconds.
fixture_dp_base_only:
        sub     rsp,40
        inc     dword [r14+0x70040]
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     byte [hda_dp_worked],1
        jne     .bad
        and     dword [r14+DP_AUD_PIN],not 4
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        lea     rax,[fixture_empty]
        mov     [fixture_data],rax
        mov     ebx,[fixture_reads]
        mov     edi,DP_ROUTE_ATTEMPTS-1
.burst:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     ebx
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .bad
        dec     edi
        jnz     .burst
        cmp     byte [hda_dp_cooldown],5
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ*5-2
        call    fixture_dp_poll
        cmp     ebx,[fixture_reads]
        jne     .bad
        call    fixture_dp_scan
        inc     ebx
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     byte [hda_dp_cooldown],10
        jne     .bad
        test    dword [r14+DP_AUD_PIN],4
        jnz     .bad
        call    fixture_dp_original
        jne     .bad
        lea     rax,[fixture_single]
        mov     [fixture_data],rax
        add     qword [fixture_time],IRQ_TICK_HZ*10
        cmp     byte [hda_dp_only],0
        je      .mirror
        mov     edi,[fixture_copies]
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     edi,[fixture_copies]
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        jmp     .retry
.mirror:
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
.retry:
        cmp     ebx,[fixture_reads]
        jne     .bad
        call    fixture_dp_scan
        add     ebx,2
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; A known-good DP-only codec goes away but the port remains connected.
; Verify PCM backpressure, restart and replenishment only after a healthy
; post-attach check, then an early retry triggered by resumed scanout.
fixture_dp_wake_pcm:
        sub     rsp,40
        mov     ebp,148
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        inc     dword [r14+0x70040]
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     byte [hda_dp_worked],1
        jne     .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        mov     edi,[fixture_copies]
        and     dword [r14+DP_AUD_PIN],not 4
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        mov     ebp,149
        mov     byte [fixture_bad_format],1
        mov     ebx,DP_ROUTE_ATTEMPTS-1
.fail:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        dec     ebx
        jnz     .fail
        mov     byte [fixture_bad_format],0
        cmp     byte [hda_dp_cooldown],5
        jne     .bad
        ; PENDING and WRITE are not allowed to issue an AUX scan.
        mov     ebx,[fixture_reads]
        add     qword [fixture_time],IRQ_TICK_HZ*5
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     edi,[fixture_copies]
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        mov     ebp,150
        mov     dword [fixture_sample],0x31415926
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        inc     edi
        cmp     edi,[fixture_copies]
        jne     .bad
        mov     eax,[fixture_sample]
        cmp     dword [r14+0x2000],eax
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     byte [fixture_tag],48
        jne     .bad
        cmp     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS-1
        jne     .bad
        inc     dword [r14+0x70040]
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     byte [hda_dp_attempt],0
        jne     .bad
        cmp     byte [hda_dp_cooldown],0
        jne     .bad
        ; Wrap is progress. The attach deadline has already expired.
        mov     ebp,154
        mov     dword [r14+0x70040],-1
        add     qword [fixture_time],DP_CHECK_TICKS-1
        call    fixture_dp_poll
        inc     dword [r14+0x70040]
        add     qword [fixture_time],DP_CHECK_TICKS-1
        call    fixture_dp_poll
        cmp     dword [hda_dp_frame],0
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ-DP_CHECK_TICKS-1
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        ; A client reaches the deadline before the next desktop poll.
        mov     ebx,[fixture_reads]
        add     qword [fixture_time],DP_CHECK_TICKS
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        call    pcm_pending
        cmp     eax,FS_EBUSY
        jne     .bad
        cmp     byte [hda_dp_stalled],1
        jne     .bad
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     edi,[fixture_copies]
        jne     .bad
        cmp     byte [r14+0x100],0
        jne     .bad
        cmp     qword [hda_owner],0
        jne     .bad
        mov     ebp,155
        inc     dword [r14+0x70040]
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        call    fixture_dp_write
        cmp     eax,FS_EBUSY
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        inc     edi
        cmp     edi,[fixture_copies]
        jne     .bad
        mov     ebp,196
        call    fixture_dp_base_only
        jc      .bad
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     ebp,151
        ; No frame arrives after the presence bit reaches the display.
        mov     ecx,1
        call    hda_dp_control
        call    .stall
        jc      .bad
        cmp     byte [hda_dp_stalled],1
        jne     .bad
        mov     ebx,[fixture_reads]
        call    fixture_dp_poll
        cmp     ebx,[fixture_reads]
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        ; The wake frame itself does not satisfy the new SYNC.
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_write
        cmp     eax,4
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     ebp,152
        mov     ecx,1
        call    hda_dp_control
        call    .stall
        jc      .bad
        mov     ecx,2
        call    hda_dp_control
        mov     ebx,[fixture_reads]
        inc     dword [r14+0x70040]
        add     qword [fixture_time],IRQ_TICK_HZ*120
        call    hda_dp_autostart
        call    fixture_dp_poll
        cmp     ebx,[fixture_reads]
        jne     .bad
        cmp     byte [hda_dp_state],DP_OFF
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        add     rsp,40
        clc
        ret
.stall:
        sub     rsp,40
        mov     ebx,DP_ROUTE_ATTEMPTS
.again:
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_scan
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .bad
        add     qword [fixture_time],IRQ_TICK_HZ
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        dec     ebx
        jnz     .again
        add     rsp,40
        ret
.bad:
        add     rsp,40
        stc
        ret

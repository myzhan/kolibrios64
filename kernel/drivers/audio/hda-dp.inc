; Coffee Lake SST. Optional analog mirror or sole PCM output. All access
; is serialized with analog verbs on the desktop BSP.
HDA_DP_CODEC = 0x8086280b
HDA_CNP_IDISP = 2                      ; Intel iDisp SDI/CAD
HSW_AUD_CHICKENBIT = 0x65f10
SKL_AUD_CODEC_WAKE_SIGNAL = 1 shl 15
DP_OFF = 0
DP_WAIT = 1
DP_SYNC = 2
DP_ON = 3
DP_NO_PCM = 4
DP_NO_HDA = 5
DP_AUD_PIN = 0x650c0
DP_AUD_CFG = 0x65000
DP_AUD_M = 0x28                       ; relative to this pipe's AUD_CFG
DP_N_MODE = 0x300f0000                ; DP index, program enable, HDMI clock
DP_N_FIELDS = DP_N_MODE or 0x0ff0fff0
DP_M_FIELDS = 0x003fffff              ; index, program enable, 20-bit M
DP_BLOCK_ATTEMPTS = 3
DP_ROUTE_ATTEMPTS = 3
DP_CHECK_TICKS = IRQ_TICK_HZ / 4
DP_RECOVERY_MIN = 5                    ; seconds, one probe per deadline
DP_RECOVERY_MAX = 30

; SYSTEM_HDA_DP, operation 4. Bits 11..15 extend the operation 3
; snapshot with one reason. Values 1..3 are CFL_FRAME_PATH/POWER/MMIO.
DP_WHY_TRAIN = 4
DP_WHY_HPD = 5
DP_WHY_DPCD = 6
DP_WHY_CONFIG = 7
DP_WHY_LANES = 8
DP_WHY_CHANGED = 9
DP_WHY_EDID = 10
DP_WHY_BAD_EDID = 11
DP_WHY_STALL = 12
DP_WHY_NO_CAD = 13
DP_WHY_CODEC_ID = 14
DP_WHY_CODEC_POWER = 15
DP_WHY_ROUTE = 16
DP_WHY_CLOCK = 17
DP_WHY_PIN = 18
DP_WHY_VERIFY = 19
DP_WHY_WAKE = 20
DP_WHY_VERB = 21

; Start the same asynchronous scan as F7 once the firmware SST link
; is stable. The poller owns subsequent retries, hotplug and retraining.
hda_dp_autostart:
        cmp     byte [hda_dp_auto],0
        je      .out
        cmp     byte [cfl_active],1
        jne     .out
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .out
        cmp     byte [cfl_sink],7
        jne     .out
        call    hda_dp_sink_config
        jz      .out
        sub     rsp,40
        call    hda_dp_display
        jc      .done
        mov     ecx,1
        call    hda_dp_control
.done:
        add     rsp,40
.out:
        ret

hda_dp_control:
        test    rcx,rcx
        jz      .query
        cmp     rcx,5
        je      .playback
        cmp     rcx,4
        je      .detail
        cmp     rcx,3
        je      .diagnostic
        cmp     rcx,2
        je      .off
        cmp     rcx,1
        jne     .invalid
        cmp     byte [hda_dp_state],DP_OFF
        je      .enable
        mov     byte [hda_dp_auto],0    ; PCM may have already selected iDisp
        jmp     .query
.enable:
        cmp     byte [cfl_active],1
        jne     .invalid
        ; Only an enable request on a locked link can retire a cached
        ; early failure. Never reset a live adapter or retry from a query.
        cmp     byte [hda_dp_deferred],1
        jne     .prepare
        cmp     byte [pcm_backend],0
        jne     .prepare
        cmp     dword [hda_probed],FS_EIO
        jne     .prepare
        call    hda_dp_display
        jc      .invalid
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .invalid
        cmp     byte [cfl_sink],7
        jne     .invalid
        call    hda_dp_sink_config
        jz      .invalid
        mov     byte [hda_dp_deferred],2
        mov     dword [hda_probed],0
.prepare:
        ; The desktop can lose the pipe between VMODE's snapshot and
        ; an F7/F8 request. A rejected request must not cancel autostart.
        mov     byte [hda_dp_auto],0
        sub     rsp,40
        call    pcm_prepare
        add     rsp,40
        cmp     byte [hda_dp_state],DP_OFF   ; first probe may have armed DP
        jne     .query
        mov     byte [hda_dp_state],DP_NO_HDA
        mov     byte [hda_dp_fault],0
        mov     byte [hda_dp_stalled],0   ; don't report a previous sink's timeout
        cmp     byte [pcm_backend],PCM_HDA
        jne     .query
        call    hda_dp_supported
        jc      .query
        sub     rsp,40
        call    hda_dp_start
        add     rsp,40
.query:
        movzx   eax,byte [hda_dp_state]
        ret
.playback:
        ; Read only the cached failure. Do not probe, acknowledge status
        ; or disturb a running stream, even while DP is disabled.
        mov     eax,[hda_playback_fault]
        ret
.detail:
        sub     rsp,40
        call    hda_dp_reason
        add     rsp,40
        mov     edx,eax
        shl     edx,11
        jmp     .pack
.diagnostic:
        xor     edx,edx
.pack:
        ; Snapshot only. Never start PCM, touch AUX, or override F7.
        mov     eax,[hda_codec_mask]
        and     eax,0x7fff
        shl     eax,16
        cmp     byte [hda_dp_auto],0
        setne   ah
        cmp     byte [cfl_has_hpd],0
        je      .link
        or      ah,2
.link:
        cmp     word [cfl_link_config],0
        je      .state
        or      ah,4
.state:
        mov     al,[hda_dp_state]
        or      eax,edx
        ret
.off:
        mov     byte [hda_dp_auto],0
        sub     rsp,40
        cmp     qword [hda_dp_wake_due],0
        je      .release
        call    hda_dp_wake_clear
.release:
        call    hda_dp_release
        add     rsp,40
        mov     byte [hda_dp_port],0
        mov     byte [hda_dp_state],DP_OFF
        xor     eax,eax
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

; Read cached observations only. Even a lost pipe can be reported
; after cfl_frame stopped accessing its registers. Never probe hardware
; from a status request or label an ordinary non-Intel GOP as faulty.
hda_dp_reason:
        cmp     byte [hda_dp_state],DP_OFF
        jne     .state
        cmp     byte [hda_dp_auto],0
        je      .none
        cmp     qword [cfl_regs],0
        je      .none
.state:
        mov     eax,DP_WHY_WAKE
        cmp     byte [hda_dp_wake_owned],0
        jne     .out
        cmp     byte [hda_dp_state],DP_WAIT
        jbe     .link
        cmp     byte [hda_dp_state],DP_NO_PCM
        jb      .none
        ja      .failure
        mov     eax,DP_WHY_BAD_EDID
        cmp     byte [hda_dp_incomplete],0
        jne     .out
        jmp     .none
.failure:
        mov     eax,DP_WHY_STALL
        cmp     byte [hda_dp_stalled],0
        jne     .out
        movzx   eax,byte [hda_dp_fault]
        ret
.link:
        cmp     byte [cfl_active],1
        je      .active
        movzx   eax,byte [cfl_frame_fault]
        test    eax,eax
        jnz     .out
.path:
        mov     eax,CFL_FRAME_PATH
        ret
.active:
        call    hda_dp_display
        jc      .path
        mov     eax,DP_WHY_HPD
        cmp     byte [cfl_phase],CFL_UNPLUGGED
        je      .out
        mov     eax,DP_WHY_TRAIN
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .out
        mov     eax,DP_WHY_DPCD
        test    byte [cfl_sink],1
        jz      .out
        mov     eax,DP_WHY_CONFIG
        test    byte [cfl_sink],2
        jz      .out
        mov     eax,DP_WHY_LANES
        test    byte [cfl_sink],4
        jz      .out
        mov     eax,DP_WHY_CONFIG
        call    hda_dp_sink_config
        jz      .out
        cmp     byte [hda_dp_state],DP_OFF
        je      .none
        movzx   eax,byte [hda_dp_fault]
        ret
.none:
        xor     eax,eax
.out:
        ret

; The CNP controller at 00:1f.3 can be probed before the display
; engine. This hint survives failure rollback and never owns resources.
hda_dp_defer:
        cmp     byte [hda_dp_deferred],0
        jne     .out
        cmp     dword [hda_controller_bdf],0x8000fb00
        jne     .out
        mov     eax,[hda_controller_id]
        call    hda_is_cnp
        jne     .out
        cmp     byte [cfl_active],1
        jne     .early
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .early
        cmp     byte [cfl_sink],7
        je      .out
.early:
        mov     byte [hda_dp_deferred],1
.out:
        ret

hda_dp_supported:
        cmp     dword [hda_controller_bdf],0x8000fb00  ; 00:1f.3
        jne     hda_dp_display.bad
        mov     eax,[hda_controller_id]
        call    hda_is_cnp
        jne     hda_dp_display.bad
hda_dp_display:
        cmp     byte [cfl_active],1
        jne     .bad
        cmp     qword [cfl_regs],0
        je      .bad
        cmp     qword [cfl_pipe_base],0
        je      .bad
        movzx   eax,byte [cfl_port]
        dec     eax
        cmp     eax,2
        ja      .bad
        cmp     byte [cfl_pipe],2
        ja      .bad
        clc
        ret
.bad:
        stc
        ret

; DX = locked rate and lane configuration. The stricter cfl_link_config
; remains exclusive to routes the video driver can safely retrain.
hda_dp_sink_config:
        mov     dx,[cfl_link_config]
        test    dx,dx
        jnz     .out
        mov     dx,[cfl_sink_config]
        test    dx,dx
.out:
        ret

hda_dp_start:
        mov     byte [hda_dp_fault],0
        mov     qword [hda_dp_next],0
; Forget the old sink, including a partially read extension and any
; exhausted retry budget. Only external ports B..D (1..3) are eligible.
hda_dp_restart:
        mov     eax,[cfl_clock]
        mov     [hda_dp_rate],eax
        call    hda_dp_sink_config
        mov     [hda_dp_config],dx
        mov     al,[cfl_port]
        mov     [hda_dp_port],al
        mov     al,[cfl_pipe]
        mov     [hda_dp_pipe],al
        mov     byte [hda_dp_attempt],0
        mov     byte [hda_dp_cooldown],0
        mov     byte [hda_dp_worked],0
        mov     byte [hda_dp_wake_tried],0
hda_dp_rescan:
        mov     byte [hda_dp_compact],0
        mov     byte [hda_dp_incomplete],0
        mov     byte [hda_dp_stalled],0
        mov     byte [hda_dp_block_no],0
        mov     byte [hda_dp_block_used],0
        mov     byte [hda_dp_block_tries],0
        mov     byte [hda_dp_state],DP_WAIT
        ret

; Check live HPD even between desktop polls. R14 = display registers,
; EDX = frame number on success. On CF, distinguish a changed link from
; failed audio enable readback on the same sink (bounded retry budget).
hda_dp_link:
        ; HPD and Maud/Naud can survive a lost codec binding. Share one
        ; deadline between desktop polls and DP-only PENDING / WRITE.
        cmp     byte [hda_dp_state],DP_ON
        jne     hda_dp_link_status
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_ticks]
        jb      hda_dp_link_status
        sub     rsp,40
        call    hda_dp_link_status
        lea     rsp,[rsp+40]
        jc      .return
        app_enter
        call    hda_dp_begin
        mov     eax,[hda_dp_address]
        mov     [hda_codec],eax
        call    hda_dp_verify
        setc    bl
        call    hda_dp_end
        call    hda_dp_schedule_check
        mov     al,bl
        app_leave
        test    al,al
        jnz     hda_dp_link_status.verify
        sub     rsp,40
        call    hda_dp_link_status         ; HPD may fall during the verbs
        lea     rsp,[rsp+40]
        jc      .return
        ; Presence and codec readback can outlive a frozen scanout.
        ; Sample at the shared verify cadence, including direct PCM I/O.
        mov     rax,[irq_tick_count]
        cmp     edx,[hda_dp_frame]
        jne     .advanced
        cmp     rax,[hda_dp_frame_until]
        jb      .ok
        mov     byte [hda_dp_stalled],1
        jmp     hda_dp_link_status.fault
.advanced:
        mov     [hda_dp_frame],edx
        lea     rcx,[rax+IRQ_TICK_HZ]
        mov     [hda_dp_frame_until],rcx
        ; Do not replenish the burst on attach alone. A codec that
        ; immediately loses its settings must reach the slow retry path.
        cmp     rax,[hda_dp_confirm]
        jb      .ok
        mov     byte [hda_dp_attempt],0
        mov     byte [hda_dp_cooldown],0
        mov     byte [hda_dp_worked],1
        mov     byte [hda_dp_wake_tried],0
.ok:
        clc
.return:
        ret

hda_dp_schedule_check:
        mov     rax,[irq_tick_count]
        add     rax,DP_CHECK_TICKS
        mov     [hda_dp_ticks],rax
        ret

; R14 = display BAR, R9D = frame, DX = locked DPCD configuration.
; Controller reset can precede hda_dp_start, so check the live source
; separately from the binding saved by the DP poller.
hda_dp_source:
        call    hda_dp_display
        jc      .lost
        call    cfl_frame
        test    eax,eax
        jz      .lost
        mov     r9d,edx
        mov     r14,[cfl_regs]
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .lost
        cmp     byte [cfl_sink],7
        je      .check_hpd
        ; A single incomplete periodic sample must not flush active PCM.
        ; Never attach, restart or accept a new source on this grace path.
        cmp     byte [hda_dp_state],DP_ON
        jne     .lost
        cmp     byte [hda_dp_owned],2
        jne     .lost
        mov     rax,[irq_tick_count]
        cmp     rax,[cfl_audio_hold_until]
        jae     .lost
        cmp     byte [cfl_has_hpd],1
        jne     .lost
        cmp     word [cfl_link_config],0
        je      .lost
.check_hpd:
        call    cfl_connected
        test    eax,eax
        jz      .no_hpd
        mov     byte [cfl_audio_hpd],1
        jmp     .port
.no_hpd:
        ; Some GOPs leave PCH hotplug detection disabled. Never treat
        ; inaccessible MMIO or a falling edge as an unmonitored port.
        cmp     edx,-1
        je      .mmio
        cmp     byte [cfl_has_hpd],0
        jne     .hpd
        cmp     byte [cfl_audio_hpd],0
        jne     .hpd
        cmp     word [cfl_link_config],0
        jne     .hpd
.port:
        call    hda_dp_sink_config
        jz      .lost
        call    cfl_framing             ; TP can change between display polls
        jc      .lost
        clc
        ret
.mmio:
        mov     byte [hda_dp_fault],CFL_FRAME_MMIO
        jmp     .failed
.hpd:
        mov     byte [hda_dp_fault],DP_WHY_HPD
        jmp     .failed
.lost:
        ; Don't retain a codec failure while re-binding a changed link.
        mov     byte [hda_dp_fault],DP_WHY_CHANGED
.failed:
        stc
        ret

hda_dp_link_status:
        call    hda_dp_source
        jc      .lost
        cmp     dx,[hda_dp_config]
        jne     .changed
        mov     al,[cfl_port]
        cmp     al,[hda_dp_port]
        jne     .changed
        mov     al,[cfl_pipe]
        cmp     al,[hda_dp_pipe]
        jne     .changed
        ; The pipe and HPD can survive a modeset or retraining at a
        ; different rate. The previous Maud/Naud no longer apply.
        mov     edx,[cfl_clock]
        cmp     edx,[hda_dp_rate]
        jne     .changed
        cmp     byte [hda_dp_owned],0
        je      .valid
        movzx   ecx,al
        shl     ecx,2
        add     ecx,2
        mov     eax,[r14+DP_AUD_PIN]
        cmp     eax,-1
        je      .pin
        bt      eax,ecx
        jnc     .pin
        ; Presence alone doesn't prove that the programmed clock survived
        ; codec power-up, or that it is still usable between desktop polls.
        mov     r10d,[hda_dp_n_mask]
        test    r10d,r10d
        jz      .valid
        movzx   ecx,byte [hda_dp_pipe]
        shl     ecx,8
        lea     rcx,[r14+rcx+DP_AUD_CFG]
        mov     eax,[rcx]
        and     eax,r10d
        cmp     eax,[hda_dp_n_target]
        jne     .clock
        mov     eax,[rcx+DP_AUD_M]
        and     eax,DP_M_FIELDS
        cmp     eax,[hda_dp_m_target]
        jne     .clock
.valid:
        mov     edx,r9d
        clc
        ret
.changed:
        mov     byte [hda_dp_fault],DP_WHY_CHANGED
.lost:
        mov     eax,APP_ENOENT
        stc
        ret
.verify:
        mov     byte [hda_dp_fault],DP_WHY_VERIFY
        jmp     .fault
.clock:
        mov     byte [hda_dp_fault],DP_WHY_CLOCK
        jmp     .fault
.pin:
        mov     byte [hda_dp_fault],DP_WHY_PIN
.fault:
        mov     eax,FS_EIO
        stc
        ret

; Both PENDING (before the mixer renders) and WRITE (direct clients)
; must backpressure the caller without accepting data or starting DMA.
hda_dp_ready:
        cmp     byte [hda_dp_state],DP_OFF
        je      .missing
        push    r14
        sub     rsp,32
        call    hda_dp_link
        jnc     .live
        cmp     eax,FS_EIO
        jne     .lost
        call    hda_dp_error
        jmp     .live
.lost:
        call    hda_dp_release
        call    hda_dp_restart
        add     rsp,32
        pop     r14
.missing:
        mov     eax,APP_ENOENT
        ret
.live:
        add     rsp,32
        pop     r14
        xor     eax,eax
        cmp     byte [hda_dp_state],DP_ON
        je      .out
        mov     eax,FS_EBUSY
        cmp     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS
        jb      .out
        ; Keep a previously stable sink under backpressure during
        ; sleep. A probe of a never-working sink retains its old error.
        cmp     byte [hda_dp_cooldown],0
        je      .terminal
        cmp     byte [hda_dp_worked],0
        jne     .out
.terminal:
        cmp     byte [hda_dp_state],DP_NO_PCM
        je      .missing
        mov     eax,FS_EIO
.out:
        ret

; A locked firmware link without training authorization needs a fresh
; AUX sample before either enable step. Do this only on the desktop,
; never during PCM queries or writes. cfl_probe_sink issues no DPCD SET.
hda_dp_recheck_sink:
        cmp     word [cfl_link_config],0
        jne     hda_dp_link
        sub     rsp,40
        call    cfl_probe_sink
        add     rsp,40
        jmp     hda_dp_link

; Wait for an actual scanout frame after asserting audio presence. Never
; block the desktop waiting for a vblank, or issue verbs during retraining.
hda_dp_poll:
        cmp     qword [hda_dp_wake_due],0
        jne     hda_dp_wake_poll
        cmp     byte [hda_dp_wake_owned],0
        je      .route
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_wake_retry]
        jb      .return
        sub     rsp,40
        call    hda_dp_wake_end
        add     rsp,40
        cmp     byte [hda_dp_wake_owned],0
        jne     .return
.route:
        cmp     byte [hda_dp_port],0       ; disabled or unsupported controller
        je      .return
        mov     rax,[irq_tick_count]
        cmp     [hda_dp_next],rax
        ja      .return
        inc     rax
        mov     [hda_dp_next],rax
        app_enter
        call    hda_dp_link
        jc      .lost
        cmp     byte [hda_dp_state],DP_WAIT
        je      .probe
        cmp     byte [hda_dp_state],DP_ON
        je      .out
        cmp     byte [hda_dp_state],DP_SYNC
        jne     .retry
        cmp     byte [hda_dp_power_nid],0
        jne     .power
        cmp     edx,[hda_dp_frame]
        jne     .configure
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_ticks]
        jb      .out
        mov     byte [hda_dp_stalled],1
        jmp     .error
.retry:
        cmp     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS
        jb      .deadline
        cmp     byte [hda_dp_cooldown],0
        je      .out                    ; confirmed unsupported output
        cmp     byte [hda_dp_stalled],0
        je      .deadline
        cmp     edx,[hda_dp_frame]
        jne     .resume                 ; scanout resumed with HPD still high
.deadline:
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_ticks]
        jb      .out
.resume:
        cmp     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS
        jb      .scan
        ; One slow probe, not a new burst. WAIT and SYNC now backpressure
        ; writes until a fresh EDID and a post-enable frame are available.
        mov     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS-1
.scan:
        call    hda_dp_rescan
.probe:
        mov     byte [hda_dp_fault],DP_WHY_EDID
        call    hda_dp_edid_pcm
        test    eax,eax
        js      .out
        jz      .no_pcm
        call    hda_dp_recheck_sink         ; AUX may outlast the active link
        jc      .lost
        mov     byte [hda_dp_fault],DP_WHY_PIN
        movzx   ecx,byte [hda_dp_pipe]
        shl     ecx,2
        add     ecx,2
        cmp     dword [r14+DP_AUD_PIN],-1
        je      .error
        bts     dword [r14+DP_AUD_PIN],ecx
        mov     byte [hda_dp_owned],1
        mov     eax,[r14+DP_AUD_PIN]
        cmp     eax,-1
        je      .error
        bt      eax,ecx
        jnc     .error
        ; A frame during the EDID transfer cannot satisfy the wait.
        ; Sample only after the presence write has reached the display.
        call    cfl_frame
        test    eax,eax
        jz      .lost
        mov     [hda_dp_frame],edx
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [hda_dp_ticks],rax
        mov     byte [hda_dp_state],DP_SYNC
        jmp     .out
.power:
        ; One GET per desktop tick. Return the controller to the analog
        ; codec between samples, keeping the original power undo log.
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_ticks]
        ja      .error
        mov     rbx,r14
        call    hda_dp_begin
        mov     eax,[hda_dp_address]
        mov     [hda_codec],eax
        movzx   ecx,byte [hda_dp_power_nid]
        mov     edx,HDA_GET_POWER
        call    hda_verb
        call    hda_dp_end                  ; preserves CF and EAX
        mov     r14,rbx
        jc      .error
        test    eax,HDA_POWER_ERROR
        jnz     .error
        test    al,al
        jz      .awake
        mov     rax,[irq_tick_count]
        cmp     rax,[hda_dp_ticks]
        jb      .out
        jmp     .error
.awake:
        call    hda_dp_recheck_sink
        jc      .lost
        jmp     .attach
.configure:
        call    hda_dp_recheck_sink
        jc      .lost
        cmp     dword [r14+DP_AUD_PIN],-1
        je      .error
        movzx   ecx,byte [hda_dp_pipe]
        mov     eax,ecx
        shl     eax,8
        shl     ecx,2
        btr     dword [r14+DP_AUD_PIN],ecx    ; software EDID, no hardware ELD
        lea     rsi,[r14+rax+DP_AUD_CFG]
        mov     byte [hda_dp_fault],DP_WHY_CLOCK
        call    hda_dp_clock
        jc      .error
        call    hda_dp_link                 ; flush and verify before any verb
        jc      .lost
.attach:
        call    hda_dp_attach
        test    eax,eax
        js      .out
        jz      .error
        call    hda_dp_link                 ; HPD can fall during power-up
        jc      .lost
        mov     [hda_dp_frame],edx
        call    hda_dp_schedule_check
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [hda_dp_confirm],rax
        mov     [hda_dp_frame_until],rax
        mov     byte [hda_dp_state],DP_ON
        mov     byte [hda_dp_fault],0
        jmp     .out
.lost:
        cmp     eax,FS_EIO
        je      .error
        call    hda_dp_release
        call    hda_dp_restart
        jmp     .out
.no_pcm:
        mov     byte [hda_dp_state],DP_NO_PCM
        call    hda_dp_backoff
        jmp     .out
.error:
        call    hda_dp_error
.out:
        app_leave
.return:
        ret

hda_dp_error:
        sub     rsp,40
        call    hda_dp_release
        add     rsp,40
        mov     byte [hda_dp_state],DP_NO_HDA
hda_dp_backoff:
        inc     byte [hda_dp_attempt]
        mov     eax,IRQ_TICK_HZ
        cmp     byte [hda_dp_attempt],DP_ROUTE_ATTEMPTS
        jb      .schedule
        ; An unresponsive sink can wake without any HPD edge. Only
        ; the desktop poller starts E-DDC or binds a converter again.
        cmp     byte [hda_dp_state],DP_NO_PCM
        jne     .slow
        cmp     byte [hda_dp_incomplete],0
        jne     .slow
        ; With HPD still asserted a sleeping sink can present a valid
        ; base block without its previous audio extension. Keep polling
        ; that previously stable route, never enable it on stale EDID.
        cmp     byte [hda_dp_worked],0
        je      .unsupported
        cmp     byte [hda_dp_last_block],0
        je      .slow
.unsupported:
        mov     byte [hda_dp_cooldown],0
        jmp     .schedule
.slow:
        movzx   eax,byte [hda_dp_cooldown]
        add     eax,eax
        jnz     .cap
        mov     eax,DP_RECOVERY_MIN
.cap:
        cmp     eax,DP_RECOVERY_MAX
        jbe     .delay
        mov     eax,DP_RECOVERY_MAX
.delay:
        mov     [hda_dp_cooldown],al
        imul    eax,IRQ_TICK_HZ
.schedule:
        add     rax,[irq_tick_count]
        mov     [hda_dp_ticks],rax
        ret

; RSI = pipe AUD_CFG. Linux i915 dp_aud_n_m at 48 kHz:
; link_Hz * Maud / Naud = 512 * 48000. Keep automatic mode for
; other firmware clocks, leaving the unused split N value untouched.
hda_dp_clock:
        mov     eax,[rsi]
        cmp     eax,-1
        je      .bad
        mov     edx,[rsi+DP_AUD_M]
        cmp     edx,-1
        je      .bad
        mov     [hda_dp_n_old],eax
        mov     [hda_dp_m_old],edx
        mov     ecx,[cfl_clock]
        mov     r8d,3375
        cmp     ecx,162000
        je      .fixed
        mov     r8d,5625
        cmp     ecx,270000
        je      .fixed
        mov     r8d,11250
        cmp     ecx,540000
        je      .fixed
        mov     ecx,DP_N_MODE
        mov     r8d,1 shl 29
        xor     r9d,r9d
        jmp     .apply
.fixed:
        mov     ecx,DP_N_FIELDS
        mov     r9d,r8d
        and     r8d,0xfff
        shl     r8d,4                      ; N[11:0] in bits 15:4
        shr     r9d,12
        shl     r9d,20                     ; N[19:12] in bits 27:20
        or      r8d,r9d
        or      r8d,3 shl 28
        mov     r9d,(3 shl 20) or 512
.apply:
        mov     [hda_dp_n_mask],ecx
        mov     [hda_dp_n_target],r8d
        mov     [hda_dp_m_target],r9d
        not     ecx
        and     eax,ecx
        or      eax,r8d
        mov     [rsi],eax
        and     edx,not DP_M_FIELDS
        or      edx,r9d
        mov     [rsi+DP_AUD_M],edx
        clc
        ret
.bad:
        stc
        ret

; Like drm_do_probe_ddc_edid, omit the segment write for blocks 0 and 1.
; Re-select segment and byte offset after each STOP. A sink may ACK a
; shorter read. Keep the received prefix across ticks, but never leave
; the bus held or issue more than eight data requests per poll.
hda_dp_block:
        app_enter
        lea     rdi,[hda_dp_edid]
        movzx   r12d,byte [hda_dp_block_used]
        add     rdi,r12
        mov     byte [hda_dp_block_used],0   ; restart at zero on error
        mov     ebx,8
        cmp     byte [hda_dp_block_no],2
        jb      .offset
        mov     r15d,0x40003000
        call    .start
        jc      .bad_start
        movzx   edx,byte [hda_dp_block_no]
        shr     edx,1
        mov     eax,r15d
        call    cfl_aux_write
        test    eax,eax
        jnz     .abort
        call    .budget
.offset:
        mov     r15d,0x40005000
        call    .start
        jc      .bad_start
        movzx   edx,byte [hda_dp_block_no]
        and     edx,1
        shl     edx,7
        or      edx,r12d
        mov     eax,r15d
        call    cfl_aux_write
        test    eax,eax
        jnz     .abort
        call    .budget
        mov     r15d,0x50005000
        call    .start
        jc      .bad_start
        mov     ebp,16
        test    r12d,r12d
        jz      .next
        movzx   ebp,byte [hda_dp_read_max]
.next:
        mov     r13d,128
        sub     r13d,r12d
        cmp     r13d,ebp
        cmova   r13d,ebp
        lea     eax,[r15+r13-1]
        dec     ebx
        cmp     byte [hda_dp_compact],0
        je      .read
        test    ebx,ebx
        jz      .stop
        lea     ecx,[r12+r13]
        cmp     ecx,128
        jb      .read
.stop:
        and     eax,not 0x40000000
.read:
        mov     r13d,eax
        call    cfl_aux_read
        cmp     eax,-1
        je      .failed
        ; After a delayed read, close this slice at the first possible
        ; STOP. A compact bridge needs one last transfer with MOT clear.
        test    r8d,r8d
        jz      .bytes
        test    ebx,ebx
        jz      .bytes
        xor     ebx,ebx
        mov     bl,[hda_dp_compact]
.bytes:
        mov     ebp,edx                     ; adapt to a shorter response
        add     r12d,edx
        mov     ecx,3                       ; first word also held the ACK
        mov     r8d,8
.copy:
        stosb
        dec     edx
        jz      .received
        shr     eax,8
        dec     ecx
        jnz     .copy
        mov     eax,[rsi+r8]
        bswap   eax
        add     r8d,4
        mov     ecx,4
        jmp     .copy
.received:
        test    r13d,0x40000000
        jz      .closed
        cmp     r12d,128
        je      .close
        test    ebx,ebx
        jnz     .next
.close:
        call    .release
        test    eax,eax
        jnz     .fallback
.closed:
        cmp     r12d,128
        je      .complete
        mov     [hda_dp_read_max],bpl
        mov     [hda_dp_block_used],r12b
        mov     eax,-2
        jmp     .out
.complete:
        xor     eax,eax
        mov     ecx,128
.sum:
        add     al,[rdi+rcx-129]
        loop    .sum
        jmp     .out
.failed:
        test    r13d,0x40000000
        jz      .error
.abort:
        cmp     byte [hda_dp_compact],0
        je      .bare_abort
        mov     eax,0x10005000              ; legacy bridge needs STOP on data
        call    cfl_aux_read
        jmp     .error
.bare_abort:
        call    .release
        jmp     .error
.bad_start:
        call    .release
.fallback:
        ; Retry from byte zero on the next poll. A fresh scan always
        ; negotiates framing again, including after replacing a monitor.
        mov     byte [hda_dp_compact],1
.error:
        mov     eax,-1
.out:
        app_leave
        ret

; R15D keeps the address and direction through a deferred write.
; Explicit START also issues the repeated START on direction changes.
.start:
        cmp     byte [hda_dp_compact],0
        jne     .ready
        mov     eax,r15d
        sub     rsp,40
        call    cfl_aux_address
        add     rsp,40
        test    eax,eax
        jnz     .rejected
.budget:
        test    r8d,r8d
        jz      .ready
        mov     ebx,1
.ready:
        clc
        ret
.rejected:
        stc
        ret
.release:
        mov     eax,r15d
        and     eax,not 0x40000000
        jmp     cfl_aux_address

; One 128-byte transfer per desktop tick, even for 255 extensions. EAX
; is -1 while scanning, 0 without usable PCM, 1 on a validated match.
hda_dp_edid_pcm:
        app_enter
        movzx   esi,byte [hda_dp_port]
        call    cfl_aux_select
        jc      .retry
        call    hda_dp_block
        cmp     eax,-2
        je      .pending
        test    eax,eax
        jnz     .retry
        lea     rdi,[hda_dp_edid]
        cmp     byte [hda_dp_block_no],0
        jne     .extension
        mov     rax,0x00ffffffffffff00
        cmp     [rdi],rax
        jne     .retry
        cmp     byte [rdi+18],1
        jne     .retry
        mov     al,[rdi+126]
        mov     [hda_dp_last_block],al
        jmp     .advance
.extension:
        cmp     byte [rdi],0
        je      .retry
        call    hda_dp_extension_pcm
        test    eax,eax
        jnz     .done
.advance:
        mov     al,[hda_dp_block_no]
        cmp     al,[hda_dp_last_block]
        jae     .none
        inc     byte [hda_dp_block_no]
        mov     byte [hda_dp_block_tries],0
.pending:
        mov     eax,-1
        jmp     .done
.retry:
        inc     byte [hda_dp_block_tries]
        cmp     byte [hda_dp_block_tries],DP_BLOCK_ATTEMPTS
        jb      .pending
        mov     byte [hda_dp_incomplete],1
        cmp     byte [hda_dp_block_no],0
        jne     .advance                   ; a bad extension needn't hide later CTA
.none:
        xor     eax,eax
.done:
        app_leave
        ret

; RDI = checksummed EDID extension. As in DRM's CTA iterator, a DisplayID
; CTA block contains just the collection, without a Basic Audio flag.
; R8D accumulates matches until the entire extension has been validated.
hda_dp_extension_pcm:
        app_enter
        xor     r8d,r8d
        xor     r9d,r9d                    ; no enclosing DisplayID section
        xor     r10d,r10d                  ; pending extension count override
        cmp     byte [rdi],0x70
        je      .displayid
        cmp     byte [rdi],2
        jne     .bad
        cmp     byte [rdi+1],3
        jb      .bad
        movzx   r8d,byte [rdi+3]
        and     r8d,0x40
        movzx   ebp,byte [rdi+2]
        test    ebp,ebp
        jz      .result
        cmp     ebp,4
        jb      .bad
        cmp     ebp,127
        ja      .bad
        mov     ebx,4
        jmp     .next
.displayid:
        mov     al,[rdi+1]
        and     al,0xf0
        cmp     al,0x10
        je      .section
        cmp     al,0x20
        jne     .bad
.section:
        movzx   r9d,byte [rdi+2]
        add     r9d,5                      ; inner checksum, before EDID byte 127
        cmp     r9d,126
        ja      .bad
        mov     ecx,r9d
        xor     eax,eax
.sum:
        add     al,[rdi+rcx]               ; exclude extension tag and padding
        loop    .sum
        test    al,al
        jnz     .bad
        mov     ebx,5
.block:
        cmp     ebx,r9d
        je      .result
        lea     eax,[rbx+3]                ; tag, revision, payload length
        cmp     eax,r9d
        ja      .bad
        movzx   ebp,byte [rdi+rbx+2]
        add     ebp,eax
        cmp     ebp,r9d
        ja      .bad
        cmp     byte [rdi+rbx],0x81
        mov     ebx,eax
        je      .next
        mov     ebx,ebp
        jmp     .block
; Shared CTA collection in [EBX, EBP). Never borrow bytes from the
; following DisplayID block, even if a matching SAD was already found.
.next:
        cmp     ebx,ebp
        jae     .end_collection
        movzx   eax,byte [rdi+rbx]
        inc     ebx
        mov     ecx,eax
        and     ecx,31
        lea     edx,[rbx+rcx]
        cmp     edx,ebp
        ja      .bad
        ; HDMI 2.1 10.3.6, HF-EEODB. Like DRM's EDID iterator, only
        ; accept the first CTA data block in EDID extension 1. Keep
        ; the count provisional until we have validated the collection.
        cmp     al,0xe2
        jne     .classify
        cmp     byte [rdi+rbx],0x78
        jne     .skip
        xor     r10d,r10d                  ; ignore duplicate overrides
        cmp     ebx,5
        jne     .skip
        cmp     byte [hda_dp_block_no],1
        jne     .skip
        mov     r10b,[rdi+rbx+1]
        jmp     .skip
.classify:
        and     eax,0xe0
        cmp     eax,0x20
        jne     .skip
        test    ecx,ecx
        jz      .bad
.sad:
        cmp     ecx,3
        jb      .bad
        mov     al,[rdi+rbx]
        sub     al,9                       ; LPCM, at least two channels
        cmp     al,6
        ja      .more
        mov     ax,[rdi+rbx+1]
        and     ax,0xf984                  ; reserved bits clear, 16 bit, 48 kHz
        cmp     ax,0x0104
        jne     .more
        mov     r8d,1
.more:
        add     ebx,3
        sub     ecx,3
        jnz     .sad
.skip:
        mov     ebx,edx
        jmp     .next
.end_collection:
        test    r9d,r9d
        jnz     .block
.result:
        test    r10b,r10b
        jz      .pcm
        mov     [hda_dp_last_block],r10b
.pcm:
        test    r8d,r8d
        setnz   al
        movzx   eax,al
        jmp     .done
.bad:
        xor     eax,eax
.done:
        app_leave
        ret

hda_dp_begin:
        mov     eax,[hda_codec]
        mov     [hda_dp_saved],eax
        mov     byte [hda_dp_busy],1
        mov     r14,HDA_MMIO
        ret
hda_dp_end:
        mov     ecx,[hda_dp_saved]
        mov     [hda_codec],ecx
        mov     byte [hda_dp_busy],0
        ret

; Check the KBL display codec and the actual short connection list. Port
; B/C/D uses NID 5/6/7. Select the converter matching the SST pipe.
; EAX = 1 attached, 0 failed, -1 pending a D0 transition.
hda_dp_attach:
        app_enter
        call    hda_dp_begin
        movzx   ebx,byte [hda_dp_power_nid]
        test    ebx,ebx
        jz      .discover
        mov     byte [hda_dp_power_nid],0
        mov     eax,[hda_dp_address]
        mov     [hda_codec],eax
        cmp     ebx,1
        je      .afg_ready
        cmp     ebx,[hda_dp_pin]
        je      .pin_ready
        jmp     .cvt_ready
.discover:
        mov     byte [hda_dp_fault],DP_WHY_NO_CAD
        mov     byte [hda_dp_power],0
        mov     ebp,[hda_codec_mask]
        mov     ecx,[hda_dp_saved]
        cmp     byte [hda_dp_only],0
        je      .mirror
        mov     eax,1
        shl     eax,cl
        and     ebp,eax                    ; revalidate only the selected CAD
        jmp     .scan
.mirror:
        ; The analog codec may have been the only one reporting during
        ; reset. Check for a late Intel display wake only at attach time,
        ; never in the PCM path. STATESTS is W1C, not a presence bitmap.
        ; Leave it intact and qualify the candidate by root vendor ID.
        bt      ebp,HDA_CNP_IDISP
        jc      .known
        movzx   eax,word [r14+0eh]
        cmp     ax,0ffffh
        je      .known
        and     eax,1 shl HDA_CNP_IDISP
        or      ebp,eax
.known:
        btr     ebp,ecx
.scan:
        bsf     eax,ebp
        jz      .no_codec
        btr     ebp,eax
        mov     [hda_codec],eax
        mov     byte [hda_dp_fault],DP_WHY_VERB
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER
        call    hda_verb
        jc      .scan
        mov     byte [hda_dp_fault],DP_WHY_CODEC_ID
        cmp     eax,HDA_DP_CODEC
        jne     .scan
        mov     eax,[hda_codec]
        bts     dword [hda_codec_mask],eax
        mov     [hda_dp_address],eax
        ; Intel haswell_set_power_state enables all pins/converters
        ; and DP 1.2 before requesting AFG D0. Own the vendor snapshot
        ; even if the first power verb fails.
        mov     byte [hda_dp_owned],2
        mov     byte [hda_dp_fault],DP_WHY_CODEC_POWER
        call    hda_dp_vendor
        jc      .bad
        mov     ebx,1
        call    .start
        jc      .bad
        test    al,al
        jnz     .pending
.afg_ready:
        call    hda_dp_vendor_awake
        jc      .bad
        mov     byte [hda_dp_fault],DP_WHY_ROUTE
        movzx   ebx,byte [hda_dp_port]
        add     ebx,4
        mov     [hda_dp_pin],ebx
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .bad
        mov     ebp,eax
        mov     [hda_dp_pin_caps],eax
        test    eax,0x400
        setnz   byte [hda_dp_pin_power]
        and     eax,0xf00200
        cmp     eax,0x400200
        jne     .bad
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+12
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        and     eax,0x1000010
        cmp     eax,0x1000010              ; DP and output
        jne     .bad
        call    .wake
        jc      .bad
        test    al,al
        jnz     .pending
.pin_ready:
        mov     byte [hda_dp_fault],DP_WHY_ROUTE
        call    hda_dp_sst_device
        jc      .bad
        mov     ebx,[hda_dp_pin]
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+14
        call    hda_verb
        jc      .bad
        movzx   esi,al
        test    esi,esi
        jz      .bad
        cmp     esi,4
        ja      .bad
        mov     ecx,ebx
        mov     edx,HDA_GET_CONNECTION
        call    hda_verb
        jc      .bad
        movzx   ebx,byte [hda_dp_pipe]
        add     ebx,2
        mov     [hda_dp_cvt],ebx
        xor     edi,edi
.find:
        cmp     edi,esi
        jae     .bad
        cmp     al,bl
        je      .found
        shr     eax,8
        inc     edi
        jmp     .find
.found:
        mov     [hda_dp_conn_count],sil
        mov     [hda_dp_conn_index],dil
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .bad
        mov     ebp,eax
        test    eax,0x400
        setnz   byte [hda_dp_cvt_power]
        and     eax,0xf00201
        cmp     eax,0x201
        jne     .bad
        mov     ecx,1
        test    ebp,0x10
        cmovnz  ecx,ebx
        mov     r13d,ecx
        mov     edx,HDA_GET_PARAMETER+11    ; AC_PAR_STREAM, PCM
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        test    al,1
        jz      .bad
        mov     ecx,r13d
        mov     edx,HDA_GET_PARAMETER+10
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        and     eax,0x20040
        cmp     eax,0x20040
        jne     .bad
        call    .wake
        jc      .bad
        test    al,al
        jnz     .pending
.cvt_ready:
        mov     byte [hda_dp_fault],DP_WHY_ROUTE
        movzx   esi,byte [hda_dp_conn_count]
        movzx   edi,byte [hda_dp_conn_index]
        call    hda_dp_snapshot
        jc      .bad
        mov     r12d,[hda_dp_pin_caps]
        test    r12d,4                      ; Intel pin output amp
        jz      .stream
        mov     ebx,[hda_dp_pin]
        mov     ebp,r12d
        mov     ecx,1                       ; AFG unless the pin overrides it
        test    ebp,8
        cmovnz  ecx,ebx
        mov     edx,HDA_GET_PARAMETER+0x12
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        and     eax,0x7f7f
        cmp     al,ah                       ; 0 dB must be a supported step
        ja      .bad
        mov     ah,al
        mov     [hda_dp_amp_target],ax
        mov     edx,HDA_GET_AMP+0x8000
        call    hda_input_read_amp
        jc      .bad
        ; Like Linux hdmi_setup_audio_infoframe on HSW+, reissue unmute
        ; on every setup even when GET already reports the target gain.
        ; Save before SET since the codec may apply it and lose the reply.
        mov     [hda_dp_amp_saved],ax
        mov     byte [hda_dp_amp_channels],1
        mov     edx,HDA_SET_AMP+0xa000
        test    ebp,1
        jz      .set_amp
        inc     byte [hda_dp_amp_channels]
        or      edx,0x1000
.set_amp:
        mov     dl,byte [hda_dp_amp_target]
        mov     ecx,ebx
        call    hda_verb
        jc      .bad
.stream:
        call    hda_dp_program
        jc      .bad
        mov     eax,1
        jmp     .done
.pending:
        mov     [hda_dp_power_nid],bl
        mov     rax,[irq_tick_count]
        add     rax,(IRQ_TICK_HZ * HDA_POWER_POLLS + 999) / 1000
        mov     [hda_dp_ticks],rax
        mov     eax,-1
        jmp     .done
.no_codec:
        ; Like snd_hdac_display_power, pulse iDisp on display power
        ; acquisition independently of controller reset. Only the desktop
        ; attach path may do this. Keep playback on the analog codec.
        cmp     byte [hda_dp_wake_tried],0
        jne     .bad
        cmp     word [r14+0eh],0xffff
        je      .bad
        cmp     byte [hda_dp_fault],DP_WHY_NO_CAD
        jne     .timeout
        cmp     dword [hda_dp_saved],HDA_CNP_IDISP
        je      .bad                     ; never target an active analog CAD
        jmp     .pulse
.timeout:
        ; A previous STATESTS wake is sticky, even through a monitor
        ; sleep. Ignore it only for a positively identified Intel CAD 2
        ; that now times out on the read-only vendor query.
        cmp     byte [hda_dp_fault],DP_WHY_VERB
        jne     .bad
        cmp     dword [hda_codec],HDA_CNP_IDISP
        jne     .bad
        cmp     byte [hda_dp_only],0
        jne     .pulse
        cmp     dword [hda_dp_address],HDA_CNP_IDISP
        jne     .bad
.pulse:
        cmp     qword [irq_tsc_hz],0
        je      .bad
        call    hda_dp_link_status
        jc      .bad
        test    dword [r14+HSW_AUD_CHICKENBIT],SKL_AUD_CODEC_WAKE_SIGNAL
        jnz     .bad
        mov     byte [hda_dp_wake_tried],1
        call    hda_dp_wake_arm
        ; Retain the original error and the normal retry deadline.
        ; Revalidate EDID and the codec before any subsequent SET.
.bad:
        xor     eax,eax
.done:
        call    hda_dp_end
        app_leave
        ret
.wake:
        test    ebp,0x400
        jz      .awake
.start:
        mov     byte [hda_dp_fault],DP_WHY_CODEC_POWER
        mov     ecx,ebx
        lea     r8,[hda_dp_power]
        jmp     hda_power_start
.awake:
        xor     eax,eax
        ret

; A failed verb must not prevent best-effort cleanup of the other node.
hda_dp_release:
        mov     byte [hda_dp_power_nid],0
        cmp     byte [hda_dp_only],0
        je      .route
        cmp     qword [hda_owner],0
        je      .route
        mov     rdx,[hda_stream]
        mov     byte [rdx],0
        mov     qword [hda_owner],0
.route:
        cmp     byte [hda_dp_owned],0
        je      .return
        app_enter
        cmp     byte [hda_dp_owned],2
        jne     .pin
        call    hda_dp_begin
        mov     eax,[hda_dp_address]
        mov     [hda_codec],eax
        call    hda_dp_restore
        lea     rcx,[hda_dp_power]
        call    hda_power_restore
        call    hda_dp_end
.pin:
        mov     byte [hda_dp_owned],0
        call    hda_dp_display
        jc      .out
        call    cfl_frame
        test    eax,eax
        jz      .out
        movzx   ecx,byte [hda_dp_pipe]
        shl     ecx,2
        mov     r14,[cfl_regs]
        cmp     dword [r14+DP_AUD_PIN],-1
        je      .out
        mov     eax,5
        shl     eax,cl
        not     eax
        and     [r14+DP_AUD_PIN],eax
        ; Restore only the fields owned on the old pipe. A missing
        ; register needn't prevent restoration of its accessible peer.
        mov     edx,[hda_dp_n_mask]
        test    edx,edx
        jz      .out
        shl     ecx,6                       ; pipe * 4 -> pipe * 256
        lea     rsi,[r14+rcx+DP_AUD_CFG]
        mov     eax,[rsi+DP_AUD_M]
        cmp     eax,-1
        je      .restore_n
        mov     ecx,[hda_dp_m_old]
        and     ecx,DP_M_FIELDS
        and     eax,not DP_M_FIELDS
        or      eax,ecx
        mov     [rsi+DP_AUD_M],eax
.restore_n:
        mov     eax,[rsi]
        cmp     eax,-1
        je      .out
        mov     ecx,[hda_dp_n_old]
        and     ecx,edx
        not     edx
        and     eax,edx
        or      eax,ecx
        mov     [rsi],eax
.out:
        mov     dword [hda_dp_n_mask],0
        app_leave
.return:
        ret

; Gen9 i915 intel_audio_component_codec_wake_override and Intel HDA
; hda_intel_init_chip. Only borrow a previously low override when the
; display codec has not signaled yet. The firmware owns power requests.
; R14 = HDA BAR on entry and return. hda_output_settle waits 1 ms.
hda_dp_wake_begin:
        cmp     byte [hda_dp_wake_owned],0
        jne     .return
        app_enter
        call    hda_dp_supported
        jc      .out
        test    word [r14+0eh],1 shl HDA_CNP_IDISP
        jnz     .out
        call    hda_dp_source
        jc      .out
        test    dword [r14+HSW_AUD_CHICKENBIT],SKL_AUD_CODEC_WAKE_SIGNAL
        jnz     .out                     ; also rejects inaccessible MMIO
        call    hda_output_settle        ; low interval
        jc      .out
        call    hda_dp_source            ; recheck power before even using AUX
        jc      .out
        cmp     word [cfl_link_config],0
        jne     .assert
        call    cfl_probe_sink           ; no training authorization
        call    hda_dp_source
        jc      .out
.assert:
        call    hda_dp_wake_assert
        jc      .undo
        call    hda_output_settle        ; asserted through CRST and STATESTS
        jc      .undo
        call    hda_dp_source
        jnc     .out
.undo:
        call    hda_dp_wake_end
.out:
        app_leave
.return:
        ret

hda_dp_wake_assert:
        mov     eax,[r14+HSW_AUD_CHICKENBIT]
        test    eax,SKL_AUD_CODEC_WAKE_SIGNAL
        jnz     .failed
        mov     byte [hda_dp_wake_owned],1
        or      eax,SKL_AUD_CODEC_WAKE_SIGNAL
        mov     [r14+HSW_AUD_CHICKENBIT],eax
        mov     eax,[r14+HSW_AUD_CHICKENBIT]
        cmp     eax,-1
        je      .failed
        test    eax,SKL_AUD_CODEC_WAKE_SIGNAL
        jz      .failed
        clc
        ret
.failed:
        stc
        ret

; Runtime wake follows snd_hdac_display_power, without resetting the
; HDA controller. Yield the low and high intervals to the desktop.
hda_dp_wake_arm:
        mov     rax,[irq_tsc_hz]
        add     rax,999
        xor     edx,edx
        mov     ecx,1000
        div     rcx
        mov     rcx,rax
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,rcx
        mov     [hda_dp_wake_due],rax
        ret

hda_dp_wake_poll:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,[hda_dp_wake_due]
        jb      .return
        cmp     byte [hda_dp_wake_owned],0
        jne     hda_dp_wake_clear
        mov     qword [hda_dp_wake_due],0
        app_enter
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .out
        call    hda_dp_supported
        jc      .out
        call    hda_dp_link_status          ; check power before any AUX
        jc      .out
        call    hda_dp_recheck_sink
        jc      .out
        mov     r14,HDA_MMIO
        movzx   eax,word [r14+0eh]
        cmp     ax,0xffff
        je      .out
        cmp     byte [hda_dp_fault],DP_WHY_VERB
        je      .assert
        test    eax,1 shl HDA_CNP_IDISP     ; appeared during low interval
        jnz     .out
.assert:
        mov     r14,[cfl_regs]
        call    hda_dp_wake_assert
        jc      .undo
        call    hda_dp_wake_arm
        jmp     .out
.undo:
        call    hda_dp_wake_clear
.out:
        app_leave
.return:
        ret

; Only startup uses a synchronous final settle interval. During live
; recovery the scheduled EDID / vblank retry supplies the low interval.
hda_dp_wake_end:
        cmp     byte [hda_dp_wake_owned],0
        je      .out
        sub     rsp,40
        call    hda_dp_wake_clear
        add     rsp,40
        cmp     byte [hda_dp_wake_owned],0
        jne     .out
        cmp     byte [hda_dp_wake_tried],0
        je      hda_output_settle
.out:
        ret

; Always drop our own override even if HPD fell. The audio registers
; require PW2. If it went away, defer cleanup without accessing them.
hda_dp_wake_clear:
        mov     qword [hda_dp_wake_due],0
        cmp     byte [hda_dp_wake_owned],0
        je      .out
        mov     r8,[cfl_regs]
        mov     eax,[r8+CFL_PW]
        cmp     eax,-1
        je      .defer
        and     eax,CFL_WELLS
        cmp     eax,CFL_WELLS
        jne     .defer
        mov     eax,[r8+HSW_AUD_CHICKENBIT]
        cmp     eax,-1
        je      .defer
        test    eax,SKL_AUD_CODEC_WAKE_SIGNAL
        jz      .released
        and     eax,not SKL_AUD_CODEC_WAKE_SIGNAL
        mov     [r8+HSW_AUD_CHICKENBIT],eax
        test    dword [r8+HSW_AUD_CHICKENBIT],SKL_AUD_CODEC_WAKE_SIGNAL
        jnz     .defer
.released:
        mov     byte [hda_dp_wake_owned],0
        ret
.defer:
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [hda_dp_wake_retry],rax
.out:
        ret

include 'hda-dp-route.inc'

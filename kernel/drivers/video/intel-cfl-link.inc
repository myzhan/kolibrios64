; Coffee Lake single-stream link recovery. The BSP samples HPD even when
; no pixels are dirty. Training runs only on a previously verified route.
; R14 = BAR0 mapping, RDI = port buffer, RSI = AUX, R15 = current tick.
CFL_HPD = 0xc4000
CFL_BOOST = 0x6c00c
CFL_TP = 0x40
CFL_TP_STATUS = 0x44
CFL_IDLE = 0
CFL_UNPLUGGED = 1
CFL_CHECK = 2
CFL_CR = 3
CFL_EQ = 4
CFL_VERIFY = 5
CFL_FAILED = 6
CFL_FAST_ATTEMPTS = 3
CFL_MAX_FAILURES = CFL_FAST_ATTEMPTS + 3
assert IRQ_TICK_HZ = 100
CFL_RESAMPLE_TICKS = 2
CFL_HOLD_TICKS = 4

; One fresh sample on another desktop tick after a temporary controller
; failure. Never replay NACKs, malformed replies, a stuck transaction or
; a missing route. R15 = now. A retry is read-only and cannot start CR.
cfl_defer_sample:
        movzx   eax,byte [cfl_probe_fault]
        sub     eax,2                 ; busy, timeout, receive error, DEFER
        cmp     eax,3
        ja      .no
        mov     byte [cfl_resample],1
        lea     rax,[r15+CFL_RESAMPLE_TICKS]
        mov     [cfl_next_check],rax
        mov     [cfl_next_poll],rax
        clc
        ret
.no:
        stc
        ret

cfl_monitor_start:
        video_enter
        cmp     byte [cfl_back_ready],0
        je      @f
        call    cfl_flip_disable
        call    video_request_full_redraw
@@:
        mov     byte [cfl_active], 1
        mov     byte [cfl_phase], CFL_IDLE
        mov     byte [cfl_attempts], 0
        mov     qword [cfl_retry_after], 0
        mov     byte [cfl_recovered], 0
        mov     byte [cfl_has_hpd], 0
        mov     byte [cfl_audio_hpd], 0
        mov     word [cfl_link_config], 0
        call    cfl_probe_sink
        movzx   edi, byte [cfl_port]
        shl     edi, 8
        lea     rdi, [r14 + rdi + CFL_DDI_BUF]
        movzx   esi, byte [cfl_port]
        call    cfl_aux_select
        jc      .schedule
        call    cfl_arm
.schedule:
        mov     r15, [irq_tick_count]
        mov     byte [cfl_resample],0
        lea     rax,[r15+IRQ_TICK_HZ]
        mov     [cfl_next_check],rax
        call    cfl_defer_sample
        video_leave
        ret

; Return EAX=1 only for asserted live HPD on SPT/CNP DDI B..D.
cfl_connected:
        mov     edx, [r14 + CFL_HPD]
        xor     eax, eax
        cmp     edx, -1
        je      .out
        movzx   ecx, byte [cfl_port]
        add     ecx, 20
        bt      edx, ecx
        setc    al
.out:
        ret

; Validate the sink's active DPCD configuration against the source before
; trusting this AUX channel for any write. Keep the original spread option.
cfl_arm:
        video_enter
        cmp     byte [cfl_probe_fault], 0
        jne     .out
        test    byte [cfl_sink], 2
        jz      .out
        call    cfl_connected
        test    eax, eax
        jz      .out
        mov     byte [cfl_has_hpd], 1
        mov     ebp, [rdi + CFL_TP]
        mov     eax, ebp
        and     eax, 0xc8000780        ; enabled, SST, no FEC, normal
        cmp     eax, 0x80000300
        jne     .out
        mov     eax, 0x90010001
        call    cfl_aux_read
        cmp     eax, -1
        je      .out
        mov     ebx, eax
        ; The readback cannot transfer an earlier lane lock to a new mode.
        cmp     word [cfl_sink_config], 0
        je      @f
        cmp     bx, [cfl_sink_config]
        jne     .out
@@:
        movzx   eax, al
        imul    eax, eax, 27000
        cmp     eax, [cfl_clock]
        jne     .out
        shr     ebp, 11                ; TP bit 18 -> enhanced framing bit 7
        and     ebp, 0x80
        or      bpl, [cfl_lanes]
        mov     eax, ebx
        shr     eax, 8
        cmp     al, bpl
        jne     .out
        mov     eax, 0x90010701        ; DOWNSPREAD_CTRL, CHANNEL_CODING_SET
        call    cfl_aux_read
        cmp     ah, 1                  ; ANSI 8b/10b
        jne     .out
        test    al, 0xef               ; no special eDP/stream behavior
        jnz     .out
        mov     [cfl_spread], al
        mov     [cfl_link_config], bx
.out:
        video_leave
        ret

cfl_poll:
        mov     rax, [irq_tick_count]
        cmp     rax, [cfl_next_poll]
        jb      .return
        cmp     qword [cfl_regs],0
        jne     .mapped
        cmp     byte [cfl_boot_attempt],0
        je      .return
        jmp     cfl_discover
.mapped:
        video_enter
        mov     r15, rax
        mov     r14, [cfl_regs]
        lea     rax, [r15 + 10]
        mov     [cfl_next_poll], rax
        cmp     byte [cfl_active], 0
        jne     .live
        ; Revalidate the entire plane and clock after a power transition.
        lea     rax, [r15 + IRQ_TICK_HZ]
        mov     [cfl_next_poll], rax
        call    cfl_match_pipe
        test    eax, eax
        jz      .out
        mov     [cfl_refresh], eax
        call    cfl_monitor_start
        jmp     .out
.live:
        call    cfl_frame
        test    eax, eax
        jz      .out
        movzx   edi, byte [cfl_port]
        shl     edi, 8
        lea     rdi, [r14 + rdi + CFL_DDI_BUF]
        movzx   esi, byte [cfl_port]
        call    cfl_aux_select
        jc      .out
        cmp     byte [cfl_has_hpd], 0
        je      .sample
        call    cfl_connected
        test    eax, eax
        jz      .unplug
        movzx   eax, byte [cfl_phase]
        cmp     eax, CFL_UNPLUGGED
        je      .debounce
        cmp     eax, CFL_CR
        je      .step
        cmp     eax, CFL_EQ
        je      .step
        cmp     eax, CFL_VERIFY
        je      .verify
.sample:
        cmp     r15, [cfl_next_check]
        jb      .out
        lea     rax, [r15 + IRQ_TICK_HZ]
        mov     [cfl_next_check], rax
        movzx   ebp,word [cfl_sink_config]
        movzx   r12d,byte [cfl_resample]
        mov     byte [cfl_resample],0
        call    cfl_probe_sink
        cmp     byte [cfl_probe_fault],0
        je      .sampled
        ; Debounce/training and failed-link backoff own their deadlines.
        ; A second error restores the regular poll interval, even on HPD.
        test    r12d,r12d
        jnz     .out
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .out
        call    cfl_defer_sample
        jc      .out
        ; Do not publish stale sink bits or grant training permission.
        ; Only an established, matched and monitored link can bridge the
        ; short wait for a fresh read. HPD and source are still checked.
        test    bp,bp
        jz      .out
        cmp     bp,[cfl_link_config]
        jne     .out
        cmp     byte [cfl_has_hpd],1
        jne     .out
        lea     rax,[r15+CFL_HOLD_TICKS]
        mov     [cfl_audio_hold_until],rax
        jmp     .out
.sampled:
        ; A complete LINK_BW_SET reply can disagree with the cached
        ; route even with continuous HPD. Check the actual source before
        ; using an old rate to train or waiting forever for it to return.
        cmp     byte [cfl_sink],1
        jne     .matched
        assert cfl_pipe-cfl_port = 3
        mov     r12d,[cfl_port]       ; port, lanes, depth, pipe
        mov     ebp,[cfl_clock]
        call    cfl_match_pipe
        test    eax,eax
        jz      .invalid
        mov     [cfl_refresh],eax
        cmp     ebp,[cfl_clock]
        jne     .rebind
        cmp     r12d,[cfl_port]
        jne     .rebind
        cmp     byte [cfl_probe_reframe],CFL_FRAMING_CONFLICT
        je      .out
        cmp     byte [cfl_probe_reframe],CFL_FRAMING_CHANGED
        jne     .matched
.rebind:
        ; A new source invalidates the retraining and audio permissions.
        ; Read its own AUX route and lane lock before publishing a match.
        call    cfl_monitor_start
        jmp     .out
.invalid:
        mov     byte [cfl_active],0
        mov     byte [cfl_frame_fault],CFL_FRAME_PATH
        mov     word [cfl_link_config],0
        mov     dword [cfl_sink],0
        jmp     .out
.matched:
        cmp     word [cfl_link_config], 0
        jne     .trusted
        call    cfl_arm
        test    byte [cfl_sink], 4
        jnz     .ok
        jmp     .out
.trusted:
        ; Only a complete sample can prove that a lane lost lock.
        test    byte [cfl_sink], 4
        jnz     .ok
        cmp     byte [cfl_phase], CFL_IDLE
        je      .debounce
        ; HPD can stay asserted during a long monitor sleep. Keep the
        ; one-second status sample above so a lock can recover on its own.
        ; Only a fresh unsuccessful sample at the deadline may train.
        cmp     r15, [cfl_retry_after]
        jb      .out
        ; Training requires a responding sink. A failed AUX transaction
        ; on a working link must never blank the display.
        test    byte [cfl_sink], 1
        jz      .out
        call    cfl_train_begin
        cmp     eax, 2
        je      .ok
        test    eax, eax
        jz      .failed
        jmp     .schedule
.step:
        call    cfl_train_step
        test    eax, eax
        jz      .abort
.schedule:
        movzx   eax, byte [cfl_wait_ticks]
        add     rax, r15
        mov     [cfl_next_poll], rax
        jmp     .out
.verify:
        call    cfl_probe_sink
        test    byte [cfl_sink], 4
        jz      .abort
        mov     byte [cfl_recovered], 1
.ok:
        cmp     byte [cfl_phase], CFL_IDLE
        je      .out
        mov     byte [cfl_phase], CFL_IDLE
        mov     byte [cfl_attempts], 0
        mov     qword [cfl_retry_after], 0
        mov     byte [video_gop_seeded], 0
        mov     byte [video_gpu_dirty], 1
        lea     rax, [r15 + IRQ_TICK_HZ]
        mov     [cfl_next_check], rax
        jmp     .out
.debounce:
        mov     byte [cfl_phase], CFL_CHECK
        mov     byte [cfl_recovered], 0
        lea     rax, [r15 + 10]
        mov     [cfl_next_check], rax
        jmp     .out
.abort:
        xor     edx, edx
        mov     eax, 0x80010200
        call    cfl_aux_write
        call    cfl_restore
.failed:
        ; Allow the initial three tries, then one attempt after each
        ; 5, 10, 20 or 30 s delay. Saturate even across repeated NACKs.
        ; Use the actual failure tick so late polls never catch up in bursts.
        movzx   eax, byte [cfl_attempts]
        cmp     eax, CFL_MAX_FAILURES
        jae     .delay
        inc     eax
        mov     [cfl_attempts], al
        cmp     eax, CFL_FAST_ATTEMPTS
        jb      .report
.delay:
        movzx   eax, byte [.seconds + rax - CFL_FAST_ATTEMPTS]
        imul    eax, IRQ_TICK_HZ
        add     rax, r15
        mov     [cfl_retry_after], rax
.report:
        mov     byte [cfl_phase], CFL_FAILED
        lea     rax, [r15 + IRQ_TICK_HZ]
        mov     [cfl_next_check], rax
        jmp     .out
.unplug:
        mov     al, [cfl_phase]
        cmp     al, CFL_CR
        jb      .clear
        cmp     al, CFL_VERIFY
        ja      .clear
        call    cfl_restore             ; no AUX traffic on disconnected sink
.clear:
        mov     qword [cfl_audio_hold_until],0
        mov     byte [cfl_resample],0
        mov     word [cfl_sink_config],0
        mov     dword [cfl_sink], 0
        mov     byte [cfl_recovered], 0
        mov     byte [cfl_attempts], 0
        mov     qword [cfl_retry_after], 0
        mov     byte [cfl_phase], CFL_UNPLUGGED
.out:
        video_leave
.return:
        ret

.seconds db 5, 10, 20, 30

; Never change PLL rate, lane count, transcoder, enhanced framing, or
; VBT-programmed translation entries. Reject an incompatible replacement.
cfl_train_begin:
        video_enter
        movzx   eax, byte [cfl_link_config]
        cmp     al, [cfl_sink + 2]
        ja      .bad
        mov     al, [cfl_lanes]
        cmp     al, [cfl_sink + 3]
        ja      .bad
        mov     eax, [rdi + CFL_TP]
        mov     [cfl_saved_tp], eax
        and     eax, 0xc8040780
        mov     edx, 0x80000300
        test    byte [cfl_link_config + 1], 0x80
        jz      .tp
        test    byte [cfl_caps], 0x80
        jz      .bad
        or      edx, 1 shl 18
.tp:
        cmp     eax, edx
        jne     .bad
        mov     eax, [rdi]
        mov     [cfl_saved_buf], eax
        shr     eax, 1
        and     eax, 7
        inc     eax
        cmp     al, [cfl_lanes]
        jne     .bad
        mov     eax, 0x90000300
        call    cfl_aux_read
        cmp     eax, -1
        je      .bad
        cmp     byte [cfl_spread], 0
        je      .interval
        test    al, 1
        jz      .bad
.interval:
        mov     eax, 0x90000e00
        call    cfl_aux_read
        and     eax, 0x7f
        cmp     eax, 4
        ja      .bad
        ; Allow one additional tick for the partial current tick.
        ; DP AUX_RD_INTERVAL is in 4 ms units, zero uses 100/400 us.
        cmp     eax, 3
        setae   al
        add     al, 2
        mov     [cfl_wait_ticks], al
        ; Do not infer a bad link from a failed AUX request. Require
        ; a second valid sample and leave an already locked link alone.
        mov     eax, 0x90010001
        call    cfl_aux_read
        cmp     eax, -1
        je      .bad
        mov     ebx, eax
        mov     eax, 0x90020202
        call    cfl_aux_read
        cmp     eax, -1
        je      .bad
        cmp     bx, [cfl_link_config]
        jne     .prepare
        call    cfl_lane_status
        cmp     eax, 2
        jne     .prepare
        or      byte [cfl_sink], 6
        jmp     .out
.prepare:
        call    cfl_connected
        test    eax, eax
        jz      .bad
        movzx   ecx, byte [cfl_port]
        mov     eax, 1 shl 23
        shl     eax, cl
        lea     ecx, [rcx*2 + rcx + 8]
        mov     edx, 7
        shl     edx, cl
        or      eax, edx
        mov     [cfl_boost_mask], eax
        mov     edx, [r14 + CFL_BOOST]
        and     edx, eax
        mov     [cfl_saved_boost], edx
        ; Stop the buffer and TP generator, then wait for the port to idle.
        mov     eax, [cfl_saved_buf]
        btr     eax, 31
        mov     [rdi], eax
        mov     eax, [cfl_saved_tp]
        btr     eax, 31
        mov     [rdi + CFL_TP], eax
        mov     eax, [rdi + CFL_TP]
        mov     ebp, 16
.wait_idle:
        test    dword [rdi], 0x80
        jnz     .idle
        mov     ecx, 1
        call    platform_delay_us
        dec     ebp
        jnz     .wait_idle
        jmp     .restore
.idle:
        mov     eax, [cfl_saved_tp]
        and     eax, not 0x700          ; TPS1
        mov     [rdi + CFL_TP], eax
        mov     eax, [rdi + CFL_TP]
        xor     edx, edx
        call    cfl_set_level
        test    eax, eax
        jz      .restore
        mov     ecx, 600
        call    platform_delay_us
        jc      .restore
        test    dword [rdi], 0x80
        jnz     .restore
        movzx   edx, byte [cfl_spread]
        or      edx, 0x100             ; ANSI 8b/10b
        mov     eax, 0x80010701
        call    cfl_aux_write
        test    eax, eax
        jnz     .restore
        movzx   edx, word [cfl_link_config]
        mov     eax, 0x80010001
        call    cfl_aux_write
        test    eax, eax
        jnz     .restore
        mov     byte [cfl_phase], CFL_CR
        mov     byte [cfl_steps], 0
        mov     byte [cfl_unchanged], 0
        mov     edx, 0x21              ; TPS1, scrambling off
        call    cfl_pattern
        test    eax, eax
        jz      .success
        xor     edx, edx
        mov     eax, 0x80010200
        call    cfl_aux_write
.restore:
        call    cfl_restore
.bad:
        xor     eax, eax
        jmp     .out
.success:
        mov     eax, 1
.out:
        video_leave
        ret

; Restore only our port's balance bits. Other ports share the BMU register.
cfl_restore:
        mov     eax, [cfl_boost_mask]
        not     eax
        and     eax, [r14 + CFL_BOOST]
        or      eax, [cfl_saved_boost]
        mov     [r14 + CFL_BOOST], eax
        mov     eax, [cfl_saved_tp]
        mov     [rdi + CFL_TP], eax
        mov     eax, [cfl_saved_buf]
        mov     [rdi], eax
        mov     eax, [rdi]
        ret

; EDX = ADJUST_REQUEST_LANE0_1 and LANE2_3. Gen9 shares one drive
; setting across all lanes. The DP translation table has nine entries.
cfl_set_level:
        video_enter
        xor     ebx, ebx
        xor     ebp, ebp
        movzx   ecx, byte [cfl_lanes]
.max:
        mov     eax, edx
        and     eax, 3
        cmp     eax, ebx
        cmova   ebx, eax
        shr     edx, 2
        mov     eax, edx
        and     eax, 3
        cmp     eax, ebp
        cmova   ebp, eax
        shr     edx, 2
        loop    .max
        mov     eax, 3
        sub     eax, ebp
        cmp     ebx, eax
        cmova   ebx, eax
        mov     eax, 2
        cmp     ebx, eax
        cmova   ebx, eax
        lea     eax, [rbx + rbp*8]
        cmp     ebx, 2
        jb      .pre
        or      al, 4
.pre:
        cmp     ebp, 3
        jb      .index
        or      al, 0x20
.index:
        mov     [cfl_level], al
        lea     eax, [rbp + rbx*4]
        cmp     ebx, 2
        jne     .table
        dec     eax
.table:
        mov     r12d, eax
        movzx   ecx, byte [cfl_port]
        imul    edx, ecx, 0x60
        lea     rdx, [r14 + rdx + 0x64e00]
        mov     ebx, [rdx + rax*8]
        test    ebx, ebx
        jz      .bad
        cmp     ebx, -1
        je      .bad
        ; A globally enabled table indicates a board boost override.
        ; Retain the firmware's programmed boost in that case.
        test    dword [rdx], 0x80000000
        jnz     .program
        mov     eax, 1 shl 23
        shl     eax, cl
        test    ebx, ebx
        jns     .boost
        ; KBL/CFL U tables enable balance at entry 2 and use boost 3.
        ; S/H tables use boost 1 for the high-emphasis entries.
        mov     eax, 1
        test    dword [rdx + 16], 0x80000000
        jz      .shift
        mov     eax, 3
.shift:
        lea     ecx, [rcx*2 + rcx + 8]
        shl     eax, cl
.boost:
        mov     edx, [cfl_boost_mask]
        not     edx
        and     edx, [r14 + CFL_BOOST]
        or      eax, edx
        mov     [r14 + CFL_BOOST], eax
.program:
        shl     r12d, 24
        mov     eax, [cfl_saved_buf]
        and     eax, not 0x0f000000
        or      eax, r12d
        mov     [rdi], eax
        mov     eax, [rdi]
        mov     eax, 1
        jmp     .out
.bad:
        xor     eax, eax
.out:
        video_leave
        ret

; DL = training pattern. Program the pattern and the initial drive settings
; in one native AUX transfer, including exactly one byte per active lane.
cfl_pattern:
        movzx   r8d, byte [cfl_level]
        imul    eax, r8d, 0x01010100
        or      edx, eax
        movzx   eax, byte [cfl_lanes]
        or      eax, 0x80010200
        jmp     cfl_aux_write

; EAX = 3 bytes from 0x202. Result 0 lost CR, 1 CR only, 2 link OK.
cfl_lane_status:
        movzx   ecx, byte [cfl_lanes]
        mov     edx, eax
        shr     edx, 16
        and     edx, 1
.lane:
        test    al, 1
        jz      .lost
        mov     r8d, eax
        and     r8d, 7
        cmp     r8d, 7
        je      .next
        xor     edx, edx
.next:
        shr     eax, 4
        loop    .lane
        lea     eax, [rdx + 1]
        ret
.lost:
        xor     eax, eax
        ret

; A single training iteration per deadline. The desktop services input
; and audio between clock recovery and channel equalization samples.
cfl_train_step:
        video_enter
        mov     eax, 0x90020202
        call    cfl_aux_read
        cmp     eax, -1
        je      .bad
        call    cfl_lane_status
        inc     byte [cfl_steps]
        cmp     byte [cfl_phase], CFL_EQ
        je      .eq
        test    eax, eax
        jnz     .start_eq
        cmp     byte [cfl_steps], 10
        jae     .bad
        cmp     byte [cfl_unchanged], 4
        jae     .bad
        test    byte [cfl_level], 4
        jnz     .bad
        jmp     .adjust
.eq:
        test    eax, eax
        jz      .bad
        cmp     eax, 2
        je      .finish
        cmp     byte [cfl_steps], 5
        jae     .bad
.adjust:
        mov     eax, 0x90020601
        call    cfl_aux_read
        cmp     eax, -1
        je      .bad
        mov     edx, eax
        mov     bl, [cfl_level]
        call    cfl_set_level
        test    eax, eax
        jz      .bad
        inc     byte [cfl_unchanged]
        xor     bl, [cfl_level]
        test    bl, 3
        jz      .send
        mov     byte [cfl_unchanged], 0
.send:
        movzx   edx, byte [cfl_level]
        imul    edx, edx, 0x01010101
        movzx   eax, byte [cfl_lanes]
        add     eax, 0x800102ff        ; DPCD 0x103, count - 1
        call    cfl_aux_write
        jmp     .ack
.start_eq:
        mov     byte [cfl_phase], CFL_EQ
        mov     byte [cfl_steps], 0
        mov     eax, [cfl_saved_tp]
        and     eax, not 0x700
        mov     edx, 0x22
        test    byte [cfl_caps], 0x40
        jz      .tps2
        inc     edx
        or      eax, 0x400
        jmp     .pattern
.tps2:
        or      eax, 0x100
.pattern:
        mov     [rdi + CFL_TP], eax
        mov     eax, [rdi + CFL_TP]
        call    cfl_pattern
.ack:
        test    eax, eax
        jnz     .bad
        jmp     .success
.finish:
        mov     eax, [cfl_saved_tp]
        and     eax, not 0x700
        or      eax, 0x200
        mov     [rdi + CFL_TP], eax
        mov     ebp, 100
.wait:
        test    dword [rdi + CFL_TP_STATUS], 1 shl 25
        jnz     .normal
        mov     ecx, 10
        call    platform_delay_us
        dec     ebp
        jnz     .wait
        jmp     .bad
.normal:
        xor     edx, edx
        mov     eax, 0x80010200
        call    cfl_aux_write
        test    eax, eax
        jnz     .bad
        mov     eax, [cfl_saved_tp]
        mov     [rdi + CFL_TP], eax
        mov     eax, [rdi + CFL_TP]
        mov     byte [cfl_phase], CFL_VERIFY
.success:
        mov     eax, 1
        jmp     .out
.bad:
        xor     eax, eax
.out:
        video_leave
        ret

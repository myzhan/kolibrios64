; Inject completed controller errors, without emulating a second receiver.
; The first DPCD transaction returns a deliberately unusable revision.
fixture_aux_error:
        dec     byte [fixture_aux_errors]
        mov     eax, [fixture_aux_status]
        mov     [rsi], eax
        mov     dword [rsi+4], 0x10000000
        ret

fixture_aux_recovery:
        mov     ebp, 0x720
        cmp     dword [cfl_probe_aux], 0x01000002
        jne     .fail
        ; Timeout on the throwaway read, then successful native reads.
        mov     dword [fixture_aux_header], 0x90000000
        mov     dword [fixture_aux_status], 0x50000000
        mov     byte [fixture_aux_errors], 1
        call    cfl_probe_sink
        cmp     dword [cfl_probe_aux], 0x01010002
        jne     .fail
        cmp     dword [cfl_sink], 0x04141207
        jne     .fail
        ; A receive error on the last read must reissue that exact header.
        inc     ebp
        mov     dword [fixture_aux_header], 0x90020202
        mov     dword [fixture_aux_status], 0x42000000
        mov     byte [fixture_aux_errors], 1
        call    cfl_probe_sink
        cmp     dword [cfl_probe_aux], 0x01010002
        jne     .fail
        cmp     word [cfl_sink_config], 0x8414
        jne     .fail
        ; A second timeout stops the probe. Never publish stale lock.
        inc     ebp
        mov     dword [fixture_aux_status], 0x50000000
        mov     byte [fixture_aux_errors], 3
        call    cfl_probe_sink
        cmp     byte [fixture_aux_errors], 1
        jne     .fail
        cmp     dword [cfl_probe_aux], 0x01010302
        jne     .fail
        cmp     byte [cfl_sink], 3
        jne     .fail
        cmp     word [cfl_sink_config], 0
        jne     .fail
        ; NACK and short reads must not be silently replayed.
        inc     ebp
        mov     dword [fixture_aux_status], 0x40100000
        call    cfl_probe_sink
        cmp     dword [cfl_probe_aux], 0x01000602
        jne     .fail
        mov     byte [fixture_dpcd_partial], 1
        call    cfl_probe_sink
        mov     byte [fixture_dpcd_partial], 0
        cmp     dword [cfl_probe_aux], 0x01000702
        jne     .fail
        ; The following successful probe clears stale diagnostics.
        inc     ebp
        call    cfl_probe_sink
        cmp     dword [cfl_probe_aux], 0x01000002
        jne     .fail
        cmp     byte [cfl_sink], 7
        jne     .fail
        clc
        ret
.fail:
        stc
        ret

; With an active DP-only stream, interrupt periodic lane reads. Check
; the queue itself, not just the displayed audio state.
fixture_dp_resample:
        sub     rsp,40
        mov     ebp,0x730
        mov     eax,[fixture_writes]
        mov     [rsp+32],eax
        mov     dword [fixture_aux_header],0x90020202
        mov     dword [fixture_aux_status],0x50000000
        mov     byte [fixture_aux_errors],2
        call    .due
        cmp     byte [cfl_probe_fault],3
        jne     .bad
        cmp     byte [cfl_sink],3
        jne     .bad
        cmp     word [cfl_sink_config],0
        jne     .bad
        mov     rax,[fixture_time]
        add     rax,2
        cmp     [cfl_next_poll],rax
        jne     .bad
        add     rax,2
        cmp     [cfl_audio_hold_until],rax
        jne     .bad
        inc     ebp
        inc     qword [fixture_time]
        call    cfl_poll
        cmp     byte [cfl_resample],1
        jne     .bad
        call    hda_dp_poll
        call    pcm_pending
        cmp     eax,1
        jne     .bad
        cmp     rdx,42
        jne     .bad
        inc     ebp
        mov     dword [r14+0xc4000],0
        call    hda_dp_link_status
        mov     dword [r14+0xc4000],1 shl 21
        jnc     .bad
        mov     byte [hda_dp_state],DP_SYNC
        call    hda_dp_link_status
        mov     byte [hda_dp_state],DP_ON
        jnc     .bad
        inc     ebp
        inc     qword [fixture_time]
        call    cfl_poll
        call    hda_dp_poll
        cmp     byte [cfl_sink],7
        jne     .bad
        cmp     qword [cfl_audio_hold_until],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad

        ; Another bad sample cannot renew the deadline.
        inc     ebp
        mov     dword [fixture_aux_status],0x42000000
        mov     byte [fixture_aux_errors],4
        call    .due
        call    hda_dp_link_status
        jc      .bad
        add     qword [fixture_time],2
        call    cfl_poll
        call    hda_dp_link_status
        jnc     .bad
        cmp     byte [fixture_aux_errors],0
        jne     .bad
        cmp     byte [cfl_resample],0
        jne     .bad
        mov     rax,[fixture_time]
        add     rax,IRQ_TICK_HZ
        cmp     [cfl_next_check],rax
        jne     .bad
        call    cfl_probe_sink

        ; A delayed scheduler must not leave stale status usable.
        inc     ebp
        mov     dword [r14+0x64210],0x80000000
        call    .due
        mov     dword [r14+0x64210],0
        call    hda_dp_link_status
        jc      .bad
        add     qword [fixture_time],4
        call    hda_dp_link_status
        jnc     .bad
        call    cfl_poll
        call    hda_dp_link_status
        jc      .bad

        ; An explicit NACK always invalidates the route immediately.
        inc     ebp
        mov     dword [fixture_aux_status],0x40100000
        mov     byte [fixture_aux_errors],1
        call    .due
        cmp     byte [cfl_probe_fault],6
        jne     .bad
        cmp     byte [cfl_resample],0
        jne     .bad
        call    hda_dp_link_status
        jnc     .bad
        call    cfl_probe_sink
        call    hda_dp_link_status
        jc      .bad
        mov     byte [hda_dp_fault],0
        mov     eax,[rsp+32]
        cmp     [fixture_writes],eax
        jne     .bad
        cmp     byte [fixture_tag],48
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_copies],1
        jne     .bad
        lea     rsi,[.ok]
        call    com1_puts
        add     rsp,40
        clc
        ret
.due:
        mov     rax,[fixture_time]
        mov     [cfl_next_poll],rax
        mov     [cfl_next_check],rax
        jmp     cfl_poll
.bad:
        add     rsp,40
        stc
        ret
.ok db 'CFL-DP-RECHECK-OK',13,10,0

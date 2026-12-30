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

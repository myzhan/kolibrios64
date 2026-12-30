; Simulate 4K60 to 4K30 and back without dropping HPD or disabling
; the port. Do not take ownership based solely on a new DPCD response.
fixture_cfl_rebind:
        sub     rsp,40
        mov     ebp,0x748
        mov     dword [r14+0xc4000],1 shl 21
        mov     dword [fixture_link_reply],0x000a8400
        call    .sample
        cmp     byte [cfl_sink],1
        jne     .bad
        mov     ecx,DP_WHY_CONFIG
        call    fixture_dp_reason
        jne     .bad
        call    hda_dp_source
        jnc     .bad
        inc     ebp
        ; Firmware catches up. This display lacks a trainable TP, so
        ; allow read-only audio without authorizing training writes.
        mov     dword [r14+CFL_DPLL1],1 shl 7
        call    .sample
        cmp     dword [cfl_clock],270000
        jne     .bad
        cmp     dword [cfl_refresh],30000
        jne     .bad
        cmp     word [cfl_link_config],0
        jne     .bad
        call    hda_dp_source
        jc      .bad
        cmp     dx,0x840a
        jne     .bad
        ; Restore a fully trusted link, then lose PLL lock while
        ; receiving an otherwise valid rate change. No retraining.
        inc     ebp
        mov     dword [r14+0x64140],0x80040300
        mov     dword [fixture_link_reply],0x00148400
        mov     dword [r14+CFL_DPLL1],0
        call    .sample
        cmp     word [cfl_link_config],0x8414
        jne     .bad
        cmp     dword [cfl_refresh],60000
        jne     .bad
        ; Sink-only change must not acquire a route. Once TP agrees,
        ; require a fresh lock without changing rate or lane count.
        mov     ebp,0x750
        mov     dword [fixture_link_reply],0x00140400
        call    .sample
        call    .sample                 ; beyond the first debounce sample
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .bad
        cmp     dword [fixture_writes],0
        jne     .bad
        cmp     byte [cfl_sink],1
        jne     .bad
        cmp     word [cfl_link_config],0x8414
        jne     .bad
        call    hda_dp_source
        jnc     .bad
        inc     ebp
        mov     dword [r14+0x64140],0x80000300
        call    .sample
        cmp     word [cfl_link_config],0x0414
        jne     .bad
        call    hda_dp_source
        jc      .bad
        cmp     dx,0x0414
        jne     .bad
        ; Reverse the order. Audio must stop before the next AUX poll.
        inc     ebp
        mov     dword [r14+0x64140],0x80040300
        call    hda_dp_source
        jnc     .bad
        call    .sample
        cmp     byte [cfl_sink],1
        jne     .bad
        mov     dword [fixture_link_reply],0x00148400
        call    .sample
        cmp     word [cfl_link_config],0x8414
        jne     .bad
        call    hda_dp_source
        jc      .bad
        cmp     dx,0x8414
        jne     .bad
        mov     ebp,0x753
        mov     dword [fixture_link_reply],0x000a8400
        mov     dword [r14+CFL_DPLL_STATUS],0
        call    .sample
        cmp     byte [cfl_active],0
        jne     .bad
        cmp     word [cfl_link_config],0
        jne     .bad
        call    hda_dp_source
        jnc     .bad
        inc     ebp
        mov     dword [r14+CFL_DPLL_STATUS],0x100
        mov     dword [fixture_link_reply],0x00148400
        mov     dword [r14+0x64140],0
        mov     dword [r14+0xc4000],0
        call    .sample
        cmp     byte [cfl_active],1
        jne     .bad
        cmp     byte [cfl_sink],7
        jne     .bad
        cmp     dword [fixture_writes],0
        jne     .bad
        mov     byte [hda_dp_fault],0
        lea     rsi,[.ok]
        call    com1_puts
        add     rsp,40
        clc
        ret
.sample:
        mov     rax,[fixture_time]
        mov     [cfl_next_poll],rax
        mov     [cfl_next_check],rax
        jmp     cfl_poll
.bad:
        add     rsp,40
        stc
        ret
.ok db 'CFL-SOURCE-OK',13,10,0

; QEMU still scans out its actual VGA framebuffer. Simulate only the IGD
; configuration, the display register pages and replies at the AUX boundary.
fixture_cfl_cfg:
        mov     eax, [fixture_asls]
        cmp     ecx, CFL_IGD + 0xfc
        je      .out
        mov     eax, [fixture_igd]
        cmp     ecx, CFL_IGD
        je      .out
        mov     eax, 0x03000000
        cmp     ecx, CFL_IGD + 8
        je      .out
        mov     eax, 2
        cmp     ecx, CFL_IGD + 4
        je      .out
        mov     eax, 0xc0000004
        cmp     ecx, CFL_IGD + 0x10
        je      .out
        mov     eax, [video_gop_pa]
        and     eax, 0xf0000000
        or      eax, 12
        cmp     ecx, CFL_IGD + 0x18
        je      .out
        xor     eax, eax
.out:
        ret

fixture_cfl_map:
        inc     dword [fixture_map_calls]
        mov     eax, -1
        mov     rdx, CFL_MMIO
        sub     rcx, rdx
        cmp     rcx, 0xc4000
        ja      .out
        cmp     ebx, [fixture_fail_at]
        je      .out
        inc     dword [fixture_mapped]
        xor     eax, eax
.out:
        ret

fixture_cfl_aux:
        ; Follow both DDI B and C across sink probes, training and EDID.
        lea     rax, [r14+CFL_AUX+0x200]
        cmp     byte [cfl_port], 1
        je      @f
        sub     rax, 0x100
@@:
        cmp     rax, rsi
        je      @f
        mov     byte [fixture_aux_bad], 1
@@:
        mov     al, 1
        cmp     ebx, 0x90000000
        jae     @f
        mov     al, 2
        cmp     ebx, 0x80000000
        jae     @f
        mov     al, 4
@@:
        or      [fixture_aux_seen], al
        inc     byte [fixture_requests]
        cmp     byte [fixture_aux_errors], 0
        je      @f
        cmp     ebx, [fixture_aux_header]
        je      fixture_aux_error
@@:
        mov     dword [rsi], 0x40400000
        cmp     ebx, 0x80000000
        jb      fixture_edid
        test    ebx, 0x10000000
        jz      .write
        cmp     r13d, 0xde40023f
        jne     .bad
        cmp     ebx, 0x90010701
        je      .coding
        cmp     ebx, 0x90020601
        je      .adjust
        cmp     ebx, 0x90000300
        je      .zero
        cmp     ebx, 0x90000e00
        je      .zero
        cmp     ebx, 0x90000000
        je      .prime
        cmp     ebx, 0x90000002
        je      .caps
        cmp     ebx, 0x90010001
        je      .link
        cmp     ebx, 0x90020202
        jne     .nack
        mov     eax, [fixture_lock]
        mov     [rsi+4], eax
        ret
.prime:
        mov     dword [rsi], 0x40200000
        mov     dword [rsi+4], 0x00ffffff
        ret
.caps:
        cmp     byte [fixture_requests], 2
        jne     .ready
        mov     dword [rsi], 0x40100000
        mov     dword [rsi+4], 0x20000000
        ret
.ready:
        cmp     byte [fixture_dpcd_partial], 0
        je      .full
        mov     dword [rsi], 0x40300000
.full:
        mov     dword [rsi+4], 0x001214c4
        ret
.link:
        mov     dword [rsi], 0x40300000
        mov     eax,[fixture_link_reply]
        mov     [rsi+4],eax
        ret
.coding:
        mov     dword [rsi], 0x40300000
        mov     dword [rsi+4], 0x00000100
        ret
.zero:
        mov     dword [rsi], 0x40200000
        mov     dword [rsi+4], 0
        ret
.adjust:
        mov     dword [rsi], 0x40300000
        mov     dword [rsi+4], 0x00000500  ; lane 2 asks for +1 pre and +1 swing
        ret
.write:
        inc     dword [fixture_writes]
        mov     eax, [rsi+8]
        cmp     ebx, 0x80010200
        je      .stop
        cmp     ebx, 0x80010204
        je      .pattern
        cmp     ebx, 0x80010303
        je      .drive
        cmp     r13d, 0xde60023f
        jne     .bad
        cmp     ebx, 0x80010701
        je      .spread
        cmp     ebx, 0x80010001
        jne     .bad
        cmp     eax, 0x14840000
        jne     .bad
        jmp     .ack
.spread:
        cmp     eax, 0x00010000
        jne     .bad
        jmp     .ack
.drive:
        cmp     r13d, 0xde80023f
        jne     .bad
        cmp     eax, 0x09090909
        jne     .bad
        jmp     .ack
.pattern:
        cmp     r13d, 0xde90023f
        jne     .bad
        cmp     eax, 0x21000000
        jne     .eq
        cmp     dword [rsi+12], 0
        jne     .bad
        mov     byte [fixture_pattern], 1
        jmp     .ack
.eq:
        cmp     eax, 0x23090909
        jne     .bad
        cmp     dword [rsi+12], 0x09000000
        jne     .bad
        mov     byte [fixture_pattern], 3
        jmp     .ack
.stop:
        cmp     r13d, 0xde50023f
        jne     .bad
        test    eax, eax
        jnz     .bad
        mov     byte [fixture_pattern], 0
.ack:
        mov     dword [rsi], 0x40100000
        mov     dword [rsi+4], 0
        cmp     byte [fixture_reject], 0
        jne     .nack
        ret
.bad:
        inc     dword [fixture_error]
.nack:
        mov     dword [rsi+4], 0x10000000
        ret

fixture_cfl:
        video_enter
        mov     ebp,184
        call    fixture_wc_verify
        jc      .failed
        lea     r14, [fixture_regs]
        mov     dword [r14+0x45404], 0x50000010
        mov     dword [r14+0x70008], 0xc0000000
        mov     dword [r14+0x70180], 0x84000000
        mov     dword [r14+0x70188], 240
        mov     dword [r14+0x70190], (2159 shl 16) or 3839
        mov     eax, [video_gop_pa]
        and     eax, 0xfffffff
        mov     [r14+0x7019c], eax
        mov     [r14+0x701ac], eax
        mov     dword [r14+0x60400], 0x92000006
        mov     dword [r14+0x64100], 0x80000006
        mov     dword [r14+0x6c05c], 0x18
        mov     dword [r14+0x6c060], 0x100
        mov     dword [r14+0x60000], (4399 shl 16) or 3839
        mov     dword [r14+0x6000c], (2249 shl 16) or 2159
        mov     dword [r14+0x60040], 11
        mov     dword [r14+0x60044], 10
        mov     dword [fixture_fail_at], 4
        call    cfl_init
        cmp     dword [fixture_mapped], 0
        mov     ebp, 1
        jne     .failed
        mov     dword [fixture_fail_at], -1
        ; Reject tiled, mismatched and unclocked displays before AUX.
        or      dword [r14+0x70180], 0x400
        call    cfl_init
        and     dword [r14+0x70180], not 0x400
        inc     dword [r14+0x70188]
        call    cfl_init
        dec     dword [r14+0x70188]
        mov     dword [r14+0x60044], 0
        call    cfl_init
        mov     dword [r14+0x60044], 10
        cmp     dword [fixture_mapped], 0
        mov     ebp, 2
        jne     .failed
        cmp     byte [fixture_requests], 0
        mov     ebp, 3
        jne     .failed
        call    fixture_vbt
        mov     ebp, eax
        test    eax, eax
        jnz     .failed
        mov     dword [fixture_lock], 0x00773701 ; lane 3 lacks symbol lock
        call    fixture_cfl_discovery
        jc      .failed
        ; Firmware can expose all 2160 GOP rows while the pipe clips the
        ; primary plane. Don't infer a margin when every row is visible.
        mov     ebp,0x734
        mov     dword [r14+0x6001c], (3839 shl 16) or 2159
        call    cfl_visible_height
        test    eax,eax
        jnz     .failed
        mov     dword [r14+0x7018c], 37 shl 16
        call    cfl_visible_height
        cmp     eax,2123
        jne     .failed
        mov     dword [r14+0x7018c], 0
        mov     dword [r14+0x6001c], -1
        call    cfl_visible_height
        test    eax,eax
        jnz     .failed
        mov     dword [r14+0x6001c], (3839 shl 16) or 2071
        call    cfl_visible_height
        cmp     eax,2072
        jne     .failed
        mov     dword [r14+0x6001c], (3839 shl 16) or 2159
        cmp     dword [cfl_refresh], 60000
        mov     ebp, 4
        jne     .failed
        cmp     dword [cfl_sink], 0x04141203
        mov     ebp, 5
        jne     .failed
        cmp     byte [fixture_requests], 5
        mov     ebp, 6
        jne     .failed
        cmp     dword [fixture_mapped], CFL_PAGE_COUNT
        mov     ebp, 7
        jne     .failed
        mov     dword [r14+0x64210], 0x80000000
        call    cfl_probe_sink
        cmp     byte [fixture_requests], 5
        mov     ebp, 8
        jne     .failed
        cmp     dword [cfl_probe_aux], 0x01000202
        mov     ebp, 0x725
        jne     .failed
        cmp     dword [cfl_sink], 0
        mov     ebp, 9
        jne     .failed
        mov     dword [r14+0x64210], 0
        mov     dword [fixture_lock], 0x00777701
        call    cfl_probe_sink
        cmp     dword [cfl_sink], 0x04141207
        mov     ebp, 10
        jne     .failed
        call    fixture_aux_recovery
        jc      .failed
        call    fixture_cfl_rebind
        jc      .failed
        call    fixture_cursor
        jc      .failed
        ; A stopped counter retains damage until the timer expires.
        ; Wrap to zero must release it immediately.
        mov     byte [fixture_in_test], 1
        mov     byte [video_gpu_dirty], 1
        mov     qword [video_gop_next_frame], -1
        mov     dword [r14+0x70040], -1
        mov     dword [cfl_last_frame], -1
        call    video_gop_pump
        cmp     byte [video_gpu_dirty], 1
        mov     ebp, 11
        jne     .failed
        mov     dword [r14+0x70040], 0
        call    video_gop_pump
        cmp     byte [video_gpu_dirty], 0
        mov     ebp, 12
        jne     .failed
        mov     byte [video_gpu_dirty], 1
        mov     qword [video_gop_next_frame], 0
        call    video_gop_pump
        cmp     byte [video_gpu_dirty], 0
        mov     ebp, 13
        jne     .failed
        and     dword [r14+0x45404], not 16
        call    cfl_frame
        cmp     byte [cfl_active], 0
        mov     ebp, 14
        jne     .failed
        or      dword [r14+0x45404], 16
        mov     byte [cfl_active], 1
        ; Firmware-established enhanced SST. Simulate HPD transitions
        ; without changing the system clock or touching a real display.
        mov     dword [r14+0xc4000], 1 shl 21
        mov     dword [r14+0x64140], 0x80040300
        mov     dword [r14+0x64144], 1 shl 25
        mov     dword [r14+0x64e60], 0x2016
        mov     dword [r14+0x64e88], 0x5012
        mov     dword [r14+0x6c00c], 0x11223344
        ; A first, incomplete read has no trusted route to hold. Only
        ; the deferred sample may arm the newly discovered link.
        mov     ebp, 0x727
        mov     qword [fixture_time], 88
        mov     dword [fixture_aux_header], 0x90020202
        mov     dword [fixture_aux_status], 0x50000000
        mov     byte [fixture_aux_errors], 2
        call    cfl_monitor_start
        cmp     word [cfl_link_config], 0
        jne     .failed
        cmp     qword [cfl_audio_hold_until], 0
        jne     .failed
        cmp     qword [cfl_next_check], 90
        jne     .failed
        mov     qword [fixture_time], 90
        call    cfl_poll
        cmp     byte [cfl_resample], 0
        jne     .failed
        cmp     byte [cfl_sink], 7
        jne     .failed
        mov     ebp, 15
        cmp     word [cfl_link_config], 0x8414
        jne     .failed
        mov     qword [fixture_time], 100
        mov     qword [cfl_next_check], 100
        call    cfl_poll
        cmp     dword [fixture_writes], 0
        jne     .failed
        mov     ebp, 16
        mov     dword [r14+0xc4000], 0
        call    .advance
        cmp     byte [cfl_phase], CFL_UNPLUGGED
        jne     .failed
        cmp     dword [cfl_sink], 0
        jne     .failed
        mov     dword [r14+0xc4000], 1 shl 21
        mov     dword [fixture_lock], 0
        mov     byte [fixture_reject], 1
        call    .advance
        cmp     byte [cfl_phase], CFL_CHECK
        jne     .failed
        cmp     dword [fixture_writes], 0
        jne     .failed
        ; Partial status during debounce must not start training.
        mov     ebp, 0x726
        mov     dword [fixture_aux_status], 0x42000000
        mov     byte [fixture_aux_errors], 2
        call    .advance
        cmp     dword [cfl_probe_aux], 0x01010402
        jne     .failed
        cmp     dword [fixture_writes], 0
        jne     .failed
        cmp     byte [cfl_phase], CFL_CHECK
        jne     .failed
        mov     rax, [fixture_time]
        mov     [cfl_next_check], rax
        ; Failed AUX write must restore source and stop repeated resets.
        mov     ebp, 17
        call    .advance
        cmp     byte [cfl_phase], CFL_FAILED
        jne     .failed
        cmp     dword [r14+0x64140], 0x80040300
        jne     .failed
        cmp     dword [r14+0x64100], 0x80000006
        jne     .failed
        cmp     dword [r14+0x6c00c], 0x11223344
        jne     .failed
        mov     ebp, 18
        add     qword [fixture_time], 100
        call    cfl_poll
        add     qword [fixture_time], 100
        call    cfl_poll
        mov     r13, [fixture_time]      ; last failure, before the read-only poll
        add     qword [fixture_time], 100
        call    cfl_poll
        cmp     dword [fixture_writes], 3
        jne     .failed
        ; While HPD stays high, status reads continue but training is
        ; rate-limited. Jump past a deadline once to rule out catch-up.
        mov     ebp, 156
        mov     ebx, 3
        lea     rsi, [.delays]
.slow:
        movzx   eax, byte [rsi]
        imul    eax, IRQ_TICK_HZ
        add     rax, r13
        cmp     rax, [cfl_retry_after]
        jne     .failed
        sub     rax, IRQ_TICK_HZ
        mov     [fixture_time], rax
        mov     r12b, [fixture_requests]
        call    cfl_poll
        cmp     r12b, [fixture_requests]
        je      .failed
        cmp     ebx, [fixture_writes]
        jne     .failed
        add     qword [fixture_time], IRQ_TICK_HZ
        cmp     byte [rsi], 10
        jne     .due
        add     qword [fixture_time], 60*IRQ_TICK_HZ
.due:
        call    cfl_poll
        mov     r13, [fixture_time]
        inc     ebx
        cmp     [fixture_writes], ebx
        jne     .failed
        cmp     byte [cfl_phase], CFL_FAILED
        jne     .failed
        cmp     dword [r14+0x64140], 0x80040300
        jne     .failed
        cmp     dword [r14+0x64100], 0x80000006
        jne     .failed
        inc     rsi
        cmp     byte [rsi], 0
        jne     .slow
        ; An already restored link must be recognized without a write,
        ; even before the 30-second deadline.
        mov     ebp, 157
        mov     dword [fixture_lock], 0x00777701
        add     qword [fixture_time], IRQ_TICK_HZ
        call    cfl_poll
        cmp     byte [cfl_phase], CFL_IDLE
        jne     .failed
        cmp     byte [cfl_attempts], 0
        jne     .failed
        cmp     qword [cfl_retry_after], 0
        jne     .failed
        cmp     [fixture_writes], ebx
        jne     .failed
        mov     dword [fixture_lock], 0
        mov     byte [fixture_reject], 0
        mov     dword [r14+0xc4000], 0
        call    .advance
        mov     dword [r14+0xc4000], 1 shl 21
        call    .advance
        call    .advance
        mov     ebp, 19
.train:
        cmp     byte [cfl_phase], CFL_CR
        jne     .failed
        cmp     byte [fixture_pattern], 1
        jne     .failed
        cmp     dword [r14+0x64140], 0x80040000
        jne     .failed
        call    .advance
        mov     ebp, 20
        cmp     dword [r14+0x64100], 0x85000006
        jne     .failed
        mov     dword [fixture_lock], 0x00111100
        call    .advance
        mov     ebp, 21
        cmp     byte [fixture_pattern], 3
        jne     .failed
        cmp     dword [r14+0x64140], 0x80040400
        jne     .failed
        mov     dword [fixture_lock], 0x00777701
        call    .advance
        mov     ebp, 22
        cmp     byte [cfl_phase], CFL_VERIFY
        jne     .failed
        cmp     byte [fixture_pattern], 0
        jne     .failed
        cmp     dword [r14+0x64140], 0x80040300
        jne     .failed
        call    .advance
        mov     ebp, 23
        cmp     dword [fixture_error], 0
        jne     .failed
        add     ebx, 6
        cmp     [fixture_writes], ebx
        jne     .failed
        cmp     byte [cfl_phase], CFL_IDLE
        jne     .failed
        cmp     byte [cfl_recovered], 1
        jne     .failed
        cmp     dword [cfl_sink], 0x04141207
        jne     .failed
        cmp     byte [cfl_attempts], 0
        jne     .failed
        cmp     qword [cfl_retry_after], 0
        jne     .failed
        cmp     ebx, 14                  ; 3 fast, 5 slow, 6 training writes
        jne     .audio
        ; Lose lock once more, without unplugging. After the fast
        ; failures a waking sink must complete CR, EQ and VERIFY.
        mov     ebp, 158
        mov     dword [fixture_lock], 0
        mov     byte [fixture_reject], 1
        add     qword [fixture_time], IRQ_TICK_HZ
        call    cfl_poll
        cmp     byte [cfl_phase], CFL_CHECK
        jne     .failed
        call    .advance
        add     qword [fixture_time], IRQ_TICK_HZ
        call    cfl_poll
        add     qword [fixture_time], IRQ_TICK_HZ
        call    cfl_poll
        add     ebx, 3
        cmp     [fixture_writes], ebx
        jne     .failed
        mov     byte [fixture_reject], 0
        add     qword [fixture_time], 5*IRQ_TICK_HZ
        call    cfl_poll
        jmp     .train
.audio:
        call    fixture_dp_audio
        jc      .failed
        mov     ebp, 0x710
        cmp     byte [fixture_aux_bad], 0
        jne     .failed
        mov     ebp, 0x711
        cmp     byte [fixture_aux_seen], 7
        jne     .failed
        ; Keep only a synthetic ready indication for the live UI.
        ; No real CNP port is armed. The guest writes to the QEMU HDA.
        mov     byte [hda_dp_state], DP_ON
        lea     rsi, [.pass]
        call    com1_puts
        jmp     .out
.failed:
        mov     byte [cfl_active], 0
        lea     rsi, [.error]
        call    com1_puts
        mov     eax, ebp
        call    com1_puthex
        mov     rax, [video_gop_pa]
        call    com1_puthex
        mov     eax, [video_gop_width]
        call    com1_puthex
        mov     eax, [cfl_refresh]
        call    com1_puthex
        mov     eax, [cfl_sink]
        call    com1_puthex
        mov     eax, [fixture_mapped]
        call    com1_puthex
.out:
        mov     byte [fixture_in_test], 0
        mov     byte [video_gpu_dirty], 1
        mov     qword [video_gop_next_frame], 0
        video_leave
        ret
.advance:
        add     qword [fixture_time], 10
        jmp     cfl_poll
.delays db 5,10,20,30,30,0
.pass db 'CFL-AUX-OK',13,10,'CFL-VBT-OK',13,10,'CFL-REGISTERS-OK',13,10,0
.error db 'CFL-REGISTERS-FAIL',13,10,0

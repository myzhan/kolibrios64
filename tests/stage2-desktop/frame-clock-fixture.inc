; Exercise the production deadline and interrupt logic against a virtual
; 6 MHz counter. The test builder substitutes only TSC and LAPIC access,
; and redirects all mutable clock state to private storage.
fixture_clock:
        app_enter
        mov     byte [fc_desktop_burst],100
        call    fc_desktop_frame_interrupt
        jc      .fail
        cmp     dword [fc_lapic],1000
        jne     .fail
        xor     ebx,ebx
        xor     edi,edi
        xor     esi,esi
        ; One second of continuous damage, starting exactly on a slot.
        ; At each display wake poll readiness, but never spend a slot twice.
        mov     r15d,1000
.advance:
        call    fc_video_frame_due
        jc      .timer
        mov     byte [fc_video_frame_avx2_used],1
        call    fc_video_frame_grant
        cmp     byte [fc_video_frame_avx2_used],0
        jne     .fail
        inc     ebx
        call    fc_video_frame_due
        jnc     .fail
.timer:
        add     qword [fc_now],6000
        call    fc_desktop_frame_interrupt
        jc      .wake
        inc     edi
        inc     qword [fc_irq_tick_count]
        jmp     .step
.wake:
        inc     esi
.step:
        dec     r15d
        jnz     .advance
        cmp     edi,100
        jne     .fail
        cmp     esi,900
        jne     .fail
        cmp     ebx,60
        jne     .fail
        cmp     qword [fc_video_frame_deadline],6000000
        jne     .fail
        cmp     dword [fc_lapic],10000
        jne     .fail
        cmp     byte [fc_desktop_fast_timer],0
        jne     .fail
        ; Skip late frames without a catch-up burst.
        add     qword [fc_now],550000
        call    fc_video_frame_due
        jc      .fail
        call    fc_video_frame_grant
        cmp     qword [fc_video_frame_deadline],6650000
        jne     .fail
        call    fc_video_frame_due
        jnc     .fail
        ; The hardware counter can advance before the timer, including
        ; wrap-around. A stuck counter must release a pending frame too.
        mov     byte [fc_cfl_active],1
        mov     dword [fc_cfl_last_frame],-1
        call    fc_video_frame_due
        jc      .fail
        cmp     r8d,1
        jne     .fail
        call    fc_video_frame_grant
        cmp     qword [fc_video_frame_budget],50000
        jne     .fail
        add     qword [fc_now],62499
        call    fc_video_frame_due
        jnc     .fail
        inc     qword [fc_now]
        call    fc_video_frame_due
        jc      .fail
        cmp     r8d,2
        jne     .fail
        ; A stalled TSC may not starve the regular scheduler.
        mov     byte [fc_desktop_burst],12
        call    fc_desktop_frame_interrupt
        jc      .fail
        mov     edi,19
.stuck:
        call    fc_desktop_frame_interrupt
        jnc     .fail
        dec     edi
        jnz     .stuck
        call    fc_desktop_frame_interrupt
        jc      .fail
        cmp     qword [fc_desktop_tick_cycles],0
        jne     .fail
        cmp     dword [fc_lapic],10000
        jne     .fail
        lea     rsi,[.ok]
        call    com1_puts
.fail:
        app_leave
        ret
.ok db 'FRAME-CLOCK-OK',13,10,0
fc_cfl_frame:
        mov     eax,1
        xor     edx,edx
        ret
fc_desktop_read_tsc:
        mov     rax,[fc_now]
        ret
align 8
fc_now dq 0
fc_lapic dd 0
fc_desktop_service_count dd 10000
fc_desktop_wake_count dd 1000
fc_desktop_tick_cycles dq 60000
fc_desktop_service_deadline dq 0
fc_desktop_fast_timer db 0
fc_desktop_burst db 0
fc_desktop_display_wake db 0
fc_desktop_subticks db 0
fc_irq_tsc_hz dq 6000000
fc_irq_tick_count dq 0
fc_cfl_active db 0
fc_cfl_refresh dd 120000
fc_cfl_last_frame dd 0
fc_video_frame_source dd 0
fc_video_frame_budget dq 0
fc_video_frame_begin dq 0
fc_video_frame_deadline dq 0
fc_video_frame_bytes dq 0
fc_video_gop_next_frame dq 0
fc_video_frame_helpers dd 0
fc_video_frame_avx2_used db 0

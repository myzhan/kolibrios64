; The desktop may request short BSP wakeups while a frame is in flight.
; Only 100 Hz service boundaries advance OS time and preempt user code.
; Start and stop at those boundaries so arming a burst cannot postpone
; the next task tick. Neither the AP timers nor boot IRQ tests opt in.
desktop_frame_clock_init:
        mov     eax,[desktop_service_count]
        xor     edx,edx
        mov     ecx,10
        div     ecx
        test    eax,eax
        jz      .out
        mov     [desktop_wake_count],eax
        mov     rax,[irq_tsc_hz]
        cmp     rax,1000000
        jb      .out
        xor     edx,edx
        mov     ecx,IRQ_TICK_HZ
        div     rcx
        mov     [desktop_tick_cycles],rax
.out:
        ret

; Called only on the BSP's timer vector. RSI is the LAPIC mapping.
; CF set means this was a display wake, not a scheduler interrupt.
desktop_frame_interrupt:
        cmp     byte [desktop_fast_timer],0
        jne     .fast
        cmp     byte [desktop_burst],0
        je      .service
        cmp     qword [desktop_tick_cycles],0
        je      .service
        mov     byte [desktop_fast_timer],1
        mov     eax,[desktop_wake_count]
        lapic_write rsi,IRQ_LAPIC_INIT_COUNT,eax
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,[desktop_tick_cycles]
        mov     [desktop_service_deadline],rax
        jmp     .service
.fast:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     rcx,[desktop_service_deadline]
        cmp     rax,rcx
        jae     .boundary
        sub     rcx,rax
        cmp     rcx,[desktop_tick_cycles]
        ja      .fault
        inc     byte [desktop_subticks]
        cmp     byte [desktop_subticks],20
        jae     .fault                ; a frozen counter cannot freeze tasks
        mov     byte [desktop_display_wake],1
        stc
        ret
.boundary:
        mov     byte [desktop_subticks],0
        add     rcx,[desktop_tick_cycles]
        cmp     rax,rcx
        jb      .phase
        ; A long IF=0 section missed an entire period. Resume without
        ; replaying a queue of missed interrupts against user processes.
        mov     rcx,rax
        add     rcx,[desktop_tick_cycles]
.phase:
        mov     [desktop_service_deadline],rcx
        dec     byte [desktop_burst]
        jnz     .service
        jmp     .idle
.fault:
        mov     qword [desktop_tick_cycles],0
        mov     byte [desktop_burst],0
.idle:
        mov     byte [desktop_fast_timer],0
        mov     eax,[desktop_service_count]
        lapic_write rsi,IRQ_LAPIC_INIT_COUNT,eax
.service:
        clc
        ret

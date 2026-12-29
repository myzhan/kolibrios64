; The 100 Hz timer paces user tasks and polls the graphics config event.
desktop_start_timer:
        mov     rax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, IRQ_TICK_HZ
        div     rcx
        mov     [desktop_service_count],eax
        mov     rdx, IRQ_LAPIC_VA
if defined K64_RUNTIME
        lapic_write rdx, IRQ_LAPIC_LVT_TIMER, IRQ_VEC_TIMER or IRQ_LVT_PERIODIC
else
        mov     dword [rdx + IRQ_LAPIC_LVT_TIMER], IRQ_VEC_TIMER or IRQ_LVT_PERIODIC
end if
if defined K64_RUNTIME
        lapic_write rdx, IRQ_LAPIC_INIT_COUNT, eax
else
        mov     [rdx + IRQ_LAPIC_INIT_COUNT], eax
end if
        jmp     desktop_frame_clock_init

include 'lapic-frame-clock.inc'

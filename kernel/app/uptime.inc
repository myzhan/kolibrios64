; Original core/apic.inc get_clock_ns and 26.9. System requests run
; on the BSP. Use its calibrated TSC across long periods with masked
; interrupts, without adding up application CPU time or reading AP clocks.
app_uptime:
        mov     r8,[irq_tick_count]
        mov     [r12+CPU_FRAME_RDX],r8
        cmp     qword [app_uptime_coarse],0
        jne     .ticks
        mov     rcx,[irq_tsc_hz]
        app_read_tsc
        sub     rax,[app_boot_tsc]
        jc      .fallback
        mov     edx,1000000000
        mul     rdx
        cmp     rdx,rcx                 ; zero frequency or quotient overflow
        jae     .fallback
        div     rcx
        cmp     rax,[app_uptime_ns]
        jae     .publish
.fallback:
        ; Keep elapsed time if the counter is reset. With no calibration
        ; at boot this is exactly timer_ticks * 10,000,000 as on i386.
        mov     qword [app_uptime_coarse],1
.ticks:
        mov     rax,r8
        sub     rax,[app_uptime_ticks]
        imul    rax,rax,10000000
        add     rax,[app_uptime_ns]
.publish:
        mov     [app_uptime_ns],rax
        mov     [app_uptime_ticks],r8
        ret

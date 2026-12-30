; Real BSP LAPIC and real user frames. Feed a single pending pixel from
; the first short IRQ after each service tick. Do not alter clock deadlines.
slice_enter:
        mov     rax,'SLICEBAD'
        cmp     [rcx+CPU_FRAME_R15],rax
        je      slice_fail
        mov     rax,'SLICECPU'
        cmp     [rcx+CPU_FRAME_R15],rax
        jne     .out
        mov     byte [desktop_burst],12
        mov     rax,[rcx+CPU_FRAME_R14]
        cmp     rax,[slice_iterations]
        jbe     .out
        mov     [slice_iterations],rax
        cmp     dword [slice_verified],8
        jb      .out
        cmp     dword [slice_verified],9
        jae     .out
        mov     rax,[irq_tick_count]
        sub     rax,[slice_first]
        cmp     rax,5
        jb      .out
        inc     dword [slice_verified]
        push    rsi
        sub     rsp,32
        lea     rsi,[.msg]
        call    com1_puts
        add     rsp,32
        pop     rsi
.out:
        ret
.msg    db 'FRAME-SLICE-OK',13,10,0

slice_damage:
        mov     rax,'SLICECPU'
        cmp     [rcx+CPU_FRAME_R15],rax
        jne     .out
        cmp     byte [video_gop_seeded],0
        je      .out
        cmp     dword [slice_verified],8
        jae     .out
        cmp     byte [video_gpu_dirty],0
        je      .fresh
        cmp     byte [slice_waiting],0
        jne     .pending
        jmp     .out
.fresh:
        cmp     qword [slice_first],0
        jne     .mark
        mov     rax,[irq_tick_count]
        mov     [slice_first],rax
        ; A pending completion on the otherwise unused second host must
        ; grant a deadline without advancing its consumer or touching ERDP.
        cmp     byte [xhci2.xhci_online],0
        jne     slice_fail
        mov     byte [xhci2.xhci_online],1
        mov     dword [xhci2.xhci_event_index],3
        mov     dword [xhci2.xhci_event_cycle],1
        mov     dword [xhci2.xhci_events+3*16+12],0
        sub     rsp,40
        call    xhci2.xhci_frame_ready
        je      slice_fail
        mov     dword [xhci2.xhci_events+3*16+12],1
        call    xhci2.xhci_frame_ready
        jne     slice_fail
        cmp     dword [xhci2.xhci_event_index],3
        jne     slice_fail
        mov     byte [xhci2.xhci_online],0
        call    xhci2.xhci_frame_ready
        je      slice_fail
        add     rsp,40
.mark:
        mov     rax,[video_canvas_ptr]
        xor     dword [rax+64],0xffffff
        mov     eax,[rax+64]
        mov     [slice_color],eax
        mov     r10d,16
        xor     r11d,r11d
        mov     r8d,1
        mov     r9d,1
        sub     rsp,40
        call    video_damage_rect
        ; The interrupt path must defer until due, respect unconsumed
        ; edges, and never interrupt debugger-owned slices.
        push    qword [video_gop_next_frame]
        sub     rsp,40
        mov     qword [video_gop_next_frame],-1
        call    desktop_frame_user_due
        jnc     slice_fail
        mov     qword [video_gop_next_frame],0
        inc     qword [input_mouse_edge_write]
        call    desktop_frame_user_due
        jnc     slice_fail
        dec     qword [input_mouse_edge_write]
        mov     rax,[app_task_running]
        mov     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        call    desktop_frame_user_due
        jnc     slice_fail
        mov     rax,[app_task_running]
        mov     byte [rax+task_debug_state],0
        call    desktop_frame_user_due
        jc      slice_fail
        add     rsp,40
        pop     qword [video_gop_next_frame]
        add     rsp,40
        mov     byte [slice_waiting],1
.pending:
        mov     rax,[irq_tick_count]
        mov     [slice_tick],rax
        mov     rax,[video_frame_count]
        mov     [slice_count],rax
        mov     rax,[app_thread_running]
        mov     [slice_thread],rax
        mov     rax,[app_task_switches]
        mov     [slice_switches],rax
.out:
        ret

slice_check:
        cmp     byte [slice_waiting],1
        jne     .out
        cmp     r13,[slice_thread]
        jne     slice_fail
        cmp     qword [app_thread_running],0
        jne     slice_fail
        cmp     qword [app_task_running],0
        jne     slice_fail
        mov     rax,cr3
        cmp     rax,[mm_vmm_state+MM_VMM_STATE.root_phys]
        jne     slice_fail
        mov     rax,[slice_tick]
        cmp     rax,[irq_tick_count]
        jne     slice_fail
        mov     rax,[slice_switches]
        cmp     rax,[app_task_switches]
        jne     slice_fail
        mov     rax,[slice_count]
        inc     rax
        cmp     rax,[video_frame_count]
        jne     slice_fail
        mov     rax,[video_shadow_ptr]
        mov     ecx,[slice_color]
        cmp     [rax+64],ecx
        jne     slice_fail
        inc     dword [slice_verified]
        mov     byte [slice_waiting],0
.out:
        ret

slice_fail:
        and     rsp,-16
        sub     rsp,32
        lea     rsi,[.msg]
        call    com1_puts
        jmp     cpu_halt_forever
.msg    db 'FRAME-SLICE-FAIL',13,10,0

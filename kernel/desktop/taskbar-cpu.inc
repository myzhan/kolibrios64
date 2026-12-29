desktop_read_tsc:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        ret

; The BSP includes time outside the desktop HLT, including kernel work.
; The AP scheduler contributes completed user slices without cross-CPU TSC
; subtraction. Short AP interrupt handlers are outside this estimate.
desktop_cpu_meter_update:
        ; Paint the meter after the engine has finished reading this
        ; canvas. Keep the deadline armed so no sample is lost.
        cmp     byte [bcs_pending],0
        jne     .out
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CPU
        jz      .out
        mov     rax,[irq_tick_count]
        cmp     rax,[desktop_cpu_next_tick]
        jb      .out
        add     rax,100
        mov     [desktop_cpu_next_tick],rax
        desktop_enter
        call    desktop_read_tsc
        mov     r12,rax
        mov     r13,[desktop_idle_tsc]
        call    app_runtime_cycles
        mov     r15d,eax
        sub     r8,[app_bsp_runtime_tsc]
        mov     r14,r8
        xor     ebx,ebx
        cmp     r15d,[desktop_cpu_last_count]
        jne     .sample
        mov     rcx,r12
        sub     rcx,[desktop_cpu_last_tsc]
        jbe     .sample
        mov     rdx,r13
        sub     rdx,[desktop_cpu_last_idle]
        jb      .sample
        mov     rax,rcx
        sub     rax,rdx
        cmovc   rax,rbx
        mov     rdx,r14
        sub     rdx,[desktop_cpu_last_ap]
        jb      .sample
        add     rax,rdx
        imul    rcx,r15
        jo      .sample
        test    rcx,rcx
        jz      .sample
        cmp     rax,rcx
        cmova   rax,rcx
        mov     edx,100
        mul     rdx
        div     rcx
        mov     ebx,eax
.sample:
        mov     [desktop_cpu_last_tsc],r12
        mov     [desktop_cpu_last_idle],r13
        mov     [desktop_cpu_last_ap],r14
        mov     [desktop_cpu_last_count],r15d
        cmp     [desktop_cpu_percent],ebx
        je      .same
        mov     [desktop_cpu_percent],ebx
        call    desktop_cpu_meter_refresh
.same:
        desktop_leave
.out:
        ret

; Windows, drag snapshots, dock and notices are clipped to the work area.
; A hidden bar is painted afresh when unfolded or leaving fullscreen.
desktop_cpu_meter_refresh:
        cmp     byte [app_window_dirty],0
        jne     .out
        cmp     byte [app_fullscreen_visible],0
        jne     .out
        cmp     dword [desktop_bar_h],0
        je      .out
        cmp     dword [desktop_bar_folded],0
        jne     .out
        cmp     qword [desktop_menu_flag],0
        jne     .full
        cmp     qword [app_task_menu_tid],0
        jne     .full
        desktop_enter
        call    desktop_cpu_meter_rect
        ; Leave a distant cursor alone. If it overlaps, save its new
        ; background so the next mouse move cannot restore the old meter.
        xor     ebx,ebx
        cmp     qword [app_cursor_saved],0
        je      .paint
        mov     eax,[app_cursor_saved_x]
        lea     r10d,[rcx+r8]
        cmp     eax,r10d
        jae     .paint
        add     eax,[app_cursor_saved_w]
        cmp     eax,ecx
        jbe     .paint
        mov     eax,[app_cursor_saved_y]
        lea     r10d,[rdx+r9]
        cmp     eax,r10d
        jae     .paint
        add     eax,[app_cursor_saved_h]
        cmp     eax,edx
        jbe     .paint
        inc     ebx
        call    app_window_erase_pointer
        call    desktop_cpu_meter_rect
.paint:
        mov     r10d,ecx
        mov     r11d,edx
        call    video_damage_rect
        call    desktop_cpu_meter_draw
        test    ebx,ebx
        jz      .done
        call    app_window_place_pointer
.done:
        desktop_leave
.out:
        ret
.full:
        mov     byte [app_window_dirty],1
        ret

desktop_cpu_meter_rect:
        mov     ecx,[desktop_bar_w]
        add     ecx,[desktop_bar_x]
        sub     ecx,DESKTOP_SCREEN_W-973
        mov     edx,[desktop_bar_button_y]
        mov     r8d,7
        mov     r9d,[desktop_bar_button_h]
        ret

desktop_cpu_meter_draw:
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CPU
        jz      .out
        desktop_enter
        call    desktop_cpu_meter_rect
        mov     eax,[desktop_bar_idle_color]
        mov     [rsp+32],eax
        call    video_fill_rect
        mov     eax,[desktop_cpu_percent]
        imul    eax,[desktop_bar_button_h]
        add     eax,99
        xor     edx,edx
        mov     ecx,100
        div     ecx
        test    eax,eax
        jz      .done
        call    desktop_cpu_meter_rect
        add     edx,r9d
        sub     edx,eax
        mov     r9d,eax
        mov     eax,[desktop_bar_cpu_color]
        mov     [rsp+32],eax
        call    video_fill_rect
.done:
        desktop_leave
.out:
        ret

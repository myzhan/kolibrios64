; Worker windows have an independent pool. Use a stable backing index
; after the process surfaces, regardless of the taskbar button order.
app_window_slot_index:
        mov     rax,rbp
        lea     rdx,[app_aux_windows]
        cmp     rax,rdx
        jb      .primary
        sub     rax,rdx
        xor     edx,edx
        mov     ecx,APP_AUX_WINDOW_SIZE
        div     ecx
        add     eax,APP_PROCESS_LIMIT
        ret
.primary:
        lea     rdx,[app_task_slots]
        sub     rax,rdx
        xor     edx,edx
        mov     ecx,APP_TASK_SIZE
        div     ecx
        ret

; RBP = owning process, R13 = worker.
app_thread_window_attach:
        app_enter
        lea     rdi,[app_aux_windows]
        mov     ecx,APP_AUX_WINDOW_LIMIT
.find:
        cmp     byte [rdi+task_status],APP_TASK_EMPTY
        je      .prepare
        add     rdi,APP_AUX_WINDOW_SIZE
        loop    .find
        mov     rax,APP_ENOMEM
        jmp     .out
.prepare:
        mov     rbx,rdi
        xor     eax,eax
        mov     ecx,APP_AUX_WINDOW_SIZE/8
        cld
        rep     stosq
        mov     rax,[rbp+task_pid]
        mov     [rbx+task_pid],rax
        mov     rax,[r13+thread_tid]
        mov     [rbx+window_tid],rax
        mov     rax,[rbp+task_title]
        mov     [rbx+task_title],rax
        lea     rsi,[rbp+task_path]
        lea     rdi,[rbx+task_path]
        mov     ecx,FS_PATH_MAX
        rep     movsb
        mov     rbp,rbx
        mov     edx,APP_FB_WIDTH*APP_FB_HEIGHT
        call    app_window_resize_surface
        test    eax,eax
        jz      .allocated
        cdqe
        jmp     .out
.allocated:
        mov     rdi,[rbp+window_pixels]
        mov     ecx,APP_FB_WIDTH*APP_FB_HEIGHT
        xor     eax,eax
        rep stosd
        mov     dword [rbx+window_width],APP_FB_WIDTH
        mov     dword [rbx+window_height],APP_FB_HEIGHT
        mov     dword [rbx+window_left],320
        mov     dword [rbx+window_top],320
        ; Independent windows receive a close request. Never tear down
        ; the entire process for a click on a worker's title bar.
        mov     byte [rbx+window_close_events],1
        mov     byte [rbx+task_status],APP_TASK_WINDOW
        mov     byte [r13+thread_redraw_pending],0
        mov     [r13+thread_window],rbx
        mov     [app_window_running],rbx
        mov     rbp,rbx
        call    app_window_raise
        xor     eax,eax
.out:
        app_leave
        ret

; RBP = owning process, RCX = thread. Also used for termination of
; another process's worker, so don't change an unrelated current binding.
app_thread_window_release:
        app_enter
        mov     rbx,[rcx+thread_window]
        cmp     rbx,rbp
        je      .out
        test    rbx,rbx
        jz      .out
        mov     [rcx+thread_window],rbp
        mov     byte [rcx+thread_redraw_pending],0
        cmp     rcx,[app_thread_running]
        jne     .remove
        mov     [app_window_running],rbp
.remove:
        mov     rbp,rbx
        call    app_window_remove
        mov     byte [rbp+task_status],APP_TASK_EMPTY
.out:
        app_leave
        ret

app_thread_windows_release_all:
        app_enter
        lea     rsi,[rbp+task_threads+THREAD_SIZE]
        mov     ebx,APP_THREAD_LIMIT-1
.next:
        mov     rcx,rsi
        call    app_thread_window_release
        add     rsi,THREAD_SIZE
        dec     ebx
        jnz     .next
        app_leave
        ret

; Snapshot a dense list for taskbar composition and hit testing. An
; application with many windows should not consume any extra process slots.
app_window_collect_buttons:
        app_enter
        xor     ebx,ebx
        lea     rdi,[app_button_list]
        lea     rsi,[app_task_slots]
        mov     ecx,APP_PROCESS_LIMIT
        mov     edx,APP_TASK_SIZE
        call    .collect
        lea     rsi,[app_aux_windows]
        mov     ecx,APP_AUX_WINDOW_LIMIT
        mov     edx,APP_AUX_WINDOW_SIZE
        call    .collect
        mov     [app_button_count],ebx
        ; Preserve the normal minimum button grid on small desktops.
        mov     eax,APP_PROCESS_LIMIT
        cmp     eax,ebx
        cmovb   eax,ebx
        cmp     eax,[desktop_bar_capacity]
        je      .done
        mov     [desktop_bar_capacity],eax
        mov     ebx,[desktop_bar_first]
        call    desktop_taskbar_width
        cmp     ebx,[desktop_bar_capacity]
        jae     .done
        mov     [desktop_bar_first],ebx
.done:
        app_leave
        ret
.collect:
        test    byte [rsi+task_status],APP_WINDOW_LIVE_BIT
        jz      .next
        cmp     qword [rsi+task_console_owner],0
        jne     .next
        cmp     byte [rsi+window_withdrawn],0
        jne     .next
        mov     rax,[rsi+window_tid]
        mov     [app_button_tid+rbx*8],rax
        mov     [rdi+rbx*8],rsi
        mov     [rsi+window_button_index],ebx
        inc     ebx
.next:
        add     rsi,rdx
        dec     ecx
        jnz     .collect
        ret

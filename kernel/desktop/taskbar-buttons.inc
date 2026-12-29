; PanelWidth is a requested pixel width. Keep the request across host
; resizes and clamp only the live panel. Reserve room for all task slots
; at normal widths. A short panel gets two paging buttons instead.
TASKBAR_PAGE_W = 12
TASKBAR_TAB_MIN = 32
TASKBAR_FOLD_W = 10

desktop_taskbar_width:
        mov     eax,[desktop_bar_width_request]
        mov     ecx,[video_logical_width]
        sub     ecx,[desktop_bar_x]
        sub     ecx,[desktop_bar_x]
        test    eax,eax
        cmovz   eax,ecx
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [desktop_bar_w],eax
        mov     edx,[desktop_bar_x]
        add     edx,APP_WINDOW_TASK_X
        mov     [desktop_bar_tasks_left],edx
        mov     dword [desktop_bar_first],0
        mov     ecx,[desktop_bar_capacity]
        sub     eax,APP_WINDOW_TASK_X+APP_WINDOW_TRAY_W
        imul    edx,ecx,TASKBAR_TAB_MIN
        cmp     eax,edx
        jae     .step
        add     dword [desktop_bar_tasks_left],TASKBAR_PAGE_W
        sub     eax,2*TASKBAR_PAGE_W
        mov     ecx,eax
        shr     ecx,5
        jnz     .step
        inc     ecx
.step:
        mov     [desktop_bar_slots],ecx
        add     eax,APP_WINDOW_TASK_GAP
        xor     edx,edx
        div     ecx
        mov     [desktop_bar_task_step],eax
        ret

; TASKBAR.ASM selects the page of the Alt+Tab candidate. The switcher
; uses stacking order, whereas buttons are packed by window slot. Resolve
; the TID after collecting buttons so a closed or reused slot cannot match.
desktop_taskbar_follow_switch:
        mov     r8,[desktop_switch_commit_tid]
        mov     qword [desktop_switch_commit_tid],0
        cmp     qword [desktop_switch_tid],0
        cmovne  r8,[desktop_switch_tid]
        mov     ecx,[desktop_bar_slots]
        mov     r9d,[app_button_count]
        cmp     ecx,r9d
        jae     .first
        test    ecx,ecx
        jz      .first
        test    r8,r8
        jz      .clamp
        xor     eax,eax
.find:
        cmp     [app_button_tid+rax*8],r8
        je      .page
        inc     eax
        cmp     eax,r9d
        jb      .find
.clamp:
        ; Preserve manual page changes, but never leave a blank page
        ; after a close or a change in the number of buttons per page.
        mov     eax,[desktop_bar_first]
        dec     r9d
        cmp     eax,r9d
        cmova   eax,r9d
.page:
        xor     edx,edx
        div     ecx
        imul    eax,ecx
        mov     [desktop_bar_first],eax
        ret
.first:
        mov     dword [desktop_bar_first],0
        ret

; Compact page arrows occupy the first and last cells of the task area.
desktop_taskbar_pages:
        cmp     dword [desktop_bar_show_apps],0
        je      .out
        mov     eax,[desktop_bar_slots]
        cmp     eax,[app_button_count]
        jae     .out
        sub     rsp,40
        mov     ecx,[desktop_bar_x]
        add     ecx,APP_WINDOW_TASK_X+3
        mov     edx,[desktop_bar_label_y]
        mov     r8d,[desktop_bar_page_color]
        lea     r9,[taskbar_left_arrow]
        call    classic_text
        mov     ecx,[desktop_bar_w]
        add     ecx,[desktop_bar_x]
        sub     ecx,APP_WINDOW_TRAY_W+TASKBAR_PAGE_W-3
        mov     edx,[desktop_bar_label_y]
        mov     r8d,[desktop_bar_page_color]
        lea     r9,[taskbar_right_arrow]
        call    classic_text
        add     rsp,40
.out:
        ret

; The little restore tab stays against the requested screen edge.
desktop_taskbar_fold_draw:
        desktop_enter
        mov     ebx,[desktop_bar_x]
        lea     rbp,[taskbar_right_arrow]
        cmp     dword [desktop_bar_folded],0
        jl      .draw
        mov     ebx,[video_logical_width]
        sub     ebx,[desktop_bar_x]
        sub     ebx,TASKBAR_FOLD_W
        lea     rbp,[taskbar_left_arrow]
.draw:
        mov     ecx,ebx
        mov     edx,[desktop_bar_y]
        mov     r8d,TASKBAR_FOLD_W
        mov     r9d,[desktop_bar_h]
        mov     dword [rsp+32],0x687796
        call    video_fill_rect
        lea     ecx,[rbx+2]
        mov     edx,[desktop_bar_label_y]
        mov     r8d,[desktop_bar_text_color]
        mov     r9,rbp
        call    classic_text
        desktop_leave
        ret

taskbar_left_arrow db '<',0
taskbar_right_arrow db '>',0

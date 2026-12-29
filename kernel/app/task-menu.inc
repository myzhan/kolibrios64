; TASKBAR/ctx_menu.asm. The menu is a compositor overlay. A lifetime TID
; selects one button even when several windows share the same process.
TASK_MENU_W = 134
TASK_MENU_H = 61
TASK_MENU_CLOSE_Y = 22
TASK_MENU_ACTION_Y = 40
TASK_MENU_ROW_H = 18
include 'desktop-menu.inc'

; RBP = taskbar window, R12D = sampled pointer x.
app_task_menu_open:
        app_enter
        mov     rax,rbp
        call    app_window_switchable
        jc      .out
        mov     eax,[video_logical_width]
        mov     dword [app_popup_width],TASK_MENU_W
        sub     eax,TASK_MENU_W
        jc      .out
        cmp     eax,r12d
        cmova   eax,r12d
        mov     [app_task_menu_x],eax
        mov     eax,[desktop_work_top]
        test    eax,eax
        jnz     .top
        mov     eax,[desktop_work_bottom]
        sub     eax,TASK_MENU_H
        jc      .out
.top:
        mov     [app_task_menu_y],eax
        mov     rax,[rbp+window_tid]
        mov     [app_task_menu_tid],rax
        mov     qword [app_window_drag_owner],0
        call    app_window_suspend_input
        or      byte [app_window_dirty],APP_OVERLAY
.out:
        app_leave
        ret

app_task_menu_dismiss:
        mov     qword [app_task_menu_tid],0
        or      byte [app_window_dirty],APP_OVERLAY
        ret

; Revalidate the binding on each action. A detached thread can still
; exist and point at its process's main window. Do not redirect there.
app_task_menu_target:
        sub     rsp,40
        mov     rcx,[app_task_menu_tid]
        call    app_thread_lookup
        test    rax,rax
        jz      .out
        mov     rax,[rax+thread_window]
        cmp     rcx,[rax+window_tid]
        jne     .invalid
        call    app_window_switchable
        jnc     .out
.invalid:
        xor     eax,eax
.out:
        add     rsp,40
        ret

; Consume ordinary keys until Escape. Global Alt+F4 acts on the menu
; target through desktop_classic_close, not on an unrelated foreground app.
app_task_menu_pump:
        cmp     qword [app_task_menu_tid],0
        je      .out
        cmp     qword [desktop_menu_flag],0
        jne     app_task_menu_dismiss
        cmp     qword [app_fullscreen_owner],0
        jne     app_task_menu_dismiss
        cmp     dword [desktop_bar_h],0
        je      app_task_menu_dismiss
        mov     eax,[app_task_menu_x]
        add     eax,[app_popup_width]
        cmp     eax,[video_logical_width]
        ja      app_task_menu_dismiss
        mov     eax,[app_task_menu_y]
        cmp     eax,[desktop_work_top]
        jb      app_task_menu_dismiss
        mov     edx,TASK_MENU_H
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        jne     .height
        mov     edx,[app_popup_height]
.height:
        add     eax,edx
        cmp     eax,[desktop_work_bottom]
        ja      app_task_menu_dismiss
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        je      app_desktop_menu_pump
.key:
        mov     rax,[input_kbd_head]
        cmp     rax,[input_kbd_used]
        jae     .out
        inc     qword [input_kbd_head]
        input_kbd_slot
        cmp     dword [input_kbd_buf+rax+8],1
        jne     .key
        jmp     app_task_menu_dismiss
.out:
        ret

; Primary press in desktop coordinates R12D/R13D. Clicking outside
; dismisses the overlay without delivering that click to the application.
app_task_menu_click:
        mov     eax,r12d
        sub     eax,[app_task_menu_x]
        cmp     eax,[app_popup_width]
        jae     app_task_menu_dismiss
        mov     eax,r13d
        sub     eax,[app_task_menu_y]
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        je      app_desktop_menu_click
        cmp     eax,TASK_MENU_H
        jae     app_task_menu_dismiss
        sub     eax,TASK_MENU_CLOSE_Y
        cmp     eax,TASK_MENU_ROW_H
        jb      app_task_menu_close
        cmp     eax,2*TASK_MENU_ROW_H
        jae     .out
        app_enter
        call    app_task_menu_target
        call    app_task_menu_dismiss
        test    rax,rax
        jz      .leave
        mov     rbp,rax
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        jne     .minimize
        ; Original 18.22 restores without taking keyboard focus.
        call    app_window_restore
        jmp     .leave
.minimize:
        call    app_window_hide
.leave:
        app_leave
.out:
        ret

app_task_menu_close:
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        je      app_task_menu_dismiss
        app_enter
        call    app_task_menu_target
        call    app_task_menu_dismiss
        test    rax,rax
        jz      .out
        mov     rbp,rax
        call    app_window_raise
        call    app_window_request_close
.out:
        app_leave
        ret

app_task_menu_draw:
        cmp     qword [app_task_menu_tid],0
        je      .out
        app_enter
        mov     r14d,[app_popup_height]
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        je      .frame
        mov     r14d,TASK_MENU_H
        call    app_task_menu_target
        test    rax,rax
        jz      .stale
        mov     rbp,rax
.frame:
        mov     r12d,[app_task_menu_x]
        mov     r13d,[app_task_menu_y]
        mov     ecx,r12d
        mov     edx,r13d
        mov     r8d,[app_popup_width]
        mov     r9d,r14d
        mov     eax,[app_colors+SC_WORK_DARK]
        mov     [rsp+32],eax
        call    app_overlay_fill
        lea     ecx,[r12+1]
        lea     edx,[r13+1]
        mov     r8d,[app_popup_width]
        sub     r8d,2
        mov     r9d,TASK_MENU_CLOSE_Y-2
        mov     eax,[app_colors+SC_GRAB]
        mov     [rsp+32],eax
        call    video_fill_rect
        lea     ecx,[r12+1]
        lea     edx,[r13+TASK_MENU_CLOSE_Y]
        mov     r8d,[app_popup_width]
        sub     r8d,2
        lea     r9d,[r14-TASK_MENU_CLOSE_Y-1]
        mov     eax,[app_colors+SC_WORK]
        mov     [rsp+32],eax
        call    video_fill_rect
        lea     ecx,[r12+32]
        lea     edx,[r13+4]
        mov     r8d,[app_colors+SC_GRAB_TEXT]
        call    .caption
        call    classic_text
        lea     ecx,[r12+33]
        lea     edx,[r13+4]
        mov     r8d,[app_colors+SC_GRAB_TEXT]
        call    .caption
        call    classic_text
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        jne     .task
        mov     rbx,[app_popup_rows]
        add     r13d,TASK_MENU_CLOSE_Y+5
        mov     ebp,1
.row:
        mov     r8d,[app_colors+SC_WORK_TEXT]
        cmp     ebp,[app_popup_selection]
        jne     .label
        lea     ecx,[r12+1]
        lea     edx,[r13-5]
        mov     r8d,[app_popup_width]
        sub     r8d,2
        mov     r9d,TASK_MENU_ROW_H
        mov     eax,[app_colors+SC_GRAB]
        mov     [rsp+32],eax
        call    video_fill_rect
        mov     r8d,[app_colors+SC_GRAB_TEXT]
.label:
        lea     ecx,[r12+6]
        mov     edx,r13d
        mov     r9,[rbx]
        cmp     qword [rbx+8],POP_FIXED
        jne     @f
        cmp     byte [desktop_icons_fixed],0
        je      @f
        lea     r9,[desktop_commands.unlock]
@@:
        call    classic_text
        add     rbx,16
        add     r13d,TASK_MENU_ROW_H
        inc     ebp
        cmp     ebp,[app_popup_count]
        jbe     .row
        jmp     .leave
.task:
        lea     ecx,[r12+4]
        lea     edx,[r13+TASK_MENU_CLOSE_Y+6]
        mov     r8d,[app_colors+SC_WORK_TEXT]
        lea     r9,[.close]
        call    classic_text
        lea     ecx,[r12+4]
        lea     edx,[r13+TASK_MENU_ACTION_Y+6]
        mov     r8d,[app_colors+SC_WORK_TEXT]
        lea     r9,[.minimize]
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        jne     .action
        lea     r9,[.restore]
.action:
        call    classic_text
        jmp     .leave
.stale:
        call    app_task_menu_dismiss
.leave:
        app_leave
.out:
        ret
.caption:
        lea     r9,[.title]
        cmp     qword [app_task_menu_tid],DESKTOP_MENU_TID
        jne     .ready
        cmp     qword [app_popup_icon],0
        je      .ready
        mov     r9,[app_popup_icon]
        add     r9,ICON_LABEL
.ready:
        ret
.title db 'KolibriOS',0
.close db 'X Close      Alt + F4',0
.minimize db 25,' Minimize',0
.restore db 24,' Restore',0

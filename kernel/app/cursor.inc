; Per-window cursor images and the background saved under the drawn pointer.
; The BSP owns both, like the window order and the framebuffer.

; Original video/cursors.inc indirect cursors. A token never exposes a
; kernel address. Validate against the calling process even when an
; auxiliary window is selected. The BSP serializes registry operations.
include 'cursor-file.inc'
app_cursor_handle:
        app_enter
        mov     rbp,[app_window_running]
        mov     r13,[app_task_running]
        mov     r14,[r12+CPU_FRAME_RSI]
        lea     rbx,[r13+task_cursor_cache]
        mov     ecx,CURSOR_HANDLE_LIMIT
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_CURSOR_LOAD
        je      .load
        test    r14,r14
        jz      .default
.find:
        cmp     [rbx],r14
        je      .found
        add     rbx,APP_CURSOR_ENTRY
        loop    .find
        jmp     .missing
.found:
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_CURSOR_DELETE
        je      .delete
        cmp     qword [rbp+task_console_owner],0
        jne     .invalid
        mov     rax,[rbp+window_cursor_handle]
        cmp     rax,r14
        je      .out
        cld
        lea     rsi,[rbx+16]
        lea     rdi,[rbp+window_cursor_pixels]
        mov     ecx,CURSOR_BITMAP_BYTES/8
        rep     movsq
        mov     rdx,[rbx+8]
        jmp     .select
.default:
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_CURSOR_SELECT
        jne     .invalid
        cmp     qword [rbp+task_console_owner],0
        jne     .invalid
        mov     rax,[rbp+window_cursor_handle]
        xor     edx,edx
.select:
        mov     [rbp+window_cursor_handle],r14
        mov     [rbp+window_cursor_shape],rdx
        mov     qword [rbp+window_cursor_region],0
        mov     byte [app_cursor_dirty],1
        jmp     .out
.delete:
        mov     qword [rbx],0
        ; Unique tokens allow a bounded scan without following stale
        ; thread pointers during auxiliary-window teardown.
        mov     rdi,r13
        lea     rsi,[app_aux_windows]
        mov     ecx,APP_AUX_WINDOW_LIMIT+1
.window:
        cmp     [rdi+window_cursor_handle],r14
        jne     .next
        mov     qword [rdi+window_cursor_shape],0
        mov     qword [rdi+window_cursor_handle],0
        mov     byte [app_cursor_dirty],1
.next:
        mov     rdi,rsi
        add     rsi,APP_AUX_WINDOW_SIZE
        loop    .window
        xor     eax,eax
        jmp     .out
.load:
        mov     r15,[r12+CPU_FRAME_RDX]
        cmp     r15,CURSOR_LOAD_MEMORY
        jbe     .slot
        mov     rax,r15
        and     rax,not 0x1f1f0000
        cmp     rax,CURSOR_LOAD_INDIRECT
        jne     .invalid
.slot:
        cmp     qword [rbx],0
        je      .copy
        add     rbx,APP_CURSOR_ENTRY
        loop    .slot
        mov     rax,APP_ENOMEM
        jmp     .out
.copy:
        cmp     r15,CURSOR_LOAD_MEMORY
        ja      .raw
        call    app_cursor_file
        test    eax,eax
        jnz     .error
        jmp     .issue
.raw:
        mov     rcx,r14
        mov     edx,CURSOR_BITMAP_BYTES
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .error
        mov     rcx,r14
        lea     rdx,[rbx+16]
        mov     r8d,CURSOR_BITMAP_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     .error
        ; Original flags encode hot X at bits 24..31, Y at bits 16..23.
        mov     eax,r15d
        shr     eax,24
        shl     rax,32
        shr     r15d,16
        and     r15d,31
        shl     r15,48
        or      rax,r15
        or      rax,32 or (32 shl 16)
        mov     [rbx+8],rax
.issue:
        mov     rax,[app_cursor_serial]
        inc     rax
        js      .missing
        mov     [app_cursor_serial],rax
        mov     [rbx],rax
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.error:
        cdqe
.out:
        app_leave
        ret

app_h_window_cursor:
        app_enter
        mov     r12,rcx                 ; syscall frame
        mov     rbp,[app_window_running]
        cmp     qword [rbp+task_console_owner],0
        jne     .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        test    rcx,rcx
        jz      .clear

        mov     r13,[r12+CPU_FRAME_RDX]
        movzx   eax,r13w               ; width
        lea     edx,[rax-1]
        cmp     edx,WINDOW_CURSOR_MAX-1
        ja      .invalid
        mov     rdx,r13
        shr     rdx,16
        movzx   ebx,dx                 ; height
        lea     r8d,[rbx-1]
        cmp     r8d,WINDOW_CURSOR_MAX-1
        ja      .invalid
        shr     rdx,16
        cmp     dx,ax                  ; hotspot x
        jae     .invalid
        shr     edx,16
        cmp     edx,ebx                ; hotspot y
        jae     .invalid
        imul    ebx,eax
        shl     ebx,2                  ; image bytes

        mov     r14,[r12+CPU_FRAME_R10] ; optional client region
        test    r14,r14
        jz      .copy
        mov     rdx,r14
        shr     rdx,32
        movzx   eax,dx
        test    eax,eax
        jz      .invalid
        movzx   r8d,r14w
        add     eax,r8d
        cmp     eax,[rbp+window_width]
        ja      .invalid
        shr     edx,16
        test    edx,edx
        jz      .invalid
        mov     rax,r14
        shr     eax,16
        add     eax,edx
        cmp     eax,[rbp+window_height]
        ja      .invalid
.copy:
        mov     edx,ebx
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_cursor_staging]
        mov     r8d,ebx
        call    app_copy_from_user
        test    eax,eax
        jnz     .out

        cld
        lea     rsi,[app_cursor_staging]
        lea     rdi,[rbp+window_cursor_pixels]
        mov     ecx,ebx
        shr     ecx,2
        rep     movsd
        mov     [rbp+window_cursor_shape],r13
        mov     [rbp+window_cursor_region],r14
        jmp     .changed
.clear:
        cmp     qword [rbp+window_cursor_shape],0
        je      .ok
        mov     qword [rbp+window_cursor_shape],0
.changed:
        mov     qword [rbp+window_cursor_handle],0
        mov     byte [app_cursor_dirty],1
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        cdqe
        app_leave
        ret

app_window_sync_pointer:
        app_enter
        mov     r12d,[input_mouse_x]
        mov     r13d,[input_mouse_y]
        cmp     r12d,[app_cursor_input_x]
        jne     .move
        cmp     r13d,[app_cursor_input_y]
        jne     .move
        cmp     byte [app_cursor_dirty],0
        je      .out
.move:
        cmp     byte [video_gpu_online],0
        jne     .cursor
        mov     byte [desktop_burst],12
.cursor:
        mov     byte [app_cursor_dirty],0
        mov     [app_cursor_input_x],r12d
        mov     [app_cursor_input_y],r13d
        mov     eax,[video_logical_width]
        ; Keep the hotspot on the input pixel, even at the last column.
        dec     eax
        cmp     r12d,eax
        cmova   r12d,eax
        mov     eax,[video_logical_height]
        dec     eax
        cmp     r13d,eax
        cmova   r13d,eax
        mov     [desktop_cursor_x],r12
        mov     [desktop_cursor_y],r13
        mov     [desktop_test_cursor_x],r12
        mov     [desktop_test_cursor_y],r13
        cmp     byte [app_fullscreen_hidden],0
        jne     .out
        call    app_window_erase_pointer
        call    app_window_place_pointer
.out:
        xor     eax,eax
        app_leave
        ret

; The standard arrow's save area has the full sprite stride, even when
; the right edge clips it. Readback, screen capture and restore need that
; original pitch. Only publish the visible rectangle to the damage table.
app_cursor_damage:
        mov     r10d,[app_cursor_saved_x]
        mov     r11d,[app_cursor_saved_y]
        mov     r8d,[video_logical_width]
        sub     r8d,r10d
        jbe     .out
        mov     r9d,[video_logical_height]
        sub     r9d,r11d
        jbe     .out
        cmp     r8d,[app_cursor_saved_w]
        cmova   r8d,[app_cursor_saved_w]
        cmp     r9d,[app_cursor_saved_h]
        cmova   r9d,[app_cursor_saved_h]
        jmp     video_damage_rect
.out:
        ret

app_window_erase_pointer:
        app_enter
        xor     ecx,ecx
        xchg    rcx,[app_cursor_saved]
        test    rcx,rcx
        jz      .out
        mov     [rsp+32],rcx
        call    app_cursor_damage
        mov     rcx,[rsp+32]
        mov     edx,[app_cursor_saved_x]
        mov     r8d,[app_cursor_saved_y]
        mov     r9d,[app_cursor_saved_w]
        mov     eax,[app_cursor_saved_h]
        mov     [rsp+32],eax
        call    video_blit_rect
.out:
        app_leave
        ret

app_window_place_pointer:
        app_enter
        xor     eax,eax
        mov     qword [app_cursor_saved],0
        cmp     byte [app_fullscreen_hidden],0
        jne     .out
        cmp     byte [app_fullscreen_visible],0
        jne     .standard
        cmp     qword [desktop_menu_flag],0
        jne     .standard
        cmp     qword [app_window_drag_owner],0
        jne     .standard
        mov     r12d,[input_mouse_x]
        mov     r13d,[input_mouse_y]
        mov     ecx,r12d
        mov     edx,r13d
        call    app_window_at_point
        test    rax,rax
        jz      .standard
        mov     rbp,rax
        cmp     qword [rbp+window_cursor_shape],0
        je      .standard
        mov     ecx,r12d
        mov     edx,r13d
        call    app_window_client_point
        cmp     rax,-1
        je      .standard

        mov     rdx,[rbp+window_cursor_region]
        test    rdx,rdx
        jz      .custom
        sub     ax,dx                 ; x relative to custom region
        jc      .standard
        mov     rcx,rdx
        shr     rcx,32
        cmp     ax,cx
        jae     .standard
        shr     eax,16
        shr     edx,16
        sub     ax,dx                 ; y relative to custom region
        jc      .standard
        shr     ecx,16
        cmp     ax,cx
        jae     .standard
.custom:
        call    cfl_cursor_hide
        call    app_window_draw_cursor
        cmp     qword [app_cursor_saved],0
        jne     .damage
        jmp     .out
.standard:
        call    cfl_cursor_place
        test    eax,eax
        jnz     .hardware
        mov     rcx,[desktop_cursor_x]
        mov     rdx,[desktop_cursor_y]
        call    desktop_cursor_place
        test    eax,eax
        jnz     .out
        lea     rax,[desktop_cursor_save]
        mov     [app_cursor_saved],rax
        mov     eax,[desktop_cursor_x]
        mov     [app_cursor_saved_x],eax
        mov     eax,[desktop_cursor_y]
        mov     [app_cursor_saved_y],eax
        mov     dword [app_cursor_saved_w],DESKTOP_SPRITE_W
        mov     dword [app_cursor_saved_h],DESKTOP_SPRITE_H
.damage:
        call    app_cursor_damage
.hardware:
        xor     eax,eax
.out:
        app_leave
        ret

; R12D:R13D = pointer coordinates, RBP = cursor owner.
; Clip the hotspot-adjusted rectangle, retaining the source image pitch.
app_window_draw_cursor:
        app_enter
        mov     rax,[rbp+window_cursor_shape]
        movzx   ebx,ax
        shr     rax,16
        movzx   r14d,ax
        shr     rax,16
        movzx   ecx,ax
        shr     eax,16
        sub     r12d,ecx
        sub     r13d,eax

        xor     ecx,ecx
        xor     edx,edx
        test    r12d,r12d
        cmovs   ecx,r12d
        cmovs   r12d,edx
        test    r13d,r13d
        cmovs   edx,r13d
        mov     eax,0
        cmovs   r13d,eax
        lea     r15d,[rbx+rcx]
        add     r14d,edx
        imul    edx,ebx
        add     edx,ecx
        neg     edx
        lea     rsi,[rbp+window_cursor_pixels+rdx*4]

        mov     eax,[video_logical_width]
        sub     eax,r12d
        cmp     r15d,eax
        cmova   r15d,eax
        mov     eax,[video_logical_height]
        sub     eax,r13d
        cmp     r14d,eax
        cmova   r14d,eax

        lea     rcx,[app_cursor_background]
        mov     edx,r12d
        mov     r8d,r13d
        mov     r9d,r15d
        mov     [rsp+32],r14d
        call    video_readback_rect
        test    eax,eax
        jnz     .out

        lea     rdx,[app_cursor_background]
        mov     [app_cursor_saved],rdx
        mov     [app_cursor_saved_x],r12d
        mov     [app_cursor_saved_y],r13d
        mov     [app_cursor_saved_w],r15d
        mov     [app_cursor_saved_h],r14d
        lea     rdi,[app_cursor_composite]
        mov     r8d,r14d
.row:
        xor     ecx,ecx
.pixel:
        mov     eax,[rsi+rcx*4]
        test    eax,0xff000000
        cmovz   eax,[rdx+rcx*4]
        mov     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,r15d
        jb      .pixel
        lea     rsi,[rsi+rbx*4]
        lea     rdx,[rdx+r15*4]
        lea     rdi,[rdi+r15*4]
        dec     r8d
        jnz     .row

        lea     rcx,[app_cursor_composite]
        mov     edx,r12d
        mov     r8d,r13d
        mov     r9d,r15d
        mov     [rsp+32],r14d
        call    video_blit_rect
.out:
        app_leave
        ret

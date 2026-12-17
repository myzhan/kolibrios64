palette:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        jmp     read_button_style

draw_window:
        canvas_box 0,0,CLIENT_W,CLIENT_H,dword [colors+SC_WORK]
        canvas_button 1,BAR,57,16,dword [colors+SC_WORK_BUTTON]
        canvas_button 342,BAR,57,16,dword [colors+SC_WORK_BUTTON]
        mov     ebx,dword [colors+SC_WORK_BUTTON_TEXT]
        lea     r8,[frame+(BAR+4)*STRIDE+361*4]
        lea     rsi,[bgr_text]
        call    draw_text6
        lea     r8,[frame+(BAR+4)*STRIDE+3*4]
        lea     rsi,[slide_text]
        cmp     dword [dir_fd],-1
        je      .label
        lea     rsi,[stop_text]
        add     r8,15*4
.label:
        call    draw_text6
        call    draw_input
        cmp     qword [pixels],0
        je      .status
        call    draw_subimage
.status:
        mov     rcx,[message]
        test    rcx,rcx
        jz      .done
.notice:
        push    rcx
        canvas_box 5,BAR-21,390,18,dword [colors+SC_WORK]
        pop     rcx
        mov     edi,10
        mov     esi,BAR-20
        mov     edx,dword [colors+SC_WORK_TEXT]
        call    draw_text
.done:
        jmp     present_canvas

draw_input:
        lea     rdi,[fn_input]
        mov     edx,34
        call    http_field_view
        mov     ecx,0xffffff
        cmp     byte [entered],0
        je      .field
        mov     ecx,0xe0e0e0
.field:
        canvas_box 59,BAR,282,16,ecx
        cmp     byte [entered],0
        je      .plain
        cmp     byte [select_all],0
        je      .cursor
        mov     edx,[field_column]
        shl     edx,3
        jz      .cursor
        canvas_box 61,BAR,edx,16,0x101010
        canvas_text 61,BAR,0xffffff,name_view
        ret
.cursor:
        mov     eax,[field_column]
        lea     edi,[rax*8+61]
        canvas_box edi,BAR,1,16,0x101010
.plain:
        canvas_text 61,BAR,0x101010,name_view
        ret

; Clip at the original image origin. Arrows pan an oversized canvas.
macro axis field, viewport, offset, length
        local bounded
        mov     length,[field]
        xor     eax,eax
        cmp     length,viewport
        jbe     bounded
        mov     edx,length
        sub     edx,viewport
        mov     eax,[offset]
        xor     ecx,ecx
        test    eax,eax
        cmovs   eax,ecx
        cmp     eax,edx
        cmova   eax,edx
        mov     length,viewport
bounded:
        mov     [offset],eax
end macro

draw_subimage:
        axis image_width,VIEW_W,pan_x,r12d
        axis image_height,VIEW_H,pan_y,r13d
        imul    eax,[image_width]
        add     eax,[pan_x]
        mov     rsi,[pixels]
        lea     rsi,[rsi+rax*4]
        lea     rdi,[frame+VIEW_Y*STRIDE+VIEW_X*4]
        mov     r8d,[image_width]
        sub     r8d,r12d
        mov     r9d,CLIENT_W
        sub     r9d,r12d
.row:
        mov     ecx,r12d
        rep movsd
        lea     rsi,[rsi+r8*4]
        lea     rdi,[rdi+r9*4]
        dec     r13d
        jnz     .row
        ret

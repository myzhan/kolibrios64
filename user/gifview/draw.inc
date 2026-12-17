palette:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret

draw_window:
        canvas_box 0,0,CLIENT_W,CLIENT_H,dword [colors+SC_WORK]
        call    draw_input
        cmp     byte [rbp+image_gif],0
        je      .status
        call    draw_subimage
.status:
        mov     rcx,[message]
        test    rcx,rcx
        jnz     .notice
        mov     rcx,[status_text]
        test    rcx,rcx
        jz      .done
.notice:
        push    rcx
        canvas_box 5,CLIENT_H-22,680,18,dword [colors+SC_WORK]
        pop     rcx
        mov     edi,10
        mov     esi,CLIENT_H-21
        mov     edx,dword [colors+SC_WORK_TEXT]
        call    draw_text
.done:
        jmp     present_canvas

draw_input:
        lea     rdi,[fn_input]
        mov     edx,83
        call    http_field_view
        mov     ecx,0xaabbcc
        cmp     byte [entered],0
        je      .field
        mov     ecx,0xe0e0e0
.field:
        canvas_box 5,5,680,16,ecx
        cmp     byte [entered],0
        je      .plain
        cmp     byte [select_all],0
        je      .cursor
        mov     edx,[field_column]
        shl     edx,3
        jz      .cursor
        canvas_box 10,5,edx,16,0x107a30
        canvas_text 10,5,0xffffff,name_view
        ret
.cursor:
        mov     eax,[field_column]
        lea     edi,[rax*8+10]
        canvas_box edi,5,1,16,0x107a30
.plain:
        canvas_text 10,5,0x107a30,name_view
        ret

; Clip at the original image origin. Arrows pan an oversized canvas.
macro axis field, viewport, offset, length
        local bounded
        mov     length,[rbp+field]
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
        imul    eax,[rbp+image_stride]
        mov     edx,[pan_x]
        lea     edx,[rdx+rdx*2]
        add     eax,edx
        mov     rsi,[gif_canvas]
        add     rsi,rax
        lea     rdi,[frame+VIEW_Y*STRIDE+VIEW_X*4]
.row:
        mov     r8,rsi
        mov     r9,rdi
        mov     ecx,r12d
.pixel:
        movzx   eax,word [rsi]
        movzx   edx,byte [rsi+2]
        shl     edx,16
        or      eax,edx
        stosd
        add     rsi,3
        loop    .pixel
        mov     esi,[rbp+image_stride]
        add     rsi,r8
        lea     rdi,[r9+STRIDE]
        dec     r13d
        jnz     .row
        ret

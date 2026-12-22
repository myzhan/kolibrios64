paint_forms:
        lea     r12,[form_slots]
        mov     r13d,[form_count]
.next:
        test    r13d,r13d
        jz      .done
        mov     edx,[r12+fc_width]
        test    edx,edx
        jz      .skip
        mov     r14d,[r12+fc_y]
        sub     r14d,[scroll_y]
        mov     eax,[page_view_h]
        sub     eax,[r12+fc_height]
        jb      .skip
        cmp     r14d,eax
        ja      .skip
        add     r14d,TOP_Y
        cmp     dword [r12+fc_custom],0
        je      .native
        call    paint_indicator
        jmp     .skip
.native:
        mov     ecx,0x8c98a8
        cmp     r12,[form_focus]
        jne     .border
        mov     ecx,0x266dd3
.border:
        canvas_box [r12+fc_x],r14d,edx,22,ecx
        mov     edi,[r12+fc_x]
        inc     edi
        lea     esi,[r14+1]
        sub     edx,2
        mov     ecx,0xffffff
        cmp     dword [r12+fc_kind],FC_SUBMIT
        jae     .grey
        cmp     byte [r12+fc_disabled],0
        je      .inside
.grey:
        mov     ecx,0xeaeaea
.inside:
        canvas_box edi,esi,edx,20,ecx
        mov     eax,[r12+fc_kind]
        cmp     eax,FC_PASSWORD
        jbe     .field
        cmp     eax,FC_RADIO
        ja      .button
        cmp     byte [r12+fc_checked],0
        je      .skip
        lea     rcx,[fc_tick]
        cmp     eax,FC_RADIO
        jne     .mark
        lea     rcx,[fc_dot]
.mark:
        mov     edi,[r12+fc_x]
        add     edi,6
        lea     esi,[r14+3]
        xor     edx,edx
        call    draw_text
        jmp     .skip
.button:
        lea     rsi,[r12+fc_label]
        cmp     byte [rsi],0
        jne     .caption
        lea     rsi,[r12+fc_value]
        cmp     byte [rsi],0
        jne     .caption
        lea     rsi,[fc_empty_option]
        cmp     eax,FC_SELECT
        je      .caption
        lea     rsi,[fc_submit_label]
        cmp     eax,FC_RESET
        jne     .caption
        lea     rsi,[fc_reset_label]
.caption:
        xor     r15d,r15d
        jmp     .copy
.field:
        lea     rdi,[r12+fc_value]
        mov     ecx,[r12+fc_cursor]
        mov     edx,[r12+fc_width]
        sub     edx,12
        shr     edx,3
        xor     r8d,r8d
        cmp     dword [r12+fc_kind],FC_PASSWORD
        sete    r8b
        call    field_window
        mov     r15d,edx
        mov     [r12+fc_first],ecx
        lea     rsi,[rdi+rcx]
        cmp     dword [r12+fc_length],0
        jne     .visible
        lea     rsi,[r12+fc_label]
.copy:
        xor     r8d,r8d
.visible:
        mov     ecx,[r12+fc_width]
        sub     ecx,12
        shr     ecx,3
        call    copy_field_cells
.color:
        xor     edx,edx
        cmp     byte [r12+fc_disabled],0
        jne     .muted
        cmp     dword [r12+fc_kind],FC_PASSWORD
        ja      .write
        cmp     dword [r12+fc_length],0
        je      .muted
        cmp     r12,[form_focus]
        jne     .write
        cmp     byte [r12+fc_selected],0
        je      .write
        mov     edi,[r12+fc_x]
        add     edi,5
        lea     esi,[r14+3]
        lea     edx,[r15*8]
        canvas_box edi,esi,edx,16,0x266dd3
        mov     edx,0xffffff
        jmp     .write
.muted:
        mov     edx,0x888888
.write:
        mov     edi,[r12+fc_x]
        add     edi,5
        lea     esi,[r14+3]
        canvas_text edi,esi,edx,address_view
        cmp     r12,[form_focus]
        jne     .skip
        cmp     dword [r12+fc_kind],FC_PASSWORD
        ja      .skip
        cmp     byte [r12+fc_selected],0
        jne     .skip
        mov     edi,[r12+fc_x]
        lea     edi,[rdi+r15*8+5]
        lea     esi,[r14+3]
        canvas_box edi,esi,1,16,0x266dd3
.skip:
        add     r12,FC_BYTES
        dec     r13d
        jmp     .next
.done:
        ret
fc_tick db 'x',0
fc_dot db 'o',0
fc_submit_label db 'Submit',0
fc_reset_label db 'Reset',0
fc_empty_option db '-',0

; Fill a rounded rectangle one scanline at a time. Test pixel centres
; against the corner circle with doubled coordinates to avoid fractions.
paint_indicator:
        cmp     dword [r12+fc_fill],0
        jl      .out
        mov     eax,[r12+fc_x]
        cmp     eax,RIGHT_X
        jae     .out
        add     eax,edx
        cmp     eax,RIGHT_X
        ja      .out
        mov     r11d,[r12+fc_height]
        cmp     r11d,edx
        cmova   r11d,edx
        mov     eax,[r12+fc_radius]
        test    eax,eax
        jns     .limit
        neg     eax
        imul    eax,r11d
        shr     eax,8
.limit:
        shr     r11d,1
        cmp     eax,r11d
        cmovb   r11d,eax
        xor     r10d,r10d
.row:
        mov     eax,[r12+fc_height]
        sub     eax,r10d
        dec     eax
        cmp     eax,r10d
        cmova   eax,r10d
        mov     edx,[r12+fc_width]
        mov     edi,[r12+fc_x]
        sub     eax,r11d
        jns     .fill
        lea     eax,[rax*2+1]
        imul    eax,eax
        mov     esi,r11d
        imul    esi,esi
        shl     esi,2
        sub     esi,eax
        lea     ecx,[r11*2-1]
.edge:
        mov     eax,ecx
        imul    eax,eax
        cmp     eax,esi
        jle     .fill
        inc     edi
        sub     edx,2
        sub     ecx,2
        jmp     .edge
.fill:
        lea     esi,[r14+r10]
        mov     r8d,1
        mov     ecx,[r12+fc_fill]
        call    fill_box
        inc     r10d
        cmp     r10d,[r12+fc_height]
        jb      .row
.out:
        ret

form_click:
        lea     r12,[form_slots]
        mov     ecx,[form_count]
        lea     r8d,[rsi-TOP_Y]
        add     r8d,[scroll_y]
.next:
        test    ecx,ecx
        jz      form_label_click
        mov     eax,edi
        sub     eax,[r12+fc_x]
        cmp     eax,[r12+fc_width]
        jae     .skip
        mov     edx,r8d
        sub     edx,[r12+fc_y]
        cmp     edx,[r12+fc_height]
        jb      .found
.skip:
        add     r12,FC_BYTES
        dec     ecx
        jmp     .next
.found:
        call    selection_clear
        mov     dword [focus_link],0
        cmp     byte [r12+fc_disabled],0
        jne     .done
        mov     [form_focus],r12
.activate:
        mov     edx,[r12+fc_kind]
        cmp     edx,FC_SUBMIT
        je      form_submit
        cmp     edx,FC_SELECT
        je      .select
        cmp     edx,FC_RESET
        je      .reset
        cmp     edx,FC_CHECK
        je      .toggle
        cmp     edx,FC_RADIO
        je      .radio
        cmp     edx,FC_PASSWORD
        ja      .done
        mov     byte [r12+fc_selected],0
        lea     edx,[rax-5]
        mov     ecx,[r12+fc_first]
        lea     rdi,[r12+fc_value]
        xor     r8d,r8d
        cmp     dword [r12+fc_kind],FC_PASSWORD
        sete    r8b
        call    field_seek
        mov     [r12+fc_cursor],ecx
.done:
        ret
.toggle:
        xor     byte [r12+fc_checked],1
        jmp     .changed
.select:
        mov     eax,[r12+fc_choice]
        cmp     eax,[r12+fc_options]
        jb      .choose
        xor     eax,eax
.choose:
        inc     eax
        mov     [r12+fc_desired],eax
        jmp     layout_document
.reset:
        lea     rdi,[form_slots]
        mov     ecx,[form_count]
        mov     rdx,[r12+fc_owner]
.clear:
        cmp     [rdi+fc_owner],rdx
        jne     .keep
        push    rcx
        push    rdx
        push    rdi
        mov     rsi,[rdi+fc_tag]
        mov     edx,2
        call    .update
        pop     rdi
        pop     rdx
        pop     rcx
        mov     qword [rdi+fc_tag],0
.keep:
        add     rdi,FC_BYTES
        loop    .clear
        jmp     .restyle
.radio:
        lea     r8,[form_slots]
        mov     r9d,[form_count]
        mov     rdx,[r12+fc_owner]
.group:
        cmp     [r8+fc_owner],rdx
        jne     .advance
        cmp     dword [r8+fc_kind],FC_RADIO
        jne     .advance
        lea     rsi,[r12+fc_name]
        lea     rdi,[r8+fc_name]
.compare:
        lodsb
        scasb
        jne     .advance
        test    al,al
        jnz     .compare
        mov     byte [r8+fc_checked],0
.advance:
        add     r8,FC_BYTES
        dec     r9d
        jnz     .group
        mov     byte [r12+fc_checked],1
.changed:
        ; Synchronize the entire radio group before matching any selectors.
        lea     r13,[form_slots]
        mov     r14d,[form_count]
.sync:
        mov     eax,[r13+fc_kind]
        sub     eax,FC_CHECK
        cmp     eax,1
        ja      .next_control
        mov     rsi,[r13+fc_tag]
        movzx   edx,byte [r13+fc_checked]
        call    .update
.next_control:
        add     r13,FC_BYTES
        dec     r14d
        jnz     .sync
        cmp     dword [sheet_count],0
        je      .done
.restyle:
        mov     byte [sheet_table_ready],0
        jmp     layout_document
.update:
        sub     rsi,[raw]
        mov     rdi,[sheet_tree]
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_checked
        mov     rsp,rbx
        pop     rbx
        ret

form_key:
        mov     r12,[form_focus]
        cmp     dl,1
        je      .blur
        cmp     dl,15
        jne     .kind
        cmp     byte [control_down],0
        jne     browser_key.normal_tab
        jmp     .tab
.kind:
        cmp     dword [r12+fc_kind],FC_PASSWORD
        jbe     .text
        cmp     byte [control_down],0
        jne     browser_key.shortcut
        cmp     dl,0x39
        je      form_click.activate
        cmp     dl,0x1c
        je      form_click.activate
        cmp     dword [r12+fc_kind],FC_SELECT
        jne     .done
        cmp     dl,0x50
        je      form_click.select
        cmp     dl,0x48
        jne     .done
        mov     eax,[r12+fc_choice]
        dec     eax
        jg      .previous
        mov     eax,[r12+fc_options]
.previous:
        mov     [r12+fc_desired],eax
        jmp     layout_document
.text:
        cmp     dl,0x1c
        je      form_submit
        cmp     byte [control_down],0
        je      .edit
        cmp     dl,0x1e
        je      .all
        cmp     dl,0x2f
        je      .edit
        cmp     dl,0x2e
        je      .publish
        cmp     dl,0x2d
        jne     browser_key.shortcut
.publish:
        cmp     dword [r12+fc_kind],FC_PASSWORD
        je      .done
        cmp     byte [r12+fc_selected],0
        je      .done
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[r12+fc_value]
        push    rdx
        mov     edx,[r12+fc_length]
        mov     r10d,CLIPBOARD_TEXT
        syscall
        pop     rdx
        test    rax,rax
        js      .done
        cmp     dl,0x2d
        jne     .done
.clear:
        cmp     byte [r12+fc_readonly],0
        jne     .done
        mov     byte [r12+fc_value],0
        mov     dword [r12+fc_length],0
        mov     dword [r12+fc_cursor],0
        mov     byte [r12+fc_selected],0
        ret
.tab:
        mov     ecx,[form_count]
        imul    eax,ecx,FC_BYTES
        lea     rdi,[form_slots]
        lea     rsi,[rdi+rax]
.cycle:
        cmp     dword [shift_down],0
        jne     .prev
        add     r12,FC_BYTES
        cmp     r12,rsi
        cmovae  r12,rdi
        jmp     .check
.prev:
        cmp     r12,rdi
        cmove   r12,rsi
        sub     r12,FC_BYTES
.check:
        cmp     byte [r12+fc_disabled],0
        jne     .skip
        cmp     dword [r12+fc_width],0
        je      .skip
        cmp     dword [r12+fc_kind],FC_BUTTON
        jne     .focus
.skip:
        loop    .cycle
.blur:
        mov     qword [form_focus],0
        ret
.focus:
        mov     [form_focus],r12
        mov     eax,[r12+fc_y]
        mov     edx,eax
        sub     edx,[scroll_y]
        cmp     edx,VIEW_HEIGHT-22
        jbe     .visible
        sub     eax,20
        call    set_scroll
.visible:
        cmp     dword [r12+fc_kind],FC_PASSWORD
        ja      .done
.all:
        mov     eax,[r12+fc_length]
        mov     [r12+fc_cursor],eax
        test    eax,eax
        setnz   [r12+fc_selected]
.done:
        ret
.edit:
        cmp     byte [r12+fc_readonly],0
        jne     .done
        cmp     dl,0x53
        jne     .start
        cmp     byte [r12+fc_selected],0
        jne     .clear
.start:
        call    swap_form_fields
        lea     rdi,[r12+fc_value]
        mov     r9d,255
        cmp     byte [control_down],0
        je      .type
        call    paste_line
        jmp     swap_form_fields
.type:
        call    webview_edit_key
swap_form_fields:
        mov     ecx,[input_len]
        mov     r8d,[r12+fc_length]
        mov     [input_len],r8d
        mov     [r12+fc_length],ecx
        mov     ecx,[cursor]
        mov     r8d,[r12+fc_cursor]
        mov     [cursor],r8d
        mov     [r12+fc_cursor],ecx
        mov     cl,[select_all]
        mov     r8b,[r12+fc_selected]
        mov     [select_all],r8b
        mov     [r12+fc_selected],cl
        ret

; Hit-test only the rendered text of a label. A hyperlink inside a label
; keeps its own navigation and drag behaviour.
form_label_click:
        lea     r13,[form_labels]
        mov     r14d,[form_label_count]
.next:
        test    r14d,r14d
        jz      selection_start
        mov     r12,[r13+fl_target]
        test    r12,r12
        jnz     .range
        cmp     dword [r13+fl_disclosure],0
        je      .skip
.range:
        mov     ecx,[r13+fl_last]
        cmp     ecx,[total_glyphs]
        cmova   ecx,[total_glyphs]
        mov     eax,[r13+fl_first]
        sub     ecx,eax
        jbe     .skip
        imul    eax,RECORD_SIZE
        add     rax,[records]
        mov     rbx,rax
.glyph:
        cmp     word [rbx+18],0
        jne     .advance
        movzx   edx,word [rbx]
        sub     edx,edi
        neg     edx
        call    glyph_hit_size
        cmp     edx,r8d
        jae     .advance
        lea     edx,[rsi-TOP_Y]
        add     edx,[scroll_y]
        call    glyph_relative_y
        cmp     edx,r9d
        jb      .activate
.advance:
        add     rbx,RECORD_SIZE
        dec     ecx
        jnz     .glyph
.skip:
        add     r13,FL_BYTES
        dec     r14d
        jmp     .next
.activate:
        mov     eax,[r13+fl_disclosure]
        test    eax,eax
        jnz     toggle_disclosure
        cmp     byte [r12+fc_disabled],0
        jne     selection_start
        call    selection_clear
        mov     dword [focus_link],0
        cmp     dword [r12+fc_kind],FC_PASSWORD
        jbe     form_key.focus
        mov     [form_focus],r12
        jmp     form_click.activate

toggle_disclosure:
        call    disclosure_toggle_key
        mov     qword [form_focus],0
        mov     dword [focus_link],0
        call    layout_document
        mov     eax,[scroll_y]
        jmp     set_scroll

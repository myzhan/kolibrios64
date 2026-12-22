form_click:
        call    find_page_link
        test    r13d,r13d
        jg      toggle_disclosure
        test    r12,r12
        jz      selection_start
        cmp     byte [r12+fc_disabled],0
        jne     .done
        call    selection_clear
        mov     dword [focus_link],0
        test    r13d,r13d
        jz      .direct
        cmp     dword [r12+fc_kind],FC_PASSWORD
        jbe     form_key.focus
.direct:
        mov     eax,edi
        sub     eax,[r12+fc_x]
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
        xor     ecx,ecx
        call    radio_group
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

; ECX is the direction for navigation or zero for activation.
radio_group:
        mov     rdi,r12
        lea     rsi,[form_slots]
        mov     edx,[form_count]
        jmp     form_radio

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
        cmp     dword [r12+fc_kind],FC_RADIO
        jne     .select
        mov     ecx,-1
        cmp     dl,0x4b
        je      .radio
        cmp     dl,0x48
        je      .radio
        mov     ecx,1
        cmp     dl,0x4d
        je      .radio
        cmp     dl,0x50
        jne     .done
.radio:
        call    radio_group
        cmp     rax,r12
        je      .done
        mov     r12,rax
        call    .focus
        jmp     form_click.radio
.select:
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
        mov     ecx,[page_view_h]
        sub     ecx,[r12+fc_height]
        jb      .scroll
        cmp     edx,ecx
        jbe     .visible
.scroll:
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

toggle_disclosure:
        mov     eax,r13d
        call    disclosure_toggle_key
        mov     qword [form_focus],0
        mov     dword [focus_link],0
        call    layout_document
        mov     eax,[scroll_y]
        jmp     set_scroll

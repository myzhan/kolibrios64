; A match is a span of consecutive glyphs on one rendered line. Store
; pointers for navigation, and mark all hits in the unused high style byte.
find_reset:
        mov     byte [find_feedback],0
        mov     dword [find_len],0
        mov     dword [find_cursor],0
        mov     byte [find_selected],0
        mov     byte [find_text],0
        mov     dword [find_size],0
        mov     dword [find_at],0
        mov     dword [find_count],0
        mov     qword [find_current],0
        mov     qword [find_end],0
        ret

find_prompt:
        mov     qword [form_focus],0
        call    selection_clear
        mov     dword [focus_link],0
        mov     byte [editing],2
        call    find_reset
        jmp     find_rebuild

find_close:
        mov     byte [editing],0
        lea     rax,[ready_text]
        mov     [message],rax
        call    find_reset
        jmp     find_rebuild

find_all:
        mov     byte [find_feedback],0
        mov     byte [find_selected],1
        mov     eax,[find_len]
        mov     [find_cursor],eax
        ret

find_publish:
        cmp     byte [find_selected],0
        je      .done
        cmp     dword [find_len],0
        je      .done
        push    rdx
        mov     edx,[find_len]
        lea     rsi,[find_text]
        mov     edi,SYSTEM_CLIP_PUSH
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdx
        test    rax,rax
        js      .done
        cmp     dl,0x2d
        je      find_prompt
.done:
        ret

find_edit:
        ; Temporarily lend the shared line editor this field's state.
        call    swap_find_fields
        lea     rdi,[find_text]
        mov     r9d,63
        cmp     byte [control_down],0
        je      .type
        cmp     dl,0x2f
        jne     .restore
        call    paste_line
        jmp     .restore
.type:
        cmp     dl,0x53
        jne     .key
        cmp     byte [select_all],0
        je      .key
        mov     eax,8
        xor     edx,edx
.key:
        call    webview_edit_key
.restore:
        call    swap_find_fields
        jmp     find_update

swap_find_fields:
        mov     ecx,[input_len]
        mov     r8d,[find_len]
        mov     [input_len],r8d
        mov     [find_len],ecx
        mov     ecx,[cursor]
        mov     r8d,[find_cursor]
        mov     [cursor],r8d
        mov     [find_cursor],ecx
        mov     cl,[select_all]
        mov     r8b,[find_selected]
        mov     [select_all],r8b
        mov     [find_selected],cl
        ret

find_next:
        cmp     dword [find_len],0
        je      find_prompt
        cmp     dword [find_count],0
        je      find_missing
        cmp     dword [shift_down],0
        jne     find_backward
find_forward:
        inc     dword [find_at]
        jmp     find_show
find_backward:
        mov     eax,[find_at]
        test    eax,eax
        cmovz   eax,[find_count]
        dec     eax
        mov     [find_at],eax
find_show:
        call    selection_clear
        mov     dword [focus_link],0
        mov     byte [find_feedback],1
        lea     rax,[match_text]
        mov     [message],rax
        call    find_select
        jmp     find_scroll
find_missing:
        mov     byte [find_feedback],1
        lea     rax,[no_match]
        mov     [message],rax
        ret
find_scroll:
        mov     rax,[find_current]
        test    rax,rax
        jz      .done
        mov     eax,[rax+4]
        mov     edx,eax
        sub     edx,[scroll_y]
        cmp     edx,VIEW_HEIGHT-40
        jbe     .done
        sub     eax,40
        jmp     set_scroll
.done:
        ret

find_click:
        cmp     edi,ENCODING_X
        jb      .position
        cmp     edi,ENCODING_X+80
        jae     find_close
        cmp     dword [find_count],0
        je      .done
        cmp     edi,ENCODING_X+40
        jb      find_backward
        jmp     find_forward
.position:
        mov     byte [find_feedback],0
        lea     edx,[rdi-6]
        xor     ecx,ecx
        xor     r8d,r8d
        lea     rdi,[find_text]
        call    field_seek
        mov     [find_cursor],ecx
        mov     byte [find_selected],0
.done:
        ret

paint_find_bar:
        cmp     byte [find_feedback],0
        je      .input
        lea     rcx,[match_text]
        cmp     dword [find_count],0
        lea     rax,[no_match]
        cmove   rcx,rax
        mov     edi,6
        mov     esi,BOTTOM_Y+1
        mov     edx,0x404040
        call    draw_text
        jmp     .counter
.input:
        lea     rdi,[find_text]
        mov     ecx,[find_len]
        xor     r8d,r8d
        mov     edx,63
        call    field_window
        shl     edx,3
        jz      .plain
        cmp     byte [find_selected],0
        je      .plain
        canvas_box 6,BOTTOM_Y+1,edx,16,0x266dd3
        canvas_text 6,BOTTOM_Y+1,0xffffff,find_text
        jmp     .counter
.plain:
        canvas_text 6,BOTTOM_Y+1,0x404040,find_text
        lea     rdi,[find_text]
        mov     ecx,[find_cursor]
        xor     r8d,r8d
        mov     edx,63
        call    field_window
        lea     edi,[rdx*8+6]
        canvas_box edi,BOTTOM_Y+1,1,16,0x266dd3
.counter:
        lea     rdi,[find_counter]
        xor     eax,eax
        cmp     dword [find_count],0
        je      .index
        mov     eax,[find_at]
        inc     eax
.index:
        call    format_decimal
        mov     byte [rdi-1],'/'
        mov     eax,[find_count]
        call    format_decimal
        canvas_text 538,BOTTOM_Y+1,0x404040,find_counter
        canvas_text ENCODING_X+4,BOTTOM_Y+1,0x265790,find_controls
        ret
find_controls db 'Prev Next  X',0

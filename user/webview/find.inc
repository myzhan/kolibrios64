; Visibility is independent of keyboard focus. The bar remains on screen
; while the page, a form field or the address box has the caret.
find_reset:
        mov     dword [page_view_h],VIEW_HEIGHT
        mov     dword [page_bottom],BOTTOM_Y
        mov     byte [find_visible],0
        mov     dword [find_first],0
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
        mov     byte [find_visible],1
        mov     dword [page_bottom],FIND_TOP
        mov     dword [page_view_h],FIND_TOP-TOP_Y
        ret

find_close:
        mov     byte [editing],0
        lea     rax,[ready_text]
        mov     [message],rax
        call    find_reset
        call    find_rebuild
        mov     eax,[scroll_y]
        jmp     set_scroll

find_all:
        mov     byte [find_selected],1
        mov     eax,[find_len]
        mov     [find_cursor],eax
        ret

find_publish:
        cmp     byte [find_selected],0
        je      .done
        cmp     dword [find_len],0
        je      .done
        call    swap_find_fields
        push    rdx
        call    box_range
        lea     rsi,[find_text]
        add     rsi,rcx
        sub     edx,ecx
        mov     edi,SYSTEM_CLIP_PUSH
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdx
        test    rax,rax
        js      swap_find_fields
        cmp     dl,0x2d
        jne     swap_find_fields
        call    box_erase
        jmp     find_restore
.done:
        ret

find_edit:
        call    swap_find_fields
        cmp     byte [control_down],0
        je      .type
        call    box_target
        call    box_insert
        jmp     find_restore
.type:
        ; Moving or extending the caret does not restart the search.
        cmp     dl,0x47
        je      .move
        cmp     dl,0x4f
        je      .move
        cmp     dl,0x4b
        je      .move
        cmp     dl,0x4d
        jne     .change
.move:
        call    box_key
        jmp     swap_find_fields
.change:
        call    box_key
find_restore:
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
        mov     ecx,[address_anchor]
        mov     r8d,[find_anchor]
        mov     [address_anchor],r8d
        mov     [find_anchor],ecx
        mov     cl,[select_all]
        mov     r8b,[find_selected]
        mov     [select_all],r8b
        mov     [find_selected],cl
        ret

find_next:
        cmp     byte [find_visible],0
        je      find_prompt
        cmp     dword [find_count],0
        je      find_prompt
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
        call    find_select
find_scroll:
        mov     rax,[find_current]
        test    rax,rax
        jz      .done
        mov     eax,[rax+4]
        mov     edx,eax
        sub     edx,[scroll_y]
        cmp     edx,FIND_TOP-TOP_Y-40
        jbe     .done
        sub     eax,40
        jmp     set_scroll
.done:
        ret

find_click:
        lea     eax,[rsi-FIND_TOP-4]
        cmp     eax,20
        jae     .done
        lea     eax,[rdi-6]
        cmp     eax,17
        jb      find_close
        lea     eax,[rdi-FIND_BOX_X]
        cmp     eax,FIND_BOX_W
        jb      .position
        cmp     dword [find_count],0
        je      .done
        lea     eax,[rdi-FIND_PREV_X]
        cmp     eax,20
        jb      .previous
        lea     eax,[rdi-FIND_NEXT_X]
        cmp     eax,20
        jae     .done
        mov     byte [editing],2
        jmp     find_forward
.previous:
        mov     byte [editing],2
        jmp     find_backward
.position:
        mov     byte [editing],2
        mov     [drag_x],edi
        mov     byte [drag_kind],DRAG_BOX
        call    swap_find_fields
        call    box_press
        jmp     swap_find_fields
.done:
        ret

paint_find_bar:
        canvas_box 0,FIND_TOP,CLIENT_W,27,0xeaeaea
        canvas_box 0,FIND_TOP,CLIENT_W,1,0x888888
        canvas_text 10,FIND_TEXT_Y,0x404040,find_x
        canvas_text 32,FIND_TEXT_Y,0x222222,find_label
        canvas_box FIND_BOX_X,FIND_TOP+4,FIND_BOX_W,20,0x94aece
        canvas_box FIND_BOX_X+1,FIND_TOP+5,FIND_BOX_W-2,18,0xffffff
        lea     rdi,[find_text]
        mov     ecx,[find_cursor]
        xor     r8d,r8d
        mov     edx,FIND_CELLS
        call    field_window
        mov     [find_first],ecx
        mov     [find_column],edx
        lea     rsi,[rdi+rcx]
        mov     ecx,FIND_CELLS
        call    copy_address_cells
        canvas_text FIND_TEXT_X,FIND_TEXT_Y,0,address_view
        cmp     byte [editing],2
        jne     .buttons
        cmp     byte [find_selected],0
        je      .caret
        call    swap_find_fields
        call    paint_box_selection
        call    swap_find_fields
        jmp     .buttons
.caret:
        mov     edx,[find_column]
        lea     edi,[rdx*8+FIND_TEXT_X]
        canvas_box edi,FIND_TEXT_Y,1,16,0x266dd3
.buttons:
        canvas_box FIND_PREV_X,FIND_TOP+4,20,20,0x888888
        canvas_box FIND_PREV_X,FIND_TOP+4,19,19,0xffffff
        canvas_box FIND_PREV_X+1,FIND_TOP+5,18,18,0xddd7cf
        canvas_text FIND_PREV_X+6,FIND_TEXT_Y,0,find_previous_text
        canvas_box FIND_NEXT_X,FIND_TOP+4,20,20,0x888888
        canvas_box FIND_NEXT_X,FIND_TOP+4,19,19,0xffffff
        canvas_box FIND_NEXT_X+1,FIND_TOP+5,18,18,0xddd7cf
        canvas_text FIND_NEXT_X+6,FIND_TEXT_Y,0,find_next_text
        cmp     dword [find_count],0
        jne     .counter
        cmp     dword [find_len],0
        je      .done
        canvas_text FIND_NEXT_X+30,FIND_TEXT_Y,0x222222,find_nothing
        ret
.counter:
        lea     rdi,[find_counter]
        mov     eax,[find_at]
        inc     eax
        call    format_decimal
        dec     rdi
        mov     eax,' / '
        stosd
        dec     rdi
        mov     eax,[find_count]
        call    format_decimal
        canvas_text FIND_NEXT_X+30,FIND_TEXT_Y,0x222222,find_counter
.done:
        ret
find_label db 'Find:',0
find_x db 'x',0
find_previous_text db '<',0
find_next_text db '>',0
find_nothing db 'not found',0

; Shared by the URL and find boxes. swap_find_fields lends the find box
; the same length, cursor, anchor and selection state while editing.
; Box_lib EditBox's shift/pos pair, as UTF-8 byte offsets. Keep the
; shared editor's 0 (caret) and 1 (all) states, using 2 for a range.
BOX_RANGE = 2

; Return the selected half-open byte range in ECX, EDX.
box_range:
        xor     ecx,ecx
        mov     edx,[input_len]
        cmp     byte [select_all],BOX_RANGE
        jne     .done
        mov     ecx,[address_anchor]
        mov     edx,[cursor]
        cmp     ecx,edx
        jbe     .done
        xchg    ecx,edx
.done:
        ret

box_begin:
        cmp     byte [select_all],BOX_RANGE
        je      .done
        mov     ecx,[cursor]
        cmp     byte [select_all],0
        je      .anchor
        xor     ecx,ecx
.anchor:
        mov     [address_anchor],ecx
.done:
        ret

box_extend:
        mov     byte [select_all],0
        mov     ecx,[cursor]
        cmp     ecx,[address_anchor]
        je      .done
        mov     byte [select_all],BOX_RANGE
.done:
        ret

address_click:
        mov     [drag_x],edi
        mov     byte [drag_kind],DRAG_BOX
        cmp     byte [editing],1
        je      box_press
        ; A click on an unfocused address selects it all. If the user
        ; moves while holding the button, start the range at the press.
        call    address_seek
        mov     [address_anchor],ecx
        call    address_focus
        mov     byte [drag_kind],DRAG_BOX
        ret
box_press:
        call    box_begin
        call    box_seek
        mov     [cursor],ecx
        cmp     dword [shift_down],0
        jne     box_extend
        mov     [address_anchor],ecx
        jmp     box_extend

box_seek:
        cmp     byte [editing],2
        jne     address_seek
        mov     edx,[drag_x]
        sub     edx,FIND_TEXT_X
        mov     ecx,[find_first]
        lea     rdi,[find_text]
        xor     r8d,r8d
        jmp     field_seek

address_seek:
        mov     edx,[drag_x]
        sub     edx,123
        mov     ecx,[first_col]
        lea     rdi,[address]
        xor     r8d,r8d
        jmp     field_seek

box_drag:
        cmp     eax,-1
        je      .lost
        test    dl,1
        jnz     .move
        mov     byte [drag_kind],0
.move:
        movzx   eax,ax
        cmp     eax,[drag_x]
        jne     .seek
        cmp     byte [drag_kind],0
        je      .lost
        stc
        ret
.seek:
        mov     [drag_x],eax
        call    box_seek
        cmp     byte [editing],2
        jne     .address
        mov     [find_cursor],ecx
        call    swap_find_fields
        call    box_extend
        call    swap_find_fields
        clc
        ret
.address:
        mov     [cursor],ecx
        call    box_extend
        clc
        ret
.lost:
        mov     byte [drag_kind],0
        clc
        ret

box_target:
        lea     rdi,[address]
        mov     r9d,URL_MAX
        cmp     byte [editing],2
        jne     .done
        lea     rdi,[find_text]
        mov     r9d,126
.done:
        ret

box_key:
        call    box_target
        cmp     dl,0x47
        je      .nav
        cmp     dl,0x4f
        je      .nav
        cmp     dl,0x4b
        je      .nav
        cmp     dl,0x4d
        je      .nav
        cmp     byte [select_all],0
        je      webview_edit_key
        cmp     dl,0x53
        je      box_erase
        cmp     eax,8
        je      box_erase
        cmp     eax,32
        jae     box_insert
        ret
.nav:
        cmp     dword [shift_down],0
        je      webview_edit_key
        call    box_begin
        call    webview_edit_key
        jmp     box_extend

box_erase:
        call    box_range
        mov     [cursor],ecx
        sub     [input_len],edx
        add     [input_len],ecx
        call    box_target
        lea     rsi,[rdi+rdx]
        add     rdi,rcx
        mov     ecx,[input_len]
        sub     ecx,[cursor]
        inc     ecx
        rep     movsb
        mov     byte [select_all],0
        ret

; Validate the replacement in a temporary field before touching a range.
; A rejected clipboard or a scalar too wide for the space keeps both ends.
box_insert:
        cmp     byte [select_all],BOX_RANGE
        je      .replace
        cmp     byte [control_down],0
        jne     paste_line
        jmp     webview_edit_key
.replace:
        push    rdx
        call    box_range
        sub     r9d,[input_len]
        add     r9d,edx
        sub     r9d,ecx
        pop     rdx
        xor     ecx,ecx
        xchg    ecx,[input_len]
        push    rcx
        xor     ecx,ecx
        xchg    ecx,[cursor]
        push    rcx
        mov     byte [select_all],0
        lea     rdi,[box_replace]
        mov     byte [rdi],0
        cmp     byte [control_down],0
        jne     .paste
        call    webview_edit_key
        jmp     .restore
.paste:
        call    paste_line
.restore:
        pop     rcx
        mov     [cursor],ecx
        pop     rcx
        xchg    ecx,[input_len]
        mov     byte [select_all],BOX_RANGE
        test    ecx,ecx
        jz      .done
        push    rcx
        lea     rdi,[paste_buffer]
        lea     rsi,[box_replace]
        rep     movsb
        call    box_erase
        pop     rcx
        call    box_target
        jmp     line_insert_bytes
.done:
        ret

; Recolor only the selected cells of the already rendered visible slice.
; Use field_width for both endpoints so a CJK glyph stays in one piece.
paint_box_selection:
        call    box_range
        mov     r10d,ecx
        mov     r11d,edx
        call    box_target
        mov     ecx,[first_col]
        cmp     byte [editing],2
        jne     .visible
        mov     ecx,[find_first]
.visible:
        xor     r8d,r8d
        xor     r9d,r9d
        call    .measure
        mov     esi,r9d
        mov     r10d,r11d
        call    .measure
        sub     r9d,esi
        jbe     .done
        shl     r9d,3
        lea     rdi,[frame + (13*CLIENT_W+123)*4]
        mov     r10d,18
        mov     r11d,0xffffff
        cmp     byte [editing],2
        jne     .paint
        lea     rdi,[frame + (FIND_TEXT_Y*CLIENT_W+FIND_TEXT_X)*4]
        mov     r10d,16
.paint:
        shl     esi,5
        add     rdi,rsi
        mov     esi,r10d
        mov     edx,0xffffff
.row:
        xor     ecx,ecx
.pixel:
        mov     eax,0x266dd3
        cmp     [rdi+rcx*4],r11d
        cmovne  eax,edx
        mov     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,r9d
        jb      .pixel
        add     rdi,CLIENT_W*4
        dec     esi
        jnz     .row
.done:
        ret
.measure:
        cmp     ecx,r10d
        jae     .done
        call    field_width
        add     eax,r9d
        cmp     byte [editing],2
        jne     .address_limit
        cmp     eax,FIND_CELLS
        jmp     .limit
.address_limit:
        cmp     eax,66
.limit:
        ja      .done
        mov     r9d,eax
        call    line_next
        jmp     .measure

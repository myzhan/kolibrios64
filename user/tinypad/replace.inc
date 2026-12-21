; tp-dialog.asm finddlg_handler and btn.bot.find. Both fields retain
; their caret, selection and horizontal offset while Tab changes focus.
REPLACE_BUTTON_X = 490
CANCEL_BUTTON_X = 568
REPLACE_X = 68
REPLACE_COLS = (REPLACE_BUTTON_X - REPLACE_X - 4) / 8

replace_open:
        mov     byte [prompt], PROMPT_REPLACE_FIND
        mov     byte [replace_repeat], 0
        mov     qword [replace_status], 0
        mov     ecx, [replace_length]
        mov     [other_length], ecx
        mov     [other_pos], ecx
        mov     dword [other_anchor], 0
        mov     dword [other_left], 0
        lea     rdi, [other_path]
        lea     rsi, [replace_text]
        rep     movsb
        mov     byte [rdi], 0
        jmp     prompt_reset

replace_switch:
        xor     byte [prompt], PROMPT_REPLACE_FIND xor PROMPT_REPLACE_TEXT
        mov     qword [replace_status], 0
        lea     rsi, [input_path]
        lea     rdi, [other_path]
        mov     ecx, (PATH_CAPACITY + 1) / 8
        assert (PATH_CAPACITY + 1) mod 8 = 0
.text:
        mov     rax, [rsi]
        mov     rdx, [rdi]
        mov     [rdi], rax
        mov     [rsi], rdx
        add     rsi, 8
        add     rdi, 8
        loop    .text
        lea     rsi, [path_length]
        lea     rdi, [other_length]
        mov     ecx, 4
        assert prompt_left - path_length = 12
        assert other_left - other_length = 12
.state:
        mov     eax, [rsi]
        mov     edx, [rdi]
        mov     [rdi], eax
        mov     [rsi], edx
        add     rsi, 4
        add     rdi, 4
        loop    .state
        ret

; EDI client X, ECX client Y. Keep the cursor within visible cells.
replace_click:
        mov     eax, PROMPT_REPLACE_FIND
        cmp     ecx, 294
        jb      .focus
        mov     eax, PROMPT_REPLACE_TEXT
.focus:
        cmp     al, [prompt]
        je      .seek
        push    rdi
        call    replace_switch
        pop     rdi
.seek:
        sub     edi, REPLACE_X - 4
        js      .start
        shr     edi, 3
        add     edi, [prompt_left]
        cmp     edi, [path_length]
        cmova   edi, [path_length]
        jmp     .position
.start:
        xor     edi, edi
.position:
        mov     [prompt_pos], edi
        test    dword [modifiers], SHIFT_MASK
        jnz     .done
        mov     [prompt_anchor], edi
.done:
        ret

; The replacement field is active. Keep its CP866 bytes for the next
; invocation, even when the current document uses another encoding.
replace_next:
        mov     ecx, [other_length]
        test    ecx, ecx
        jz      .need_query
        mov     [search_length], ecx
        lea     rsi, [other_path]
        lea     rdi, [search_text]
        rep     movsb
        call    search_document
        jc      .missing
        push    rax
        lea     rsi, [input_path]
        lea     rdi, [candidate]
        mov     ecx, [path_length]
        rep     movsb
        lea     rsi, [candidate]
        lea     rdi, [edit_tail]
        mov     eax, [path_length]
        mov     r10d, eax
        mov     r9d, CLIP_CP866
        movzx   r8d, byte [doc_codec]
        call    clipboard_convert
        pop     rcx
        jc      .invalid
        mov     edx, [search_length]
        add     edx, ecx
        lea     rsi, [candidate]
        mov     edi, eax
        call    replace_range
        jc      .full
        mov     ecx, [path_length]
        mov     [replace_length], ecx
        lea     rdi, [replace_text]
        lea     rsi, [input_path]
        rep     movsb
        mov     byte [replace_repeat], 1
        lea     rax, [replace_again]
        jmp     .status
.need_query:
        call    replace_switch
        lea     rax, [replace_empty]
        jmp     .status
.invalid:
        lea     rax, [replace_invalid]
        jmp     .status
.full:
        lea     rax, [replace_full]
        jmp     .status
.missing:
        lea     rax, [replace_missing]
.status:
        mov     [replace_status], rax
        ret

paint_replace:
        canvas_text 12, 275, COLOR_TITLE, replace_find_label
        canvas_text 12, 298, COLOR_TITLE, replace_text_label
        canvas_box REPLACE_BUTTON_X, 295, 74, 22, COLOR_SELECTED
        canvas_box CANCEL_BUTTON_X, 295, 68, 22, COLOR_PANEL
        canvas_text REPLACE_BUTTON_X+9, 298, COLOR_TEXT, replace_action
        canvas_text CANCEL_BUTTON_X+10, 298, COLOR_TEXT, replace_cancel
        lea     rcx, [replace_help]
        mov     rax, [replace_status]
        test    rax, rax
        cmovnz  rcx, rax
        mov     edi, REPLACE_BUTTON_X
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
        mov     r12d, REPLACE_X
        mov     r14d, REPLACE_COLS
        mov     esi, 298
        mov     r13d, 275
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        je      .other
        xchg    esi, r13d
.other:
        mov     edi, r12d
        mov     edx, COLOR_MUTED
        mov     eax, [other_left]
        lea     rcx, [other_path]
        add     rcx, rax
        mov     r8d, [other_length]
        sub     r8d, eax
        call    draw_field_text
        call    paint_active_field
        jmp     present_canvas

replace_find_label db 'Find', 0
replace_text_label db 'With', 0
replace_action     db 'Replace', 0
replace_cancel     db 'Cancel', 0
replace_again      db 'Enter for next', 0
replace_empty      db 'Enter find text', 0
replace_invalid    db 'Invalid encoding', 0
replace_full       db '64 KiB limit', 0
replace_missing    db 'Text not found', 0
replace_help       db 'Tab switch fields', 0

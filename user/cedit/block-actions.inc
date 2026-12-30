; Input behavior follows CEdit.ob07 KeyDown and Text.ob07 input.
; Shift+Backspace only acts on a selection. Shift+Tab also acts on a line.
block_backspace:
        test    byte [mods], 3
        jz      erase_back
        mov     ecx, [rbp+t_anchor]
        cmp     ecx, [rbp+t_pos]
        je      ignore_key
block_outdent:
        mov     r8d, 2
        jmp     change_lines
block_indent:
        mov     r8d, 1
        jmp     change_lines
block_up:
        mov     r8d, 3
        jmp     change_lines
block_down:
        mov     r8d, 4

; System V leaf writes the replacement to scratch and the resulting
; positions to block_cursor..block_end. Commit nothing on overflow.
change_lines:
        mov     eax, [rbp+t_pos]
        mov     [block_cursor], rax
        mov     eax, [rbp+t_anchor]
        mov     [block_anchor], rax
        movsxd  rax, dword [rbp+t_bookmark]
        mov     [block_mark], rax
        mov     rdi, [rbp+t_buf]
        mov     rsi, [scratch]
        mov     edx, [rbp+t_len]
        mov     ecx, DOC_CAP
        lea     r9, [block_cursor]
        mov     rax, rsp
        and     rsp, -16
        sub     rsp, 16
        mov     [rsp], rax
        call    cedit_edit_block
        mov     rsp, [rsp]
        cmp     eax, -1
        je      ignore_key
        cmp     eax, -2
        je      replace_range.full
        cmp     eax, -3
        je      .selection
        mov     ecx, eax
        mov     eax, dword [block_first]
        mov     edx, dword [block_end]
        mov     rsi, [scratch]
        call    replace_range
        ; Record the adjusted selection and bookmark for Ctrl+Y.
        mov     eax, [rbp+t_undo]
        add     rax, [rbp+t_history]
        mov     edx, [rax-4]
        sub     rax, rdx
        mov     edx, dword [block_cursor]
        mov     [rax+24], edx
        mov     edx, dword [block_anchor]
        mov     [rax+28], edx
        mov     edx, dword [block_mark]
        mov     [rax+36], edx
        mov     [rbp+t_bookmark], edx
.selection:
        mov     eax, dword [block_cursor]
        mov     [rbp+t_pos], eax
        mov     eax, dword [block_anchor]
        mov     [rbp+t_anchor], eax
        mov     dword [goal_col], -1
        ret

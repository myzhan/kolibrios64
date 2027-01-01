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
; positions to block_cursor..block_mode. Commit nothing on overflow.
change_lines:
        mov     eax, [rbp+t_pos]
        mov     [block_cursor], rax
        mov     eax, [rbp+t_anchor]
        mov     [block_anchor], rax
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
        mov     r8,rax
        mov     rcx,[scratch]
        lea     rdx,[block_cursor]
        mov     esi,19
        jmp     replace_range.commit

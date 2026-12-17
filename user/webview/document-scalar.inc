emit_document_scalar:
        cmp     eax, 32
        ja      .word
        test    dword [style], STYLE_PRE
        jz      .space
        cmp     al,13
        jne     .lf
        mov     rsi,[html_cursor]
        cmp     rsi,[html_end]
        jae     .newline
        cmp     byte [rsi],10
        jne     .newline
        inc     qword [html_cursor]
        jmp     .newline
.lf:
        cmp     al, 10
        je      .newline
        cmp     al, 9
        jne     .pre_space
        jmp     emit_tab_spaces
.pre_space:
        cmp     al, 32
        jne     .done
        jmp     emit_character
.newline:
        jmp     newline
.space:
        cmp     byte [need_space],0
        jne     .done
        mov     byte [need_space],2
        mov     rax,qword [style]
        mov     qword [pending_space_style],rax
        mov     rax,qword [style+8]
        mov     qword [pending_space_style+8],rax
        ret
.word:
        cmp     byte [need_space], 0
        je      .write
        push    rax
        call    emit_pending_space
        pop     rax
.write:
        jmp     emit_character
.done:
        ret

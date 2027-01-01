; RBP active tab, EAX..EDX replacement extent, RSI input and ECX byte length.
; Callers pass stable input outside the edited document.
if defined TEXTEDIT
replace_range:
        mov     r12d, eax
        mov     r13d, edx
        mov     r14, rsi
        mov     r15d, ecx
        mov     ebx, [rbp+t_len]
        sub     ebx, edx
        lea     eax, [rbx+r12]
        add     eax, r15d
        cmp     eax, DOC_CAP
        ja      .full
        cmp     r12d, r13d
        jne     .change
        test    r15d, r15d
        jz      .out
.change:
        call    record_edit
.raw:
        mov     r8, [rbp+t_buf]
        lea     rsi, [r8+r13]
        lea     rdi, [r8+r12]
        add     rdi, r15
        mov     ecx, ebx
        cmp     rdi, rsi
        jbe     .forward
        lea     rdi, [rdi+rcx-1]
        lea     rsi, [rsi+rcx-1]
        std
.forward:
        rep movsb
        cld
        lea     rdi, [r8+r12]
        mov     rsi, r14
        mov     ecx, r15d
        rep movsb
        lea     eax, [r12+r15]
        mov     [rbp+t_pos], eax
        mov     [rbp+t_anchor], eax
        add     eax, ebx
        mov     [rbp+t_len], eax
        mov     byte [rbp+t_dirty], 1
        mov     dword [goal_col], -1
        mov     qword [status], 0
        mov     ecx, [rbp+t_bookmark]
        cmp     ecx, r12d
        jl      .index
        sub     ecx, r13d
        jns     .shift
        xor     ecx, ecx
.shift:
        add     ecx, [rbp+t_pos]
        mov     [rbp+t_bookmark], ecx
.index:
        jmp     index_document
.full:
        lea     rax, [full_text]
        mov     [status], rax
.out:
        ret

end if
edit_key:
if defined TEXTEDIT
        cmp     dl,0x3b
        je      te_keywords
        cmp     dl,0x3f
        je      te_reload
end if
        test    byte [mods], 12
        jnz     control_key
        cmp     dl, 1
if ~ defined TEXTEDIT
        jne     .not_escape
        cmp     byte [search_hidden],0
        je      close_current
        mov     byte [search_hidden],0
        mov     qword [status],0
        ret
.not_escape:
else
        je      close_current
end if
        cmp     dl, 0x3c
        je      goto_bookmark
        cmp     dl, 0x3d
        je      find_command
        cmp     dl, 0x43
        je      program_prompt
        cmp     dl, 0x44
        je      open_menu
        cmp     dl, 0x47
        je      move_home
        cmp     dl, 0x4f
        je      move_end
        cmp     dl, 0x4b
        je      move_left
        cmp     dl, 0x4d
        je      move_right
        cmp     dl, 0x48
        je      move_up
        cmp     dl, 0x50
        je      move_down
        cmp     dl, 0x49
        je      page_up
        cmp     dl, 0x51
        je      page_down
if ~ defined TEXTEDIT
        cmp     dl, 0x0e
        je      block_backspace
else
        cmp     dl, 0x0e
        je      erase_back
end if
        cmp     dl, 0x53
        je      erase_forward
        cmp     dl, 0x1c
        je      enter_newline
        cmp     dl, 0x0f
        jne     .printable
if ~ defined TEXTEDIT
        test    byte [mods], 3
        jnz     block_outdent
        mov     ecx, [rbp+t_anchor]
        cmp     ecx, [rbp+t_pos]
        jne     block_indent
end if
        mov     al, 9
        jmp     insert_char
.printable:
if ~ defined TEXTEDIT
        cmp     eax,128
        jae     insert_unicode
end if
        cmp     al, ' '
        jb      ignore_key
        cmp     al, 127
        je      ignore_key
insert_char:
        mov     [key_input], al
        mov     ecx, 1
if defined TEXTEDIT
insert_input:
        lea     rsi, [key_input]
insert_text:
        call    select_span
        jmp     replace_range
else
; Only typed characters can close a bracket. Paste supplies the entire
; validated span unchanged, even if it contains one opening character.
insert_input:
        movzx   r8d,byte [auto_brackets]
        lea     rdx,[key_input]
        jmp     document_input
insert_text:
        xor     r8d,r8d
        mov     rdx,rsi
document_input:
        mov     esi,20
        jmp     replace_range.commit
end if
ignore_key:
        ret
if defined TEXTEDIT
enter_newline:
        mov     byte [key_input], 10
        mov     ecx, 1
        cmp     byte [autoindent], 0
        je      insert_input
        mov     eax, [row]
        call    line_start
        mov     rsi, [rbp+t_buf]
        mov     ecx, 1
        lea     rdi, [key_input+1]
.next:
        cmp     eax, [rbp+t_pos]
        jae     insert_input
        cmp     ecx, 127
        jae     insert_input
        mov     dl, [rsi+rax]
        cmp     dl, ' '
        je      .space
        cmp     dl, 9
        jne     insert_input
.space:
        mov     [rdi], dl
        inc     rdi
        inc     eax
        inc     ecx
        jmp     .next

end if
control_key:
if ~ defined TEXTEDIT
        cmp     dl, 0x49
        je      page_up
        cmp     dl, 0x51
        je      page_down
        cmp     dl, 0x48
        je      block_up
        cmp     dl, 0x50
        je      block_down
end if
        cmp     dl, 0x1e               ; A
        je      select_all
        cmp     dl, 0x2e               ; C
        je      copy_selection
        cmp     dl, 0x2d               ; X
        je      cut_selection
        cmp     dl, 0x2f               ; V
        je      paste_selection
        cmp     dl, 0x2c               ; Z
        je      undo_edit
        cmp     dl, 0x15               ; Y
        je      redo_edit
        cmp     dl, 0x18               ; O
        je      open_document
        cmp     dl, 0x1f               ; S
        je      save_current
        cmp     dl, 0x31               ; N
        je      new_tab
        cmp     dl, 0x14               ; T
        je      new_tab
        cmp     dl, 0x11               ; W
        je      close_current
        cmp     dl, 0x0f
        je      next_tab
        cmp     dl, 0x21               ; F
        je      find_prompt
        cmp     dl, 0x23               ; H
        je      replace_prompt
        cmp     dl, 0x22               ; G
        je      goto_prompt
        cmp     dl, 0x20               ; D
        je      duplicate_line
        cmp     dl, 0x12               ; E
        je      select_word
        cmp     dl, 0x16               ; U
        je      upper_selection
        cmp     dl, 0x26               ; L
        je      lower_selection
        cmp     dl, 0x3c
        je      toggle_bookmark
        cmp     dl, 0x53
        je      delete_line
        cmp     dl, 0x4b
        je      word_left
        cmp     dl, 0x4d
        je      word_right
        cmp     dl, 0x47
        je      doc_home
        cmp     dl, 0x4f
        je      doc_end
        ret

if defined TEXTEDIT
move_home:
        mov     eax, [row]
        call    line_start
        jmp     move_to
move_end:
        mov     eax, [row]
        inc     eax
        call    line_start
        mov     ecx, [row]
        inc     ecx
        cmp     ecx, [line_count]
        jae     move_to
        dec     eax
        jmp     move_to
doc_home:
        xor     eax, eax
        jmp     move_to
doc_end:
        mov     eax, [rbp+t_len]
        jmp     move_to
end if
move_left:
        mov     eax, [rbp+t_pos]
        call    previous_char
        jmp     move_to
if defined TEXTEDIT
move_right:
        mov     eax, [rbp+t_pos]
        cmp     eax, [rbp+t_len]
        jae     move_to
        call    step_char
end if
move_to:
        mov     dword [goal_col], -1
if defined TEXTEDIT
set_position:
        mov     [rbp+t_pos], eax
        test    byte [mods], 3
        jnz     .out
        mov     [rbp+t_anchor], eax
.out:
        ret
previous_char:
        test    eax, eax
        jz      .out
        dec     eax
        cmp     byte [rbp+t_utf8], 0
        je      .out
        mov     r8, [rbp+t_buf]
        mov     cl, [r8+rax]
        and     cl, 0xc0
        cmp     cl, 0x80
        je      previous_char
.out:
        ret
else
        jmp     set_position
end if
if defined TEXTEDIT
move_up:
        mov     ecx, -1
        jmp     vertical
move_down:
        mov     ecx, 1
        jmp     vertical
page_up:
        mov     ecx, -VISIBLE_ROWS
        jmp     vertical
page_down:
        mov     ecx, VISIBLE_ROWS
vertical:
        add     ecx, [row]
        xor     eax, eax
        test    ecx, ecx
        cmovs   ecx, eax
        mov     eax, [line_count]
        dec     eax
        cmp     ecx, eax
        cmovb   eax, ecx
        mov     edi, [goal_col]
        test    edi, edi
        cmovs   edi, [column]
        mov     [goal_col], edi
        call    at_column
        jmp     set_position
erase_back:
        call    select_span
        cmp     eax, edx
        jne     delete_range
        call    previous_char
        mov     edx, [rbp+t_pos]
        jmp     delete_range
erase_forward:
        call    select_span
        cmp     eax, edx
        jne     delete_range
        cmp     eax, [rbp+t_len]
        jae     delete_range
        call    step_char
        mov     edx, eax
        mov     eax, [rbp+t_pos]
end if
delete_range:
        xor     ecx, ecx
        jmp     replace_range

if defined TEXTEDIT
select_all:
        mov     dword [rbp+t_anchor], 0
        mov     eax, [rbp+t_len]
        mov     [rbp+t_pos], eax
        ret
end if
copy_selection:
        call    select_span
        sub     edx, eax
        jz      .no
        mov     rsi, [rbp+t_buf]
        add     rsi, rax
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
if defined TEXTEDIT
        xor     r10d, r10d
        cmp     byte [rbp+t_utf8], 0
        sete    r10b
else
        document_clip_page r10d
end if
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .error
        clc
        ret
.error:
        lea     rax, [clip_error]
        mov     [status], rax
.no:
        stc
        ret
cut_selection:
        call    copy_selection
        jc      .out
        call    select_span
        jmp     delete_range
.out:
        ret
paste_selection:
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jle     .out
        lea     rsi, [rax-1]
        mov     r8, rdx
        lea     rdx, [clipboard]
        mov     r10d, DOC_CAP
        call    clipboard_read_snapshot
        test    rax, rax
        jle     .out
        test    edx, edx
        jnz     .out
        lea     rsi, [clipboard]
        mov     rdi, [scratch]
if defined TEXTEDIT
        xor     r8d, r8d
        cmp     byte [rbp+t_utf8], 0
        sete    r8b
else
        document_clip_page r8d
end if
        mov     r10d, DOC_CAP
        call    clipboard_convert
        jc      .invalid
if defined TEXTEDIT
        ; Clipboard text may come from a CRLF application. Normalize before insertion.
        lea     rsi, [clipboard]
        mov     rdi, rsi
        lea     r8, [rsi+rax]
.norm:
        cmp     rsi, r8
        jae     .paste
        lodsb
        test    al, al
        jnz     .nonzero
        cmp     rsi, r8
        jne     .invalid
        jmp     .paste
.nonzero:
        cmp     al, 13
        jne     .put
        cmp     rsi, r8
        jae     .lf
        cmp     byte [rsi], 10
        jne     .lf
        inc     rsi
.lf:
        mov     al, 10
.put:
        stosb
        jmp     .norm
.paste:
        lea     rsi, [clipboard]
        mov     rcx, rdi
        sub     rcx, rsi
        cmp     byte [rbp+t_utf8], 0
        je      insert_text
        push    rcx
        call    utf8_validate
        pop     rcx
        lea     rsi, [clipboard]
        test    eax, eax
        jz      insert_text
else
        mov     ecx,eax
        lea     rdx,[clipboard]
        mov     esi,6
        call    codec_action
        test    rax,rax
        js      .invalid
        mov     ecx,eax
        lea     rsi,[clipboard]
        jmp     insert_text
end if
.invalid:
        lea     rax, [invalid_clipboard]
        mov     [status], rax
.out:
        ret
undo_edit:
        mov     al, 1
        jmp     swap_history
redo_edit:
        mov     al, 2
        jmp     swap_history
if defined TEXTEDIT
toggle_bookmark:
        mov     eax, [rbp+t_pos]
        cmp     eax, [rbp+t_bookmark]
        jne     .store
        mov     eax, -1
.store:
        mov     [rbp+t_bookmark], eax
        ret
goto_bookmark:
        mov     eax, [rbp+t_bookmark]
        test    eax, eax
        jns     move_to
        ret
word_left:
        call    left_word_position
        jmp     move_to
left_word_position:
        mov     eax, [rbp+t_pos]
        mov     rdi, [rbp+t_buf]
.skip:
        test    eax, eax
        jz      .out
        cmp     byte [rdi+rax-1], 32
        ja      .word
        dec     eax
        jmp     .skip
.word:
        call    previous_char
        test    eax, eax
        jz      .out
        cmp     byte [rdi+rax-1], 32
        ja      .word
.out:
        ret
word_right:
        mov     eax, [rbp+t_pos]
        call    end_word_position
        mov     rdi, [rbp+t_buf]
.skip:
        cmp     eax, [rbp+t_len]
        jae     move_to
        cmp     byte [rdi+rax], 32
        ja      move_to
        inc     eax
        jmp     .skip
end_word_position:
        mov     rdi, [rbp+t_buf]
.next:
        cmp     eax, [rbp+t_len]
        jae     .out
        cmp     byte [rdi+rax], 32
        jbe     .out
        call    step_char
        jmp     .next
.out:
        ret
select_word:
        call    left_word_position
        mov     [rbp+t_anchor], eax
        call    end_word_position
        mov     [rbp+t_pos], eax
        ret
upper_selection:
        mov     r10d, 'a'
        jmp     case_selection
lower_selection:
        mov     r10d, 'A'
case_selection:
        call    select_span
        mov     r12d, eax
        mov     r13d, edx
        cmp     eax, edx
        je      .out
        mov     rdi, [scratch]
        mov     rsi, [rbp+t_buf]
        add     rsi, rax
        mov     ecx, edx
        sub     ecx, eax
.next:
        lodsb
        movzx   edx, al
        sub     edx, r10d
        cmp     edx, 25
        ja      .copy
        xor     al, 32
.copy:
        stosb
        loop    .next
        mov     eax, r12d
        mov     edx, r13d
        mov     ecx, edx
        sub     ecx, eax
        mov     rsi, [scratch]
        call    replace_range
        mov     [rbp+t_anchor], r12d
        ; Preserve the selection when this change is redone.
        mov     eax, [rbp+t_undo]
        test    eax, eax
        jz      .out
        add     rax, [rbp+t_history]
        mov     edx, [rax-4]
        sub     rax, rdx
        mov     [rax+28], r12d
.out:
        ret
line_range:
        mov     eax, [row]
        call    line_start
        push    rax
        mov     eax, [row]
        inc     eax
        call    line_start
        mov     edx, eax
        pop     rax
        ret
duplicate_line:
        call    line_range
        mov     ecx, edx
        sub     ecx, eax
        mov     rsi, [rbp+t_buf]
        add     rsi, rax
        mov     rdi, [scratch]
        mov     r9d, ecx
        cmp     edx, [rbp+t_len]
        jne     .copy
        cmp     edx, eax
        je      .prefix
        cmp     byte [rsi+rcx-1], 10
        je      .copy
.prefix:
        cmp     ecx, DOC_CAP
        jae     replace_range.full
        mov     byte [rdi], 10
        inc     rdi
        inc     r9d
.copy:
        rep movsb
        mov     eax, edx
        mov     ecx, r9d
        mov     rsi, [scratch]
        jmp     replace_range
delete_line:
        call    line_range
        jmp     delete_range
end if

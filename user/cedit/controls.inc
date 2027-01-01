open_document:
        mov     dword [menu], 0
        call    open_file_dialog
        test    rax, rax
        jns     .out
        lea     rax, [load_error]
        mov     [status], rax
.out:
        ret
save_current:
        cmp     byte [rbp+t_name], 0
        je      save_as
        lea     rsi, [rbp+t_name]
        lea     rdi, [name_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        jmp     save_document
save_as:
        mov     eax, M_SAVE
        lea     rsi, [rbp+t_name]
        jmp     start_prompt
find_prompt:
        mov     eax, M_FIND
if defined TEXTEDIT
        lea     rsi, [search_text]
        jmp     start_prompt
else
        jmp     search_prompt
end if
replace_prompt:
        mov     eax, M_REPLACE
if defined TEXTEDIT
        lea     rsi, [search_text]
        jmp     start_prompt
else
        jmp     search_prompt
end if
goto_prompt:
        mov     eax, M_GOTO
        lea     rsi, [empty]
if ~ defined TEXTEDIT
        jmp     begin_panel
else
        jmp     start_prompt
end if
if defined TEXTEDIT
close_current:
        cmp     byte [rbp+t_dirty], 0
        je      close_tab
        mov     eax, M_DISCARD
        lea     rsi, [empty]
end if
start_prompt:
        mov     [mode], eax
        mov     dword [menu], 0
        lea     rdi, [input_text]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        mov     [input_len], eax
        mov     byte [input_select], 1
        ret
if defined TEXTEDIT
close_tab:
        mov     byte [rbp+t_used], 0
        dec     dword [tab_count]
        jz      exit_app
next_tab:
        lea     rdi, [tabs+TABS*TAB_BYTES]
.next:
        add     rbp, TAB_BYTES
        cmp     rbp, rdi
        jb      .test
        lea     rbp, [tabs]
.test:
        cmp     byte [rbp+t_used], 0
        je      .next
        jmp     activate_tab
end if

prompt_key:
if defined TEXTEDIT
        cmp     dword [mode],TE_KEYWORDS
        je      te_key
else
        cmp     dword [mode],M_FIND
        je      panel_key
        cmp     dword [mode],M_REPLACE
        je      panel_key
        cmp     dword [mode],M_REPLACE+5
        je      panel_key
        cmp     dword [mode],M_GOTO
        je      panel_key
end if
        cmp     dl, 1
        je      .cancel
        cmp     dword [mode], M_DISCARD
        jne     .input
if ~ defined TEXTEDIT
        cmp     eax,127
        ja      .out
end if
        or      al, 32
        cmp     al, 'y'
        je      .discard
        cmp     al, 'n'
        je      .cancel
        ret
.discard:
        mov     dword [mode], 0
        jmp     close_tab
.input:
if ~ defined TEXTEDIT
        jmp     .key
.panel_input:
        cmp     dl, 0x2f
        jne     .key
        test    byte [mods],12
        jnz     search_paste
.key:
end if
        cmp     dl, 0x1c
        je      .submit
        cmp     dl, 0x0e
        je      .edit
if ~ defined TEXTEDIT
        cmp     eax,128
        jae     prompt_unicode
end if
        cmp     al, 32
        jb      .out
        cmp     al, 127
        jae     .out
.edit:
        mov     ecx, [input_len]
        cmp     byte [input_select], 0
        je      .char
        xor     ecx, ecx
        mov     byte [input_select], 0
.char:
        lea     rdi, [input_text]
        cmp     dl, 0x0e
        jne     .append
        test    ecx, ecx
        jz      .store
.back:
        dec     ecx
if ~ defined TEXTEDIT
        jz      .store
        mov     al,[rdi+rcx]
        and     al,0xc0
        cmp     al,0x80
        je      .back
end if
        jmp     .store
.append:
        cmp     dword [mode], M_SAVE
        je      .path
        cmp     dword [mode], 10       ; external program
        je      .path
        cmp     ecx, 127               ; search and replacement buffers
        jae     .out
.path:
        cmp     ecx, PROCESS_PATH_BYTES - 1
        jae     .out
        mov     [rdi+rcx], al
        inc     ecx
.store:
        mov     [input_len], ecx
        mov     byte [rdi+rcx], 0
.out:
        ret
.cancel:
        mov     dword [mode], 0
        ret
.submit:
        mov     ebx, [mode]
        mov     dword [mode], 0
        lea     rsi, [input_text]
        cmp     ebx, 10
        je      .program
        cmp     ebx, M_GOTO
        je      .go
        cmp     ebx, M_SAVE
        je      .save
if defined TEXTEDIT
        cmp     ebx, M_REPLACE+5
        je      .substitute
        lea     rdi, [search_text]
        mov     ecx, 127
        call    copy_bounded_text
        cmp     ebx, M_REPLACE
        jne     find_command
        mov     eax, M_REPLACE+5
        lea     rsi, [replace_text]
        jmp     start_prompt
.substitute:
        lea     rdi, [replace_text]
        mov     ecx, 127
        call    copy_bounded_text
        call    find_command
        jc      .out
        mov     ecx, [input_len]
        lea     rsi, [replace_text]
        jmp     insert_text
else
        ret
end if
.program:
        lea     rdi, [program_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        lea     rsi, [program_path]
        lea     rdx, [rbp+t_name]
        xor     edi, edi
        mov     eax, 10
        syscall
        test    rax, rax
        jns     .out
        lea     rax, [program_error]
        mov     [status], rax
        ret
.save:
        lea     rdi, [name_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        jmp     save_document
.go:
if defined TEXTEDIT
        xor     eax, eax
.digit:
        movzx   edx, byte [rsi]
        inc     rsi
        test    edx, edx
        jz      .line
        sub     edx, '0'
        cmp     edx, 9
        ja      .out
        cmp     eax, DOC_CAP
        ja      .out
        imul    eax, 10
        add     eax, edx
        jmp     .digit
.line:
        sub     eax, 1
        jb      .out
        mov     ecx, [line_count]
        dec     ecx
        cmp     eax, ecx
        cmova   eax, ecx
        call    line_start
        jmp     move_to
else
        jmp     goto_document
end if

if defined TEXTEDIT
; Start each search just beyond the previous match, wrapping once.
find_command:
        lea     rdi, [search_text]
        cmp     byte [rdi], 0
        jne     .nonempty
        call    find_prompt
        stc
        ret
.nonempty:
        xor     eax, eax
        mov     ecx, 128
        repne scasb
        mov     r9d, 127
        sub     r9d, ecx
        mov     r10d, [rbp+t_len]
        sub     r10d, r9d
        jb      .missing
        inc     r10d                    ; number of possible starting positions
        mov     r11d, r10d
        call    select_span
        test    byte [mods], 3
        jz      .forward
        dec     eax
        cmp     eax, r10d
        jb      .search
        lea     eax, [r10-1]
        jmp     .search
.forward:
        mov     eax, edx
        cmp     eax, r10d
        jb      .search
        xor     eax, eax
.search:
        mov     rsi, [rbp+t_buf]
        add     rsi, rax
        lea     rdi, [search_text]
        mov     ecx, r9d
        repe cmpsb
        je      .found
        dec     r11d
        jz      .missing
        test    byte [mods], 3
        jnz     .prev
        inc     eax
        cmp     eax, r10d
        jb      .search
        xor     eax, eax
        jmp     .search
.prev:
        dec     eax
        jns     .search
        lea     eax, [r10-1]
        jmp     .search
.found:
        mov     [rbp+t_anchor], eax
        add     eax, r9d
        mov     [rbp+t_pos], eax
        mov     qword [status], 0
        clc
        ret
.missing:
        lea     rax, [not_found]
        mov     [status], rax
        stc
        ret

end if
open_menu:
        mov     dword [menu], 1
        ret
handle_click:
        mov     rbp, [active]
if defined TEXTEDIT
        cmp     dword [mode],TE_KEYWORDS
        je      te_click
else
        cmp     esi,55
        jb      .outside_strip
        cmp     esi,EDIT_TOP
        jae     .outside_strip
        cmp     dword [mode],0
        jne     .outside_strip
        cmp     dword [menu],0
        je      click_tab
.outside_strip:
        mov     dword [tab_pending],0
        test    edx,POLL_MIDDLE_PRESS
        jnz     .out
        cmp     dword [mode],M_FIND
        je      panel_click
        cmp     dword [mode],M_REPLACE
        je      panel_click
        cmp     dword [mode],M_REPLACE+5
        je      panel_click
end if
        cmp     dword [mode], 0
        jne     .out
        cmp     esi, 23
        jb      .menu
        cmp     dword [menu], 0
        jne     .menu_item
        cmp     esi, 55
        jb      .tool
        cmp     esi, EDIT_TOP
if defined TEXTEDIT
        jb      .tab
else
        jb      .out
        cmp     esi,EDIT_BOTTOM-1
        jae     scroll_press
        cmp     edi,CLIENT_W-16
        jae     scroll_press
end if
        cmp     esi, EDIT_BOTTOM
        jae     .out
        sub     esi, EDIT_TOP
if defined TEXTEDIT
        mov     eax, esi
        xor     edx, edx
        mov     ecx, 18
        div     ecx
        add     eax, [rbp+t_top]
        mov     edx, GUTTER
        sub     edi, edx
        jns     .col
        xor     edi, edi
.col:
        shr     edi, 3
        add     edi, [rbp+t_left]
        call    at_column
        jmp     move_to
else
        sub     edi,GUTTER
        jmp     mouse_document
end if
.menu:
        lea     rsi, [menus]
        xor     ecx, ecx
.header:
        inc     ecx
        cmp     ecx, MENU_COUNT
        jae     .picked
        cmp     edi, [rsi+16]
        jb      .picked
        add     rsi, 16
        jmp     .header
.picked:
        xor     eax, eax
        cmp     ecx, [menu]
        cmove   ecx, eax
        mov     [menu], ecx
        ret
.menu_item:
        mov     eax, [menu]
        dec     eax
        shl     eax, 4
        lea     rcx, [menus]
        add     rcx, rax
        mov     dword [menu], 0
        sub     edi, [rcx]
        cmp     edi, 148
        jae     .out
        sub     esi, 23
        mov     eax, esi
        xor     edx, edx
        mov     edi, 20
        div     edi
        cmp     eax, [rcx+4]
        jae     .out
        mov     rdx, [rcx+8]
        shl     eax, 4
        jmp     qword [rdx+rax+8]
.tool:
        lea     rsi, [tools_table]
        mov     ecx, TOOL_COUNT
.button:
        mov     eax, edi
        sub     eax, [rsi]
        cmp     eax, TOOL_SIZE
        jb      .action
        add     rsi, 16
        loop    .button
        ret
.action:
        jmp     qword [rsi+8]
if defined TEXTEDIT
.tab:
        sub     edi, 2
        jb      .out
        mov     eax, edi
        xor     edx, edx
        mov     ecx, 152
        div     ecx
        lea     rbp, [tabs]
        mov     ecx, TABS
.slot:
        cmp     byte [rbp+t_used], 0
        je      .next
        test    eax, eax
        jz      activate_tab
        dec     eax
.next:
        add     rbp, TAB_BYTES
        loop    .slot
end if
.out:
        ret

toggle_numbers:
if defined TEXTEDIT
        xor     byte [line_numbers], 1
        ret
else
        mov     edx,3
        lea     rbx,[line_numbers]
        jmp     toggle_input
end if
toggle_indent:
if defined TEXTEDIT
        xor     byte [autoindent], 1
        ret
else
        xor     edx,edx
        lea     rbx,[autoindent]
        jmp     toggle_input
toggle_brackets:
        mov     edx,1
        lea     rbx,[auto_brackets]
        jmp     toggle_input
toggle_trim:
        mov     edx,2
        lea     rbx,[trim_space]
toggle_input:
        movzx   ecx,byte [rbx]
        mov     esi,22
        call    document_action
        mov     [rbx],al
        ret
end if
if defined TEXTEDIT
set_lf:
        xor     eax, eax
        jmp     set_eol
set_crlf:
        mov     eax, 1
        jmp     set_eol
set_cr:
        mov     eax, 2
set_eol:
        cmp     [rbp+t_eol], al
        je      .out
        mov     [rbp+t_eol], al
        mov     byte [rbp+t_dirty], 1
.out:
        ret

end if
program_prompt:
        mov     eax, 10
        lea     rsi, [program_path]
        jmp     start_prompt
lang_plain:
if defined TEXTEDIT
        jmp     te_plain
end if
        mov     byte [rbp+t_lang], 0
        ret
lang_fasm:
        mov     byte [rbp+t_lang], 1
        ret
lang_c:
        mov     byte [rbp+t_lang], 2
        ret
detect_language:
if defined TEXTEDIT
        jmp     te_detect
end if
        lea     rdi, [rbp+t_name]
        xor     eax, eax
        mov     ecx, PROCESS_PATH_BYTES
        repne scasb
        lea     rax, [rbp+t_name+5]
        cmp     rdi, rax
        jb      lang_plain
        mov     eax, [rdi-5]
        or      eax, 0x20202020
        cmp     eax, '.asm'
        je      lang_fasm
        cmp     eax, '.inc'
        je      lang_fasm
        cmp     eax, '.cpp'
        je      lang_c
        shr     eax, 16
        cmp     ax, '.c'
        je      lang_c
        cmp     ax, '.h'
        je      lang_c
        jmp     lang_plain

program_error db 'Could not run native program.',0

paint:
        mov     rbp, [active]
        call    select_span
        mov     [sel_start], eax
        mov     [sel_end], edx
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
if defined TEXTEDIT
        call    te_prepare
else
        call    preview_matches
end if
        lea     r12, [menu_names]
        lea     r13, [menus]
        mov     r14d, MENU_COUNT
.menu:
        mov     edi, [r13]
        add     edi, 3
        mov     esi, 3
        xor     edx, edx
        mov     rcx, [r12]
        call    draw_text
        add     r12, 8
        add     r13, 16
        dec     r14d
        jnz     .menu
        lea     r12, [tools_table]
        mov     r13d, TOOL_COUNT
.tool:
        mov     edi, [r12]
if defined TEXTEDIT
        imul    eax,[r12+4],20*20*3
        lea     rsi,[tool_icons]
        add     rsi,rax
        mov     ebx,29
        mov     ecx,20
        mov     edx,20
        call    bgr_sprite
else
        mov     esi, 26
        mov     edx, 26
        mov     r8d, 26
        mov     ecx, 0xc8c8c8
        call    fill_box
        mov     eax, [r12+4]
        cmp     eax, 8
        jae     .case_button
        imul    eax, 18*18*3
        lea     rsi, [tool_icons]
        add     rsi, rax
        mov     edi, [r12]
        add     edi, 4
        mov     ebx, 30
        mov     ecx, 18
        mov     edx, 18
        call    bgr_sprite
        jmp     .next
.case_button:
        lea     rcx, [upper_text]
        lea     rdx, [lower_text]
        cmp     eax, 8
        cmovne  rcx, rdx
        mov     edi, [r12]
        add     edi, 4
        mov     esi, 31
        xor     edx, edx
        call    draw_text
.next:
end if
        add     r12, 16
        dec     r13d
        jnz     .tool
if defined TEXTEDIT
        lea     r12, [tabs]
        mov     r13d, TABS
        mov     r14d, 2
.tab:
        cmp     byte [r12+t_used], 0
        je      .next_tab
        mov     ecx, 0xc8c8c8
        mov     eax, 0xffffff
        cmp     r12, rbp
        cmove   ecx, eax
        mov     edi, r14d
        mov     esi, 59
        mov     edx, 150
        mov     r8d, 22
        call    fill_box
        lea     rsi, [r12+t_name]
        cmp     byte [rsi], 0
        jne     .filename
        lea     rsi, [r12+t_label]
        cmp     byte [rsi], 0
        jne     .filename
        lea     rsi, [untitled]
.filename:
        mov     rdx, rsi
.basename:
        lodsb
        test    al, al
        jz      .copy_name
        cmp     al, '/'
        cmove   rdx, rsi
        jmp     .basename
.copy_name:
        mov     rsi, rdx
        lea     rdi, [tab_caption]
        cmp     byte [r12+t_dirty], 0
        je      .copy
        mov     al, '*'
        stosb
.copy:
        mov     ecx, 16
        call    copy_bounded_text
        lea     edi, [r14+6]
        mov     esi, 62
        xor     edx, edx
        lea     rcx, [tab_caption]
        call    draw_text
        add     r14d, 152
.next_tab:
        add     r12, TAB_BYTES
        dec     r13d
        jnz     .tab
else
        ; Oberon-07 produced these same half-open tab ranges for clicks.
        cmp     dword [tab_arrows],0
        je      .strip
        canvas_box 2,59,14,22,0xc8c8c8
        canvas_box 17,59,14,22,0xc8c8c8
        canvas_text 5,62,0,strip_left
        canvas_text 20,62,0,strip_right
.strip:
        mov     r13d,[tab_first]
.tab:
        cmp     r13d,[tab_limit]
        jae     .strip_done
        lea     r12,[tab_order]
        mov     r12,[r12+r13*8]
        mov     edi,[r12+t_tab_x]
        mov     esi,59
        mov     edx,[r12+t_tab_pixels]
        sub     edx,2
        mov     r8d,22
        mov     ecx,0xc8c8c8
        cmp     r12,rbp
        jne     .tab_box
        mov     esi,55
        mov     r8d,26
        mov     ecx,0xffffff
.tab_box:
        call    fill_box
        mov     edi,[r12+t_tab_x]
        add     edi,6
        mov     esi,62
        xor     edx,edx
        lea     rcx,[r12+t_caption]
        cmp     byte [r12+t_dirty],0
        je      .caption
        dec     rcx
.caption:
        call    draw_text
        mov     edi,[r12+t_close_x]
        add     edi,3
        mov     esi,62
        mov     edx,0x9a3030
        lea     rcx,[close_glyph]
        call    draw_text
        inc     r13d
        jmp     .tab
.strip_done:
end if
if defined TEXTEDIT
        canvas_box 0,EDIT_TOP,CLIENT_W-16,EDIT_BOTTOM-EDIT_TOP,dword [te_table+16]
        canvas_box 0,EDIT_TOP,GUTTER-3,EDIT_BOTTOM-EDIT_TOP,dword [te_table+12]
else
        canvas_box 0,EDIT_TOP,CLIENT_W-16,EDIT_BOTTOM-EDIT_TOP,DOC_BACK
        canvas_box 0,EDIT_TOP,GUTTER-3,EDIT_BOTTOM-EDIT_TOP,0xe6e6e6
end if
        mov     r15d, [rbp+t_top]
        mov     eax, r15d
        call    line_start
        mov     r12d, eax
        mov     dword [paint_y], EDIT_TOP
.row:
        cmp     r15d, [line_count]
        jae     .status
        cmp     dword [paint_y], EDIT_TOP+VISIBLE_ROWS*18
        jae     .status
if ~ defined TEXTEDIT
        cmp     r15d, [row]
        jne     .number
        mov     edi, GUTTER
        mov     esi, [paint_y]
        mov     edx, CLIENT_W-GUTTER-16
        mov     r8d, 18
        mov     ecx, LINE_BACK
        call    fill_box
.number:
        cmp     dword [rbp+t_slots],0
        je      .unmarked
        mov     edx,r15d
        mov     esi,8
        call    navigate_document
        test    eax,eax
        jz      .unmarked
        mov     edi,GUTTER-5
        mov     esi,[paint_y]
        mov     edx,3
        mov     r8d,18
        mov     ecx,0xd45630
        call    fill_box
.unmarked:
end if
        cmp     byte [line_numbers], 0
        je      .line
        lea     eax, [r15+1]
        lea     rdi, [status_number]
        call    format_decimal
        mov     edi, 1
        mov     esi, [paint_y]
if defined TEXTEDIT
        mov     edx,dword [te_table+28]
else
        mov     edx, 0x4b4d51
end if
        lea     rcx, [status_number]
        call    draw_text
.line:
        mov     dword [paint_col], 0
        mov     byte [lex_comment], 0
        mov     byte [lex_quote], 0
.char:
        cmp     r12d, [rbp+t_len]
        jae     .next_row
        mov     rsi, [rbp+t_buf]
        add     rsi, r12
        mov     eax, [rbp+t_left]
        add     eax, VISIBLE_COLS
        cmp     [paint_col], eax
        jb      .visible_range
        mov     rdi, rsi                 ; syntax state is local to this row
        mov     ecx, [rbp+t_len]
        sub     ecx, r12d
        mov     al, 10
        repne scasb
        sub     rdi, [rbp+t_buf]
        mov     r12d, edi
        jmp     .next_row
.visible_range:
        movzx   r14d, byte [rsi]
        cmp     r14d, 10
        je      .newline
if defined TEXTEDIT
        mov     rax,[te_ink]
        movzx   eax,byte [rax+r12]
        lea     rdx,[te_table+32]
        mov     eax,[rdx+rax*4]
else
        call    token_color
end if
        mov     r13d, eax
        mov     eax, r12d
        mov     edx, [paint_col]
        call    step_char
        push    rax                     ; next offset and tab-expanded column
        push    rdx
        mov     edi, [paint_col]
        sub     edi, [rbp+t_left]
        cmp     edi, VISIBLE_COLS
        jae     .skip
        lea     edi, [rdi*8+GUTTER]
if defined TEXTEDIT
        cmp     r12d, [sel_start]
        jb      .ink
        cmp     r12d, [sel_end]
        jae     .ink
        push    rdi
        mov     esi, [paint_y]
        mov     edx, 8
        mov     r8d, 18
        mov     ecx,dword [te_table+24]
        call    fill_box
        pop     rdi
        mov     r13d, 0xffffff
else
        cmp     r12d,[sel_start]
        jb      .highlight
        cmp     r12d,[sel_end]
        jae     .highlight
        mov     ecx,SELECT_BACK
        mov     r13d,0xffffff
        jmp     .background
.highlight:
        cmp     byte [paint_matches],0
        je      .ink
        mov     rax,[highlight_bits]
        bt      qword [rax],r12
        jnc     .ink
        ; Text.draw inverts matching cells. Keep the active selection
        ; distinct, and preserve the syntax colors under inversion.
        mov     ecx,DOC_BACK xor 0xffffff
        mov     eax,LINE_BACK xor 0xffffff
        cmp     r15d,[row]
        cmove   ecx,eax
        xor     r13d,0xffffff
.background:
        push    rdi
        mov     esi,[paint_y]
        mov     edx,8
        mov     r8d,18
        call    fill_box
        pop     rdi
end if
.ink:
        cmp     r14d, 32
        jb      .skip
        mov     rsi, [rbp+t_buf]
        add     rsi, r12
        call    draw_doc_glyph
.skip:
        pop     rdx
        pop     rax
        mov     [paint_col], edx
        mov     r12d, eax
        jmp     .char
.newline:
        inc     r12d
.next_row:
        add     dword [paint_y], 18
        inc     r15d
        jmp     .row
.status:
if ~ defined TEXTEDIT
        call    paint_scrollbars
end if
        mov     edi, [column]
        sub     edi, [rbp+t_left]
if ~ defined TEXTEDIT
        cmp     edi,VISIBLE_COLS
        jae     .no_caret
end if
        lea     edi, [rdi*8+GUTTER]
        mov     esi, [row]
        sub     esi, [rbp+t_top]
if ~ defined TEXTEDIT
        cmp     esi,VISIBLE_ROWS
        jae     .no_caret
end if
        imul    esi, 18
        add     esi, EDIT_TOP
        mov     edx, 1
        mov     r8d, 16
if defined TEXTEDIT
        mov     ecx,dword [te_table+8]
else
        mov     ecx, 0xffffff
end if
        call    fill_box
.no_caret:
        canvas_text 8,CLIENT_H-20,0,line_label
        mov     eax, [row]
        inc     eax
        lea     rdi, [status_number]
        call    format_decimal
        canvas_text 49,CLIENT_H-20,0,status_number
        canvas_text 110,CLIENT_H-20,0,col_label
        mov     eax, [column]
        inc     eax
        lea     rdi, [status_number]
        call    format_decimal
        canvas_text 175,CLIENT_H-20,0,status_number
if ~ defined TEXTEDIT
        cmp     qword [status],0
        jne     .message
        mov     eax,[sel_start]
        cmp     eax,[sel_end]
        je      .format
        call    paint_count
.format:
        movzx   eax,byte [rbp+t_source]
        cmp     al,[rbp+t_output]
        je      .output
        lea     rcx,[encoding_names]
        mov     rcx,[rcx+rax*8]
        mov     edi,337
        mov     esi,CLIENT_H-20
        xor     edx,edx
        call    draw_text
        canvas_text 426,CLIENT_H-20,0,encoding_arrow
.output:
        lea     rcx,[encoding_names]
        movzx   eax,byte [rbp+t_output]
        mov     rcx,[rcx+rax*8]
        mov     edi,462
        mov     esi,CLIENT_H-20
        xor     edx,edx
        call    draw_text
        lea     rcx,[eol_names]
        movzx   eax,byte [rbp+t_eol]
        mov     rcx,[rcx+rax*8]
        mov     edi,555
        mov     esi,CLIENT_H-20
        xor     edx,edx
        call    draw_text
        jmp     .popup
.message:
end if
        mov     rcx, [status]
        test    rcx, rcx
        jz      .popup
        mov     edi, 224
        mov     esi, CLIENT_H-20
        xor     edx, edx
        call    draw_text
.popup:
        cmp     dword [mode], 0
        jne     paint_prompt
if ~ defined TEXTEDIT
        cmp     dword [context_open],0
        jne     paint_context
end if
        cmp     dword [menu], 0
        jne     paint_menu
        jmp     present_canvas

; R14D first byte, RSI token pointer. Track quotes and line comments.
token_color:
        mov     eax, PLAIN_INK
        cmp     byte [rbp+t_lang], 0
        je      .out
        cmp     byte [lex_comment], 0
        jne     .comment
        mov     cl, [lex_quote]
        test    cl, cl
        jz      .outside
        cmp     r14b, cl
        jne     .string
        mov     byte [lex_quote], 0
.string:
        mov     eax, 0xf5eea2
        ret
.outside:
        cmp     r14b, '"'
        je      .quote
        cmp     r14b, 39
        je      .quote
        cmp     byte [rbp+t_lang], 1
        jne     .slash
        cmp     r14b, ';'
        je      .comment
        jmp     .number
.slash:
        lea     edx, [r12+1]
        cmp     edx, [rbp+t_len]
        jae     .number
        cmp     word [rsi], '//'
        je      .comment
.number:
        lea     edx, [r14-'0']
        cmp     edx, 9
        ja      .out
        mov     eax, 0xed6e55
.out:
        ret
.quote:
        mov     [lex_quote], r14b
        jmp     .string
.comment:
        mov     byte [lex_comment], 1
        mov     eax, 0x4e6a87
        ret

; EDI screen x, RSI character bytes, R13D ink. Draw the original 8x16 font.
draw_doc_glyph:
        movzx   eax, byte [rsi]
        cmp     byte [rbp+t_utf8], 0
        je      .oem
        cmp     eax, 128
        jb      .unicode
        mov     ecx, 1
        cmp     al, 0xc2
        jb      .unknown
        cmp     al, 0xe0
        jb      .two
        inc     ecx
        cmp     al, 0xf0
        jb      .three
        inc     ecx
        and     eax, 7
        jmp     .decode
.three:
        and     eax, 15
        jmp     .decode
.two:
        and     eax, 31
.decode:
        inc     rsi
        movzx   edx, byte [rsi]
        and     edx, 63
        shl     eax, 6
        or      eax, edx
        loop    .decode
        cmp     eax, (unicode_font_end-unicode_font)/16
        jb      .unicode
.unknown:
        mov     eax, '?'
.unicode:
        lea     rsi, [unicode_font]
        jmp     .position
.oem:
if ~ defined TEXTEDIT
        cmp     byte [rbp+t_source],1
        jne     .dos
        cmp     eax,128
        jb      .unicode
        lea     rsi,[clip_cp1251_map]
        movzx   eax,word [rsi+rax*2-256]
        test    eax,eax
        jz      .unknown
        cmp     eax,(unicode_font_end-unicode_font)/16
        jae     .unknown
        jmp     .unicode
.dos:
end if
        lea     rsi, [font866]
.position:
        shl     eax, 4
        add     rsi, rax
        imul    eax, [paint_y], CLIENT_W
        add     eax, edi
        lea     rdi, [frame]
        lea     rdi, [rdi+rax*4]
        mov     edx, 16
.row:
        lodsb
        mov     ecx, 8
.bit:
        test    al, 1
        jz      .skip
        mov     [rdi], r13d
.skip:
        shr     al, 1
        add     rdi, 4
        loop    .bit
        add     rdi, STRIDE-32
        dec     edx
        jnz     .row
        ret

if ~ defined TEXTEDIT
; Original StatusBar.setSel displays characters and rows. Leave room for
; both encoding labels if the save format differs from the source.
paint_count:
        mov     esi,21
        call    document_action
        mov     r14,rax
        lea     rdi,[status_number]
        mov     r13b,[rbp+t_source]
        cmp     r13b,[rbp+t_output]
        jne     .compact
        mov     dword [rdi],'sel:'
        mov     byte [rdi+4],' '
        add     rdi,5
.compact:
        mov     eax,r14d
        call    format_decimal
        mov     byte [rdi-1],'|'
        cmp     r13b,[rbp+t_output]
        jne     .rows
        mov     dword [rdi-1],' | '
        add     rdi,2
.rows:
        mov     rax,r14
        shr     rax,32
        call    format_decimal
        canvas_text 224,CLIENT_H-20,0,status_number
        ret
end if

paint_menu:
        mov     eax, [menu]
        dec     eax
        shl     eax, 4
        lea     r12, [menus]
        add     r12, rax
        mov     edi, [r12]
        mov     esi, 23
        mov     edx, 148
        imul    r8d, [r12+4], 20
        mov     ecx, 0xeaeaea
        call    fill_box
        mov     r13d, [r12+4]
        mov     r14, [r12+8]
        mov     r15d, 25
.next:
        mov     edi, [r12]
        add     edi, 5
        mov     esi, r15d
        xor     edx, edx
        mov     rcx, [r14]
        call    draw_text
if ~ defined TEXTEDIT
        cmp     dword [menu],MENU_COUNT
        jne     .plain
        ; R13 counts down from the number of rows in the menu.
        lea     rax,[option_flags_end]
        mov     ecx,r13d
        neg     rcx
        mov     rax,[rax+rcx*8]
        cmp     byte [rax],0
        jz      .plain
        mov     edi,[r12]
        add     edi,13
        mov     esi,r15d
        xor     edx,edx
        lea     rcx,[option_check]
        call    draw_text
.plain:
end if
        add     r14, 16
        add     r15d, 20
        dec     r13d
        jnz     .next
        jmp     present_canvas
paint_prompt:
if defined TEXTEDIT
        cmp     dword [mode],TE_KEYWORDS
        je      te_browser
end if
        canvas_box 2,EDIT_BOTTOM-54,CLIENT_W-20,54,0xeaeaea
        mov     eax, [mode]
        lea     rcx, [prompt_titles]
        mov     rcx, [rcx+rax*8]
        mov     edi, 9
        mov     esi, EDIT_BOTTOM-51
        xor     edx, edx
        call    draw_text
if ~ defined TEXTEDIT
        cmp     dword [mode],M_FIND
        je      .options
        cmp     dword [mode],M_REPLACE
        je      .options
        cmp     dword [mode],M_REPLACE+5
        jne     .input
        canvas_text 112,EDIT_BOTTOM-51,0,replace_all_hint
.options:
        lea     rcx,[search_backward_off]
        test    byte [search_flags],1
        jz      .backward
        lea     rcx,[search_backward_on]
.backward:
        mov     edi,237
        mov     esi,EDIT_BOTTOM-51
        xor     edx,edx
        call    draw_text
        lea     rcx,[search_case_off]
        test    byte [search_flags],2
        jz      .case
        lea     rcx,[search_case_on]
.case:
        mov     edi,337
        mov     esi,EDIT_BOTTOM-51
        xor     edx,edx
        call    draw_text
        lea     rcx,[search_whole_off]
        test    byte [search_flags],4
        jz      .whole
        lea     rcx,[search_whole_on]
.whole:
        mov     edi,476
        mov     esi,EDIT_BOTTOM-51
        xor     edx,edx
        call    draw_text
.input:
end if
        cmp     dword [mode], M_DISCARD
        je      .show
        canvas_box 9,EDIT_BOTTOM-29,CLIENT_W-46,22,0xffffff
        lea     rcx, [input_text]
        mov     eax, 72
        call    path_display_tail
        mov     edi, 13
        mov     esi, EDIT_BOTTOM-26
        xor     edx, edx
        call    draw_text
.show:
        jmp     present_canvas

include '../common/bgr-sprite.inc'
line_label db 'Line',0
col_label db 'Column',0
upper_text db 'AB',0
lower_text db 'ab',0
prompt_save db 'Save as',0
if ~ defined TEXTEDIT
replace_all_hint db 'Ctrl+Enter: all',0
search_backward_off db 'F6 [ ] Back',0
search_backward_on db 'F6 [x] Back',0
search_case_off db 'F4 [ ] Case',0
search_case_on db 'F4 [x] Case',0
search_whole_off db 'F5 [ ] Whole word',0
search_whole_on db 'F5 [x] Whole word',0
end if
prompt_find db 'Find',0
prompt_replace db 'Find text to replace',0
prompt_with db 'Replace with',0
prompt_goto db 'Go to line',0
prompt_close db 'Discard changes and close this tab?  Y / N',0
prompt_prog db 'Run native program with this document (absolute path)',0
align 8
prompt_titles dq empty,empty,prompt_save,prompt_find,prompt_replace,prompt_goto,prompt_close,empty,empty,prompt_with,prompt_prog

; Header positions and toolbar slot order follow the stock English CEdit.
macro tool x, icon, fn
        dd x, icon
        dq fn
end macro
tools_table:
if defined TEXTEDIT
TOOL_SIZE = 20
        tool 10,0,new_tab
        tool 35,1,open_document
        tool 60,2,save_current
        tool 85,3,save_as
        tool 115,4,select_all
        tool 140,5,cut_selection
        tool 165,6,copy_selection
        tool 190,7,paste_selection
        tool 215,8,find_prompt
        tool 240,9,replace_prompt
        tool 265,10,te_keywords
        tool 290,11,upper_selection
        tool 315,12,lower_selection
        tool 345,14,undo_edit
        tool 370,15,redo_edit
        tool 400,17,te_cycle
        tool 425,18,te_plain
else
TOOL_SIZE = 26
        tool 6,0,new_tab
        tool 37,1,open_document
        tool 68,2,save_current
        tool 106,3,find_prompt
        tool 144,4,undo_edit
        tool 175,5,redo_edit
        tool 213,8,upper_selection
        tool 244,9,lower_selection
        tool 282,6,program_prompt
        tool 313,7,program_prompt
end if
TOOL_COUNT = ($-tools_table)/16
menu_file db 'file',0
item_file_0 db 'New',0
item_file_1 db 'Open',0
item_file_2 db 'Save',0
item_file_3 db 'Save as',0
item_file_4 db 'Close',0
menu_edit db 'edit',0
item_edit_0 db 'Undo',0
item_edit_1 db 'Redo',0
item_edit_2 db 'Cut',0
item_edit_3 db 'Copy',0
item_edit_4 db 'Paste',0
item_edit_5 db 'Select all',0
menu_search db 'search',0
item_search_0 db 'Find',0
item_search_1 db 'Find next',0
item_search_2 db 'Replace',0
item_search_3 db 'Go to line',0
if defined TEXTEDIT
item_search_4 db 'Set bookmark',0
item_search_5 db 'Go to bookmark',0
else
item_search_4 db 'Toggle    Ctrl+F2',0
item_search_5 db 'Next           F2',0
item_search_6 db 'Previous Shift+F2',0
item_search_7 db 'Find prev Shift+F3',0
end if
menu_encoding db 'encoding',0
item_encoding_0 db 'Line endings: LF',0
item_encoding_1 db 'Line endings: CRLF',0
item_encoding_2 db 'Line endings: CR',0
if ~ defined TEXTEDIT
item_encoding_3 db 'Save: UTF-8 BOM',0
item_encoding_4 db 'Save: UTF-8',0
item_encoding_5 db 'Save: CP866',0
item_encoding_6 db 'Save: CP1251',0
item_encoding_7 db 'Read as CP1251',0
item_encoding_8 db 'Read as CP866',0
item_encoding_9 db 'Read as UTF-8',0
strip_left db '<',0
strip_right db '>',0
close_glyph db 'x',0
encoding_arrow db '->',0
encoding_win db 'CP1251',0
encoding_utf8 db 'UTF-8',0
encoding_bom db 'UTF-8 BOM',0
encoding_oem db 'CP866',0
encoding_names dq encoding_oem,encoding_win,encoding_utf8,encoding_bom
eol_crlf db 'CRLF',0
eol_lf db 'LF',0
eol_cr db 'CR',0
eol_names dq eol_crlf,eol_lf,eol_cr
end if
menu_view db 'view',0
item_view_0 db 'Line numbers',0
menu_language db 'language',0
item_language_0 db 'Plain text',0
item_language_1 db 'Fasm',0
item_language_2 db 'C / C++',0
menu_program db 'program',0
item_program_0 db 'Run program',0
menu_tools db 'tools',0
item_tools_0 db 'Duplicate line',0
item_tools_1 db 'Uppercase',0
item_tools_2 db 'Lowercase',0
if ~ defined TEXTEDIT
item_tools_3 db 'Move up   Ctrl+Up',0
item_tools_4 db 'Move down Ctrl+Dn',0
item_tools_5 db 'Indent    Tab',0
item_tools_6 db 'Unindent Shft+Tab',0
end if
menu_options db 'options',0
if defined TEXTEDIT
item_options_0 db 'Auto-indent',0
else
option_check db 'x',0
item_options_0 db '[ ] Auto-indent',0
item_options_1 db '[ ] Auto brackets',0
item_options_2 db '[ ] Trim at save',0
item_options_3 db '[ ] Line numbers',0
align 8
option_flags dq autoindent,auto_brackets,trim_space,line_numbers
option_flags_end:
OPTION_COUNT = ($-option_flags)/8
end if
align 8
menu_names dq menu_file, menu_edit, menu_search, menu_encoding, menu_view, menu_language, menu_program, menu_tools, menu_options
menus:
        dd 2, 5
        dq actions_file
        dd 43, 6
        dq actions_edit
if defined TEXTEDIT
        dd 84, 6
else
        dd 84, 8
end if
        dq actions_search
if defined TEXTEDIT
        dd 141, 3
else
        dd 141, 10
end if
        dq actions_encoding
        dd 214, 1
        dq actions_view
        dd 255, 3
        dq actions_language
        dd 328, 1
        dq actions_program
if defined TEXTEDIT
        dd 393, 3
else
        dd 393, 7
end if
        dq actions_tools
if defined TEXTEDIT
        dd 442, 1
else
        dd 442, OPTION_COUNT
end if
        dq actions_options
MENU_COUNT = ($-menus)/16
actions_file:
        dq item_file_0, new_tab
        dq item_file_1, open_document
        dq item_file_2, save_current
        dq item_file_3, save_as
        dq item_file_4, close_current
actions_edit:
        dq item_edit_0, undo_edit
        dq item_edit_1, redo_edit
        dq item_edit_2, cut_selection
        dq item_edit_3, copy_selection
        dq item_edit_4, paste_selection
        dq item_edit_5, select_all
actions_search:
        dq item_search_0, find_prompt
        dq item_search_1, find_command
        dq item_search_2, replace_prompt
        dq item_search_3, goto_prompt
        dq item_search_4, toggle_bookmark
        dq item_search_5, goto_bookmark
if ~ defined TEXTEDIT
        dq item_search_6, previous_bookmark
        dq item_search_7, previous_match
end if
actions_encoding:
        dq item_encoding_0, set_lf
        dq item_encoding_1, set_crlf
        dq item_encoding_2, set_cr
if ~ defined TEXTEDIT
        dq item_encoding_3, set_utf8bom
        dq item_encoding_4, set_utf8
        dq item_encoding_5, set_cp866
        dq item_encoding_6, set_cp1251
        dq item_encoding_7, read_cp1251
        dq item_encoding_8, read_cp866
        dq item_encoding_9, read_utf8
end if
actions_view:
        dq item_view_0, toggle_numbers
actions_language:
        dq item_language_0, lang_plain
        dq item_language_1, lang_fasm
        dq item_language_2, lang_c
actions_program:
        dq item_program_0, program_prompt
actions_tools:
        dq item_tools_0, duplicate_line
        dq item_tools_1, upper_selection
        dq item_tools_2, lower_selection
if ~ defined TEXTEDIT
        dq item_tools_3, block_up
        dq item_tools_4, block_down
        dq item_tools_5, block_indent
        dq item_tools_6, block_outdent
end if
actions_options:
        dq item_options_0, toggle_indent
if ~ defined TEXTEDIT
        dq item_options_1, toggle_brackets
        dq item_options_2, toggle_trim
        dq item_options_3, toggle_numbers
assert $-actions_options = OPTION_COUNT*16
end if

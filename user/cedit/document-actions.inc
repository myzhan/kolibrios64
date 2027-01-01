; Native CEdit only. Match Document.ob07.in's pointer-sized tab header.
assert t_buf = 0 & t_history = 8 & t_undo = 16 & t_redo_end = 20
assert t_saved = 24 & t_len = 28 & t_pos = 32 & t_anchor = 36
assert t_marks = 4200 & t_slots = 48 & t_dirty = 53 & t_utf8 = 55
assert t_source = 58 & t_pages = 72 & CLIP_CP1251 = 2
assert DOC_CAP = 320*1024 & HISTORY_HEADER = 36 & HISTORY_CAP = 2*DOC_CAP+40+32*8

; The OB07 compiler's SysV entry expects a 16-byte aligned caller.
macro document_call target
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        mov     rax,rsp
        and     rsp,-16
        sub     rsp,16
        mov     [rsp],rax
        call    target
        mov     rsp,[rsp]
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
end macro

; RBP identifies the active tab. Keep the clipboard, input and search
; parameters live across this call. Return start in EAX and end in EDX.
select_span:
        push    rdi
        push    rsi
        push    rcx
        push    r8
        push    r9
        push    r10
        push    r11
        mov     rdi,rbp
        document_call cedit_span
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rcx
        pop     rsi
        pop     rdi
        mov     rdx,rax
        shr     rdx,32
        mov     eax,eax
        ret

; EAX..EDX is replaced by ECX bytes at RSI. Undo/redo, case changes and
; ordinary edits splice the line vector inside the same OB07 commit.
replace_range:
        mov     r8,rsi
        mov     r9d,ecx
        mov     ecx,edx
        mov     edx,eax
        xor     esi,esi
.commit:
        call    document_action
        test    rax,rax
        jz      .out
        js      .full
        mov     dword [goal_col],-1
        mov     qword [status],0
        ret
.full:
        lea     rax,[full_text]
        mov     [status],rax
.out:
        ret

swap_history:
        movzx   esi,al
        jmp     replace_range.commit
upper_selection:
        mov     esi,8
        jmp     case_selection
lower_selection:
        mov     esi,9
case_selection:
        test    byte [mods],12
        jnz     .convert
        mov     eax,[rbp+t_pos]
        cmp     eax,[rbp+t_anchor]
        je      ignore_key              ; toolbar and menu require a selection
.convert:
        mov     rdx,[scratch]
        jmp     replace_range.commit

previous_char:
        mov     edx,eax
        mov     esi,3
        jmp     document_action
move_right:
        mov     esi,4
        jmp     document_move
word_left:
        mov     esi,5
        jmp     document_move
word_right:
        mov     esi,6
        jmp     document_move
select_word:
        mov     qword [status],0
        mov     dword [goal_col],-1
        mov     esi,7
        jmp     document_action
document_move:
        call    document_action
        jmp     move_to
set_position:
        mov     qword [status],0
        mov     edx,eax
        mov     ecx,[mods]
        and     ecx,3
        mov     esi,10
document_action:
        mov     rdi,rbp
        document_call cedit_document
        ret

enter_newline:
        mov     esi,12
        jmp     edit_document_key
erase_back:
        mov     esi,13
        jmp     edit_document_key
erase_forward:
        mov     esi,14
        jmp     edit_document_key
duplicate_line:
        mov     esi,15
        jmp     edit_document_key
delete_line:
        mov     esi,16
edit_document_key:
        mov     rdx,[scratch]
        movzx   ecx,byte [autoindent]
        jmp     replace_range.commit
select_all:
        mov     qword [status],0
        mov     esi,17
        jmp     document_action

; Encodings.ob07 numbers 0,1,2,3 map to clipboard tags 1,2,0,0.
macro document_clip_page target
        local done
        movzx   target,byte [rbp+t_source]
        inc     target
        cmp     target,CLIP_CP1251
        jbe     done
        xor     target,target
done:
end macro

; One WCHAR and two dwords per input byte plus the final offset and
; terminator. The bitmap is below scratch and survives heap resizes.
search_space:
        imul    esi,[rbp+t_len],10
        add     esi,STORE_BYTES+8
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        ret

assert highlight_len = line_vector+36 & highlight_bits = line_vector+40
assert highlight_tag = line_vector+48 & highlight_count = line_vector+52 & highlight_key = line_vector+56
; CEdit.draw shows the current query while typing. Outside Find, preview
; whole selected words without overwriting the explicit F3 query.
preview_matches:
        mov     dword [paint_matches],0
        mov     eax,[mode]
        lea     r12,[input_text]
        cmp     eax,M_FIND
        je      .explicit
        cmp     eax,M_REPLACE
        je      .explicit
        lea     r12,[draft_find]
        cmp     eax,M_REPLACE+5
        je      .explicit
        cmp     eax,M_GOTO
        je      .explicit
        lea     r12,[search_text]
        cmp     byte [search_hidden],0
        jne     .explicit
        lea     rax,[search_message]
        cmp     [status],rax
        je      .explicit
        mov     eax,[sel_start]
        cmp     eax,[sel_end]
        je      .out
        mov     r13d,4
        jmp     .lookup
.explicit:
        mov     r13d,3
.lookup:
        xor     r8d,r8d
        call    .preview
        cmp     rax,-2
        jne     .done
        call    search_space
        js      .out
        mov     r8,[scratch]
        call    .preview
.done:
        test    rax,rax
        setg    byte [paint_matches]
.out:
        ret
.preview:
        mov     rdi,rbp
        mov     esi,r13d
        movzx   edx,byte [search_flags]
        mov     rcx,r12
        document_call cedit_search
        ret

; The query and dialog value stay UTF-8 across tabs. SearchDocument
; receives one contiguous pair with a native replacement at +128.
assert search_value = search_text + 128
previous_match:
        mov     r14d,8
        xor     ebx,ebx
        jmp     run_search
find_command:
        xor     ebx,ebx
        jmp     search_command
replace_command:
        mov     ebx,1
        test    byte [mods],12       ; Ctrl+Enter in Replace with
        jz      search_command
        inc     ebx
search_command:
        xor     r14d,r14d
        test    byte [mods],3
        jz      run_search
        mov     r14d,8
run_search:
        cmp     byte [search_text],0
        je      find_prompt
        mov     byte [search_value],0
        test    ebx,ebx
        jz      .workspace
        lea     rsi,[replace_text]
        lea     rdi,[search_value]
        mov     ecx,127
        call    copy_bounded_text
        cmp     byte [rbp+t_utf8],0
        jne     .workspace
        lea     rsi,[search_value]
        mov     rdi,[scratch]
        mov     r10d,127
        document_clip_page r8d
        mov     r9d,CLIP_UTF8
        call    clipboard_convert
        jc      .encoding
        lea     rdi,[search_value]
        mov     byte [rdi+rax],0
.workspace:
        call    search_space
        js      .memory
        mov     rdi,rbp
        mov     esi,ebx
        movzx   edx,byte [search_flags]
        or      edx,r14d
        lea     rcx,[search_text]
        mov     r8,[scratch]
        document_call cedit_search
        test    rax,rax
        js      replace_range.full
        jz      .missing
        mov     dword [goal_col],-1
        mov     qword [status],0
        test    ebx,ebx
        jnz     .changed
        ; Text.findNext returns the match number and total in RAX.
        mov     rbx,rax
        shr     rbx,32
        mov     eax,eax
        lea     rdi,[search_message]
        call    format_decimal
        mov     byte [rdi-1],'/'
        mov     rax,rbx
        call    format_decimal
        lea     rax,[search_message]
        mov     [status],rax
        jmp     show_match
.changed:
        cmp     ebx,2
        jne     .out
        lea     rdi,[search_message]
        mov     rdx,'Replaced'
        mov     [rdi],rdx
        mov     word [rdi+8],': '
        add     rdi,10
        call    format_decimal
        lea     rax,[search_message]
        mov     [status],rax
        ret
.missing:
        lea     rax,[not_found]
        jmp     .message
.encoding:
        lea     rax,[replace_encoding_error]
        jmp     .message
.memory:
        lea     rax,[search_memory_error]
.message:
        mov     [status],rax
.out:
        ret

; Copy a selected, tab-free line into the prompt without changing the
; previous query if the user cancels. Let the platform convert the native page.
search_prompt:
        mov     ebx,eax
        lea     rdx,[clipboard]
        mov     esi,18
        call    document_action
        test    eax,eax
        jz      .previous
        lea     rsi,[clipboard]
        mov     rdi,[scratch]
        mov     r10d,127
        document_clip_page r9d
        mov     r8d,CLIP_UTF8
        call    clipboard_convert
        jc      .previous
        lea     rsi,[clipboard]
        mov     byte [rsi+rax],0
        jmp     .show
.previous:
        lea     rsi,[search_text]
.show:
        mov     eax,ebx
begin_panel:
        call    start_prompt
        mov     edx,255
        jmp     panel_event

assert replace_text = search_text+256 & draft_find = search_text+384
assert draft_replace = search_text+512 & draft_goto = search_text+640
assert search_flags = search_text+768 & search_hidden = search_text+769 & search_replace = search_text+770
assert M_FIND = 3 & M_REPLACE = 4 & M_GOTO = 5

; Key 255 initializes the drafts. PanelKey owns field transitions and
; returns a mode or an action. Leave ordinary typing to the UTF-8 widget.
panel_event:
        movzx   edx,dl
        mov     dh,byte [mode]
        mov     eax,[mods]
        shl     eax,16
        or      edx,eax
        mov     rdi,rbp
        mov     esi,5
        lea     rcx,[search_text]
        lea     r8,[input_text]
        document_call cedit_search
        ret

panel_key:
        push    rax
        push    rdx
        call    panel_event
        mov     ecx,eax
        pop     rdx
        pop     rax
        test    ecx,ecx
        jz      prompt_key.panel_input
        cmp     ecx,1
        je      .out
        cmp     ecx,10
        je      find_command             ; F3 keeps the editor field active
        mov     qword [status],0
        mov     dword [mode],0
        cmp     ecx,2
        je      .out
        cmp     ecx,11
        je      find_command
        cmp     ecx,12
        je      replace_command
        lea     rsi,[input_text]
        cmp     ecx,13
        je      goto_document
        mov     eax,ecx
        jmp     start_prompt
.out:
        ret

; Reuse PanelKey for pointer clicks on the three prompt checkboxes.
panel_click:
        sub     esi,EDIT_BOTTOM-51
        cmp     esi,16
        jae     .out
        cmp     edi,237
        jb      .out
        mov     edx,64
        cmp     edi,325
        jb      panel_key
        cmp     edi,337
        jb      .out
        mov     edx,62
        cmp     edi,425
        jb      panel_key
        sub     edi,476
        cmp     edi,136
        jae     .out
        mov     edx,63
        jmp     panel_key
.out:
        ret

; Ctrl+V for both fields. Accept a complete single line only, never
; truncate a UTF-8 sequence or insert a partial oversized paste.
search_paste:
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .invalid
        lea     rsi,[rax-1]
        mov     r8,rdx
        lea     rdx,[clipboard]
        mov     r10d,128
        call    clipboard_read_snapshot
        test    rax,rax
        jle     .invalid
        cmp     edx,CLIPBOARD_TEXT
        jne     .invalid
        lea     rsi,[clipboard]
        cmp     byte [rsi+rax-1],0
        jne     .convert
        dec     eax
.convert:
        mov     rdi,[scratch]
        mov     r10d,127
        mov     r8d,CLIP_UTF8
        call    clipboard_convert
        jc      .invalid
        mov     ebx,eax
        mov     ecx,eax
        lea     rsi,[clipboard]
        call    utf8_validate
        test    eax,eax
        jnz     .invalid
        lea     rsi,[clipboard]
        xor     ecx,ecx
.check:
        cmp     ecx,ebx
        jae     .append
        cmp     byte [rsi+rcx],32
        jb      .invalid
        inc     ecx
        jmp     .check
.append:
        xor     eax,eax
        cmp     byte [input_select],0
        jne     .size
        mov     eax,[input_len]
.size:
        add     ebx,eax
        cmp     ebx,127
        ja      .invalid
        lea     rdi,[input_text]
        add     rdi,rax
        rep     movsb
        mov     byte [rdi],0
        mov     [input_len],ebx
        mov     byte [input_select],0
        mov     qword [status],0
        ret
.invalid:
        lea     rax,[paste_search_error]
        mov     [status],rax
        ret

replace_encoding_error db 'Replacement unavailable in this encoding.',0
search_memory_error db 'Not enough memory for search.',0
paste_search_error db 'Paste one line of up to 127 UTF-8 bytes.',0

; One active, dense vector of line start offsets. Navigation and edits
; share the same descriptor, so only activation needs a complete scan.
assert t_top = 40 & t_left = 44 & t_view = 64
assert line_count = line_vector+8 & row = line_vector+12
assert column = line_vector+16 & goal_col = line_vector+20
assert count_anchor = line_vector+24 & count_caret = line_vector+28 & count_chars = line_vector+32
assert VISIBLE_COLS > 0 & VISIBLE_ROWS > 0
index_document:
        xor     esi,esi
        lea     rdx,[line_vector]
        jmp     navigate_document
locate_cursor:
        mov     rbp,[active]
        mov     esi,1
        jmp     navigate_document
line_start:
        mov     edx,eax
        mov     esi,2
        jmp     navigate_document
assert selection_pending = selection_active+4 & selection_tick = selection_active+8
assert selection_start = selection_active+16 & selection_delay = selection_active+24
assert selection_first = selection_active+32 & selection_last = selection_active+40
assert selection_x = selection_active+48 & selection_y = selection_active+52
assert selection_repeat = selection_active+56
mouse_document:
        mov     qword [status],0
        mov     [selection_x],edi
        mov     [selection_y],esi
        mov     eax,[selection_match]
        mov     [selection_pending],eax
        mov     rax,[tab_tick]
        mov     [selection_tick],rax
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,POINTER_DOUBLE_CLICK
        mov     rdx,-1
        mov     eax,SYS_SYSTEM
        syscall
        mov     [selection_delay],rax
        xor     ecx,ecx                 ; first or second press
        jmp     mouse_sample
track_document:
        mov     [selection_tick],r8
        test    rax,rax
        js      .outside
        movzx   edi,ax
        shr     eax,16
        mov     esi,eax
        jmp     .point
.outside:
        ; POLL_CLIENT reports -1 outside the window. 37.1 supplies signed
        ; displayed coordinates without consuming a new click. Convert
        ; back to the same native canvas grid in a maximized window too.
        mov     edi,SYSTEM_POINTER_CLIENT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .cancel
        mov     r9d,edx
        movsx   esi,ax
        sar     eax,16
        imul    eax,CLIENT_W
        movzx   ecx,r8w
        cdq
        idiv    ecx
        mov     edi,eax
        imul    eax,esi,CLIENT_H
        shr     r8d,16
        cdq
        idiv    r8d
        mov     esi,eax
        mov     edx,r9d
.point:
        sub     edi,GUTTER
        sub     esi,EDIT_TOP
        mov     [selection_x],edi
        mov     [selection_y],esi
        mov     ecx,2                   ; release
        test    edx,1
        jz      mouse_sample
        dec     ecx                     ; held
mouse_sample:
        mov     rbp,[active]
        lea     rdx,[selection_active]
        mov     esi,3
        jmp     navigate_document
track_document.cancel:
        mov     qword [selection_active],0
        xor     eax,eax
        ret
goto_document:
        mov     rdx,rsi
        mov     esi,4
        call    navigate_document
        test    eax,eax
        jz      .invalid
        mov     qword [status],0
        ret
.invalid:
        lea     rax,[row_error]
        mov     [status],rax
        ret
row_error db 'Line outside document.',0
toggle_bookmark:
        mov     esi,6
        call    navigate_document
        test    rax,rax
        mov     eax,0
        lea     rdx,[labels_full]
        cmovs   rax,rdx
        mov     [status],rax
        ret
goto_bookmark:
        mov     r8d,[mods]
        jmp     jump_bookmark
previous_bookmark:
        mov     r8d,1
jump_bookmark:
        mov     esi,7
        mov     qword [status],0
        mov     rdi,rbp
        jmp     navigate_flags
labels_full db '32 bookmarks per tab. Remove one first.',0
show_match:
        mov     esi,5
        jmp     navigate_document
page_up:
        mov     esi,33
        jmp     navigate_document
page_down:
        mov     esi,34
        jmp     navigate_document
doc_end:
move_end:
        mov     esi,35
        jmp     navigate_document
doc_home:
move_home:
        mov     esi,36
        jmp     navigate_document
move_up:
        mov     esi,38
        jmp     navigate_document
move_down:
        mov     esi,40
navigate_document:
        cmp     esi,33
        jb      .keep
        mov     qword [status],0
.keep:
        mov     rdi,rbp
        mov     r8d,[mods]
navigate_flags:
        mov     r9d,(VISIBLE_ROWS shl 16) or VISIBLE_COLS
        document_call cedit_navigate
        ret

; File descriptors and the transactional path remain in the platform.
; CodecDocument stages all content before the first write. Search and
; file conversion can reuse the same scratch allocation between events.
assert t_eol = 54 & t_output = 56
assert CLIP_CP866 = 1
CODEC_RAW = 2*DOC_CAP+3
CODEC_REVERSE = 2600h
codec_space:
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,STORE_BYTES-DOC_CAP+CODEC_RAW+CODEC_REVERSE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        ret
codec_action:
        mov     rdi,rbp
        document_call cedit_codec
        ret

; Numbers are the original Encodings.ob07 enumeration values.
set_lf:
        mov     ecx,1
        jmp     choose_eol
set_crlf:
        xor     ecx,ecx
        jmp     choose_eol
set_cr:
        mov     ecx,2
choose_eol:
        mov     esi,4
        jmp     choose_format
set_utf8bom:
        mov     ecx,3
        jmp     choose_encoding
set_utf8:
        mov     ecx,2
        jmp     choose_encoding
set_cp1251:
        mov     ecx,1
        jmp     choose_encoding
set_cp866:
        xor     ecx,ecx
choose_encoding:
        mov     esi,5
choose_format:
        mov     qword [status],0
        jmp     codec_action

codec_error db 'Cannot encode all characters. File unchanged.',0
codec_size_error db 'Encoded text exceeds 320 KiB. File unchanged.',0

; Reinterpret raw bytes in place. The OB07 history record saves both
; the old interpretation and the old output selection for Ctrl+Z.
read_cp1251:
        mov     ecx,1
        jmp     read_as
read_cp866:
        xor     ecx,ecx
        jmp     read_as
read_utf8:
        mov     ecx,2
read_as:
        mov     esi,7
        call    codec_action
        test    rax,rax
        js      .error
        mov     qword [status],0
        mov     dword [goal_col],-1
        ret
.error:
        cmp     rax,-1
        lea     rax,[invalid_page]
        lea     rdx,[bom_page]
        cmove   rax,rdx
        mov     [status],rax
        ret

; SYS_SYSTEM returns Unicode and the original scan code independently.
; Convert complete scalars before consuming a selected span.
insert_unicode:
        xor     r8d,r8d
        call    encode_key
        test    rax,rax
        js      .invalid
        mov     ecx,eax
        jmp     insert_input
.invalid:
        lea     rax,[invalid_key]
        mov     [status],rax
        ret
prompt_unicode:
        mov     r8d,1
        call    encode_key
        test    rax,rax
        js      .out
        xor     ecx,ecx
        cmp     byte [input_select],0
        jne     .capacity
        mov     ecx,[input_len]
.capacity:
        lea     edx,[rcx+rax]
        cmp     dword [mode],M_SAVE
        je      .path
        cmp     dword [mode],10
        je      .path
        cmp     edx,127
        ja      .out
.path:
        cmp     edx,PROCESS_PATH_BYTES-1
        ja      .out
        lea     rdi,[input_text]
        add     rdi,rcx
        mov     ecx,eax
        lea     rsi,[key_input]
        rep     movsb
        mov     byte [rdi],0
        mov     [input_len],edx
        mov     byte [input_select],0
.out:
        ret
encode_key:
        mov     ecx,eax
        lea     rdx,[key_input]
        mov     esi,8
        jmp     codec_action

invalid_page db 'Invalid bytes for the selected encoding.',0
bom_page db 'BOM detected. Select the output encoding instead.',0
invalid_key db 'Character unavailable in this encoding.',0

; TabDocument owns the ordered text descriptors and the active pointer.
; Save a reference to stable slots in display order. No text is copied
; when closing a tab or appending into a recycled workspace slice.
assert TABS = 32 & TAB_BYTES = 4464 & t_name = 80 & PROCESS_PATH_BYTES = 4096
assert SLOT_BYTES = 241*4096 & CLIENT_W = 656
assert t_tab_x = 4328 & t_tab_pixels = 4332 & t_close_x = 4336 & t_caption = 4341
assert t_used = 52 & tab_count = active+8 & tab_current = active+12 & tab_order = active+16
assert tab_first = active+272 & tab_limit = active+276 & tab_arrows = active+280
assert tab_pending = active+284 & tab_last_xy = active+288 & tab_last_tick = active+296
assert tab_tick = active+304 & tab_delay = active+312
assert tab_release = active+320 & tab_untitled = active+328
new_tab:
        xor     esi,esi
        jmp     tab_action
next_tab:
        mov     esi,3
        jmp     tab_action
refresh_tab:
        mov     esi,7
        jmp     run_tabs
click_tab:
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,POINTER_DOUBLE_CLICK
        mov     rdx,-1
        mov     eax,SYS_SYSTEM
        syscall
        mov     [tab_delay],rax
        mov     edx,[tab_xy]
        mov     esi,4
        test    dword [tab_button],POLL_MIDDLE_PRESS
        jz      tab_action
        mov     esi,8
        jmp     tab_action
close_tab:
        mov     esi,5
        jmp     tab_action
close_current:
        mov     esi,6
tab_action:
        call    run_tabs
        test    rax,rax
        jz      .noop
        cmp     rax,-3
        je      exit_app
        cmp     rax,-1
        je      .limit
        mov     rbp,[active]
        cmp     rax,-2
        jne     activate_tab
        call    activate_tab
        mov     eax,M_DISCARD
        lea     rsi,[empty]
        jmp     start_prompt
.limit:
        lea     rax,[tabs_full]
        mov     [status],rax
        stc
        ret
.noop:
        clc
        ret
run_tabs:
        lea     rdi,[active]
        lea     rcx,[tabs]
        lea     r8,[clip_cp866_map]
        mov     r9,[doc_store]
        document_call cedit_tabs
        mov     rdx,[tab_release]
        test    rdx,rdx
        jz      .out
        ; Release just the closed slot's physical pages. A failure to
        ; reclaim memory is harmless, NewText resets all metadata.
        push    rax
        mov     rsi,[doc_store]
        sub     rdx,rsi
        mov     r10d,SLOT_BYTES
        mov     edi,PROCESS_BLOCK_DECOMMIT
        mov     eax,10
        syscall
        pop     rax
.out:
        ret

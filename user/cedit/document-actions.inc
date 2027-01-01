; Native CEdit only. Match Document.ob07.in's pointer-sized tab header.
assert t_buf = 0 & t_history = 8 & t_undo = 16 & t_redo_end = 20
assert t_saved = 24 & t_len = 28 & t_pos = 32 & t_anchor = 36
assert t_bookmark = 48 & t_dirty = 53 & t_utf8 = 55
assert DOC_CAP = 320*1024 & HISTORY_HEADER = 40 & HISTORY_CAP = 2*DOC_CAP+44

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
; ordinary edits only refresh the sparse line index on a successful commit.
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
        jmp     index_document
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
        mov     dword [goal_col],-1
        mov     esi,7
        jmp     document_action
move_home:
        mov     eax,[row]
        call    line_start
        mov     edx,eax
        mov     esi,11
document_move:
        call    document_action
        jmp     move_to
set_position:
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
        mov     esi,17
        jmp     document_action

; The query and dialog value stay UTF-8 across tabs. SearchDocument
; receives one contiguous pair with a native replacement at +128.
assert search_value = search_text + 128
find_command:
        xor     ebx,ebx
        jmp     search_command
replace_command:
        mov     ebx,1
        test    byte [mods],12       ; Ctrl+Enter in Replace with
        jz      search_command
        inc     ebx
search_command:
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
        mov     r8d,CLIP_CP866
        mov     r9d,CLIP_UTF8
        call    clipboard_convert
        jc      .encoding
        lea     rdi,[search_value]
        mov     byte [rdi+rax],0
.workspace:
        ; Allocate on demand. One WCHAR and two dwords per input byte,
        ; plus a terminator and a final offset. No retained heap pointers.
        imul    esi,[rbp+t_len],10
        add     esi,STORE_BYTES+8
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .memory
        mov     rdi,rbp
        mov     esi,ebx
        movzx   edx,byte [search_flags]
        test    byte [mods],3
        jz      .forward
        or      edx,1
.forward:
        lea     rcx,[search_text]
        mov     r8,[scratch]
        lea     r9,[clip_cp866_map]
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
        ret
.changed:
        cmp     ebx,2
        jne     index_document
        lea     rdi,[search_message]
        mov     rdx,'Replaced'
        mov     [rdi],rdx
        mov     word [rdi+8],': '
        add     rdi,10
        call    format_decimal
        lea     rax,[search_message]
        mov     [status],rax
        jmp     index_document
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
; previous query if the user cancels. Let the platform convert CP866.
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
        xor     r9d,r9d
        cmp     byte [rbp+t_utf8],0
        sete    r9b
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
        jmp     start_prompt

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

replace_encoding_error db 'Replacement not available in CP866.',0
search_memory_error db 'Not enough memory for search.',0
paste_search_error db 'Paste one line of up to 127 UTF-8 bytes.',0

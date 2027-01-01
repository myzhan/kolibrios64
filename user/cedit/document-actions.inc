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

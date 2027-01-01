; Tab documents use disjoint fixed slices of the process's private workspace.
if defined TEXTEDIT
new_tab:
        lea     rbp, [tabs]
        xor     eax, eax
.next:
        cmp     byte [rbp+t_used], 0
        je      .init
        add     rbp, TAB_BYTES
        inc     eax
        cmp     eax, TABS
        jb      .next
        lea     rax, [tabs_full]
        mov     [status], rax
        stc
        ret
.init:
        mov     edx, eax
        imul    edx, DOC_CAP
        add     rdx, [doc_store]
        imul    eax, HISTORY_CAP
        add     rax, [undo_buf]
        mov     r8, rax
        mov     rdi, rbp
        mov     ecx, TAB_BYTES/8
        xor     eax, eax
        rep stosq
        mov     [rbp+t_buf], rdx
        mov     [rbp+t_history], r8
        mov     byte [rbp+t_used], 1
        mov     byte [rbp+t_utf8], 1
        mov     dword [rbp+t_bookmark], -1
        inc     dword [tab_count]
end if
activate_tab:
if defined TEXTEDIT
        mov     [active], rbp
end if
        mov     dword [goal_col], -1
        mov     qword [status], 0
        call    index_document
        clc
        ret

; Load before allocating/replacing a tab so a failed read preserves the session.
load_document:
if ~ defined TEXTEDIT
        ; Reopening the same path must preserve edits, even when the
        ; backing file changed or the last free slot is already in use.
        mov     esi,2
        lea     rdx,[name_path]
        call    run_tabs
        mov     rbp,[active]
        test    rax,rax
        jnz     activate_tab
        call    codec_space
        js      .io
end if
        lea     rdi, [name_path]
        mov     rsi, [scratch]
if defined TEXTEDIT
        mov     edx, DOC_CAP
else
        mov     edx,CODEC_RAW
end if
        call    load_bounded
        test    rax, rax
        js      .io
        xor     r9d, r9d
.from_buffer:
if defined TEXTEDIT
        mov     r15d, r9d
        mov     r14d, eax
        mov     rdi, [scratch]
        mov     ecx, eax
        xor     eax, eax
        test    ecx, ecx
        jz      .text
        repne scasb
        je      .binary
else
        mov     ecx,eax
        mov     r8d,r9d
        mov     rdx,[scratch]
        xor     esi,esi
        call    codec_action
        cmp     rax,-2
        je      .binary
        test    rax,rax
        js      .io
        mov     r14,rax
end if
.text:
if defined TEXTEDIT
        mov     rbp, [active]
        cmp     dword [rbp+t_len], 0
        jne     .new
        cmp     byte [rbp+t_dirty], 0
        jne     .new
        cmp     byte [rbp+t_name], 0
        je      .load
.new:
        push    r14
        call    new_tab
        pop     r14
        jc      .out
.load:
else
        mov     esi,1
        call    run_tabs
        test    rax,rax
        jns     .attach
        lea     rax,[tabs_full]
        jmp     .status
.attach:
        mov     rbp,rax
end if
        lea     rsi, [name_path]
        lea     rdi, [rbp+t_name]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        call    detect_language
if defined TEXTEDIT
        mov     rsi, [scratch]
        mov     ecx, r14d
        call    utf8_validate
        cmp     r15d, CLIP_CP866
        jne     .detect
        mov     eax, -1
.detect:
        test    eax, eax
        sete    byte [rbp+t_utf8]
        mov     rsi, [scratch]
        lea     rdx, [rsi+r14]
        cmp     byte [rbp+t_utf8], 0
        je      .no_bom
        cmp     r14d, 3
        jb      .no_bom
        cmp     word [rsi], 0xbbef
        jne     .no_bom
        cmp     byte [rsi+2], 0xbf
        jne     .no_bom
        add     rsi, 3
        mov     byte [rbp+t_bom], 1
.no_bom:
        mov     rdi, [rbp+t_buf]
        mov     ecx, -1                   ; first encountered newline style
.copy:
        cmp     rsi, rdx
        jae     .copied
        lodsb
        cmp     al, 10
        je      .lf
        cmp     al, 13
        jne     .byte
        mov     r8d, 2
        cmp     rsi, rdx
        jae     .newline
        cmp     byte [rsi], 10
        jne     .newline
        inc     rsi
        mov     r8d, 1
        jmp     .newline
.lf:
        xor     r8d, r8d
.newline:
        test    ecx, ecx
        cmovs   ecx, r8d
        mov     al, 10
.byte:
        stosb
        jmp     .copy
.copied:
        sub     rdi, [rbp+t_buf]
        mov     [rbp+t_len], edi
        test    ecx, ecx
        js      .ready
        mov     [rbp+t_eol], cl
.ready:
else
        mov     esi,1
        mov     rdx,[scratch]
        mov     rcx,r14
        call    codec_action
        call    refresh_tab
end if
        jmp     activate_tab
.io:
        lea     rax, [load_error]
        jmp     .status
.binary:
        lea     rax, [invalid_text]
.status:
        mov     [status], rax
.out:
        ret

; Convert internal LF to the selected on-disk EOL in bounded batches.
save_document:
if ~ defined TEXTEDIT
        call    codec_space
        js      .error
        mov     esi,2
        mov     rdx,[scratch]
        movzx   ecx,byte [trim_space]
        call    codec_action
        test    rax,rax
        js      .encoding_error
        mov     r12,[scratch]
        lea     r13,[r12+rax]
end if
        lea     rsi, [name_path]
        mov     edi, 6
        xor     edx, edx
        mov     eax, 11
        syscall
        test    rax, rax
        jnz     .error
if defined TEXTEDIT
        mov     r12, [rbp+t_buf]
        mov     r13d, [rbp+t_len]
        add     r13, r12
        cmp     byte [rbp+t_bom], 0
        je      .chunk
        lea     rdi, [save_bytes]
        lea     r14, [rdi+4095]
        mov     eax, 0xbfbbef
        stosw
        shr     eax, 16
        stosb
        jmp     .copy
.chunk:
        lea     rdi, [save_bytes]
        lea     r14, [rdi+4095]
.copy:
        cmp     r12, r13
        je      .flush
        mov     al, [r12]
        inc     r12
        cmp     al, 10
        jne     .byte
        cmp     byte [rbp+t_eol], 0
        je      .byte
        mov     al, 13
        cmp     byte [rbp+t_eol], 2
        je      .byte
        stosb
        mov     al, 10
.byte:
        stosb
        cmp     rdi, r14
        jb      .copy
.flush:
        lea     rsi, [save_bytes]
        mov     rdx, rdi
        sub     rdx, rsi
        jz      .commit
else
.chunk:
        mov     rsi,r12
        mov     rdx,r13
        sub     rdx,r12
        jz      .commit
        mov     eax,4096
        cmp     rdx,rax
        cmova   rdx,rax
        add     r12,rdx
end if
        mov     edi, 7
        mov     eax, 11
        syscall
        test    rax, rax
        jnz     .abort
        cmp     r12, r13
        jb      .chunk
.commit:
        mov     edi, 8
        mov     eax, 11
        syscall
        test    rax, rax
        jnz     .abort
if defined TEXTEDIT
        ; Keep a manually selected syntax when saving to the same path.
        lea     rsi,[name_path]
        lea     rdi,[rbp+t_name]
.same:
        lodsb
        scasb
        jne     .rename
        test    al,al
        jnz     .same
        jmp     .saved
.rename:
end if
        lea     rsi, [name_path]
        lea     rdi, [rbp+t_name]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
if defined TEXTEDIT
        call    detect_language
.saved:
        mov     byte [rbp+t_dirty], 0
        mov     eax, [rbp+t_undo]
        mov     [rbp+t_saved], eax
else
        mov     esi,3
        call    codec_action
        call    refresh_tab
end if
        lea     rax, [saved_text]
        mov     [status], rax
        ret
if ~ defined TEXTEDIT
.encoding_error:
        cmp     rax,-1
        lea     rax,[codec_error]
        lea     rdx,[codec_size_error]
        cmove   rax,rdx
        mov     [status],rax
        ret
end if
.abort:
        mov     edi, 9
        mov     eax, 11
        syscall
.error:
        lea     rax, [save_error]
        mov     [status], rax
        ret

if defined TEXTEDIT
; T_EDIT indexes every 64th logical line, including empty final lines.
index_document:
        mov     byte [te_dirty],1
        mov     rsi, [rbp+t_buf]
        mov     rdi, rsi
        mov     ecx, [rbp+t_len]
        lea     r8, [sparse]
        mov     dword [r8], 0
        xor     edx, edx
        mov     r9d, 1
        mov     al, 10
.scan:
        test    ecx, ecx
        jz      .done
        repne scasb
        jne     .done
        inc     edx
        test    dl, 63
        jnz     .scan
        mov     r10, rdi
        sub     r10, rsi
        mov     [r8+r9*4], r10d
        inc     r9d
        jmp     .scan
.done:
        inc     edx
        mov     [line_count], edx
        mov     [block_count], r9d
        ret

; EAX zero-based line -> EAX byte position. Bounded at the document end.
line_start:
        cmp     eax, [line_count]
        jae     .eof
        mov     edx, eax
        shr     eax, 6
        lea     r8, [sparse]
        mov     eax, [r8+rax*4]
        and     edx, 63
        jz      .out
        mov     r8, [rbp+t_buf]
        lea     rdi, [r8+rax]
        mov     ecx, [rbp+t_len]
        sub     ecx, eax
        mov     al, 10
.next:
        repne scasb
        dec     edx
        jnz     .next
        mov     rax, rdi
        sub     rax, r8
.out:
        ret
.eof:
        mov     eax, [rbp+t_len]
        ret

end if
; Renderer step. Document navigation has its own OB07 scalar walker.
; EAX byte offset -> next scalar and next tab-expanded column in EDX.
step_char:
        mov     r8, [rbp+t_buf]
        cmp     byte [r8+rax], 9
        jne     .glyph
        or      edx, 3
.glyph:
        inc     edx
        inc     eax
        cmp     byte [rbp+t_utf8], 0
        je      .out
.next:
        cmp     eax, [rbp+t_len]
        jae     .out
        mov     cl, [r8+rax]
        and     cl, 0xc0
        cmp     cl, 0x80
        jne     .out
        inc     eax
        jmp     .next
.out:
        ret

if defined TEXTEDIT
; Current byte offset to logical line and display column, then scroll into view.
locate_cursor:
        mov     rbp, [active]
        mov     r10d, [rbp+t_pos]
        lea     rsi, [sparse]
        xor     edi, edi
        mov     ecx, [block_count]
.find:
        lea     eax, [rcx+rdi]
        shr     eax, 1
        cmp     eax, edi
        je      .block
        cmp     [rsi+rax*4], r10d
        cmovbe  edi, eax
        cmova   ecx, eax
        jmp     .find
.block:
        mov     eax, [rsi+rdi*4]
        shl     edi, 6
        mov     rsi, [rbp+t_buf]
        add     rsi, rax
        mov     r8, rsi
        mov     ecx, r10d
        sub     ecx, eax
.rows:
        test    ecx, ecx
        jz      .columns
        lodsb
        cmp     al, 10
        jne     .advance
        inc     edi
        mov     r8, rsi
.advance:
        dec     ecx
        jmp     .rows
.columns:
        mov     [row], edi
        mov     rax, r8
        sub     rax, [rbp+t_buf]
        xor     edx, edx
.col:
        cmp     eax, r10d
        jae     .visible
        call    step_char
        jmp     .col
.visible:
        mov     [column], edx
        mov     ecx, [rbp+t_top]
        cmp     ecx, edi
        cmova   ecx, edi
        lea     eax, [rdi-VISIBLE_ROWS+1]
        cmp     eax, ecx
        cmovg   ecx, eax
        mov     [rbp+t_top], ecx
        mov     ecx, [rbp+t_left]
        cmp     ecx, edx
        cmova   ecx, edx
        lea     eax, [rdx-VISIBLE_COLS+1]
        cmp     eax, ecx
        cmovg   ecx, eax
        mov     [rbp+t_left], ecx
        ret

; EAX row and EDI desired column -> EAX insertion offset (clamped).
at_column:
        push    rdi
        call    line_start
        pop     rdi
        xor     edx, edx
.next:
        cmp     edx, edi
        jae     .out
        cmp     eax, [rbp+t_len]
        jae     .out
        mov     r8, [rbp+t_buf]
        cmp     byte [r8+rax], 10
        je      .out
        call    step_char
        jmp     .next
.out:
        ret

; T_EDIT retains its original 32-byte change log and edit routines.
select_span:
        mov     eax, [rbp+t_pos]
        mov     edx, [rbp+t_anchor]
        cmp     eax, edx
        jbe     .out
        xchg    eax, edx
.out:
        ret


; Variable-length undo records hold only replaced and inserted bytes. Each
; tab owns its own history. Evict complete oldest records when space is low.
; R12 start, R13 end, R14 replacement, R15 length; preserve all four and RBX.
record_edit:
        mov     r8d, r13d
        sub     r8d, r12d
        lea     r9d, [r8+r15+HISTORY_HEADER+4]
        mov     eax, [rbp+t_undo]
        cmp     [rbp+t_saved], eax
        jle     .space
        mov     dword [rbp+t_saved], -1
.space:
        cmp     r9d, HISTORY_CAP
        jbe     .fit
        mov     dword [rbp+t_saved], -1
        mov     dword [rbp+t_undo], 0
        mov     dword [rbp+t_redo_end], 0
        ret
.fit:
        mov     rdi, [rbp+t_history]
        xor     edx, edx
.evict:
        lea     ecx, [rax+r9]
        cmp     ecx, HISTORY_CAP
        jbe     .keep
        mov     ecx, [rdi+rdx]
        add     edx, ecx
        sub     eax, ecx
        jmp     .evict
.keep:
        test    edx, edx
        jz      .record
        lea     rsi, [rdi+rdx]
        mov     ecx, eax
        rep movsb
        mov     ecx, -1
        sub     [rbp+t_saved], edx
        jns     .record
        mov     [rbp+t_saved], ecx
.record:
        mov     rdi, [rbp+t_history]
        add     rdi, rax
        add     eax, r9d
        mov     [rbp+t_undo], eax
        mov     [rbp+t_redo_end], eax
        mov     [rdi], r9d
        mov     [rdi+4], r12d
        mov     [rdi+8], r8d
        mov     [rdi+12], r15d
        mov     eax, [rbp+t_pos]
        mov     [rdi+16], eax
        mov     eax, [rbp+t_anchor]
        mov     [rdi+20], eax
        lea     eax, [r12+r15]
        mov     [rdi+24], eax
        mov     [rdi+28], eax
        add     rdi, HISTORY_HEADER
        mov     ecx, r8d
        mov     rsi, [rbp+t_buf]
        add     rsi, r12
        rep movsb
        mov     rsi, r14
        mov     ecx, r15d
        rep movsb
        mov     [rdi], r9d
        ret

swap_history:
        mov     ecx, [rbp+t_undo]
        mov     rdi, [rbp+t_history]
        add     rdi, rcx
        cmp     al, 1
        jne     .redo
        test    ecx, ecx
        jz      .out
        mov     eax, [rdi-4]
        sub     rdi, rax
        sub     [rbp+t_undo], eax
        mov     r12d, [rdi+4]
        mov     r13d, [rdi+12]
        mov     r15d, [rdi+8]
        lea     r14, [rdi+HISTORY_HEADER]
        mov     r10, [rdi+16]
        jmp     .apply
.redo:
        cmp     ecx, [rbp+t_redo_end]
        jae     .out
        mov     eax, [rdi]
        add     [rbp+t_undo], eax
        mov     r12d, [rdi+4]
        mov     r13d, [rdi+8]
        mov     r15d, [rdi+12]
        lea     r14, [rdi+r13+HISTORY_HEADER]
        mov     r10, [rdi+24]
.apply:
        add     r13d, r12d
        mov     ebx, [rbp+t_len]
        sub     ebx, r13d
        push    r10
        call    replace_range.raw
        pop     r10
        mov     qword [rbp+t_pos], r10
        mov     eax, [rbp+t_undo]
        cmp     eax, [rbp+t_saved]
        setne   byte [rbp+t_dirty]
.out:
        ret
end if

; RAX = packed client coordinates. Return a byte offset. A press must
; begin inside the editor; a drag can continue across its inner margins.
pointer_offset:
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, EDIT_Y
        mov     esi, [visible_rows]
        imul    esi, [line_height]
        cmp     byte [dragging], 0
        jne     .clamp_row
        cmp     eax, esi
        jae     .outside
        cmp     ecx, 8
        jb      .outside
        cmp     ecx, 632
        jae     .outside
.clamp_row:
        xor     edx, edx
        test    eax, eax
        cmovs   eax, edx
        dec     esi
        cmp     eax, esi
        cmova   eax, esi
        div     dword [line_height]
        add     eax, [page_row]
        mov     edx, [row_count]
        dec     edx
        cmp     eax, edx
        cmova   eax, edx
        mov     r9d, eax
        xor     edx, edx
        mov     eax, [cell_width]
        shr     eax, 1
        add     ecx, eax
        sub     ecx, [text_left]
        test    ecx, ecx
        cmovs   ecx, edx
        mov     eax, ecx
        div     dword [cell_width]
        cmp     eax, [visible_cols]
        cmova   eax, [visible_cols]
        add     eax, [page_col]
        lea     rdx, [rows]
        add     eax, [rdx + r9*4]
        mov     r8d, eax
        mov     eax, r9d
        call    row_end
        cmp     eax, r8d
        cmova   eax, r8d
        clc
        ret
.outside:
        stc
        ret

; ECX and EDX are the inclusive start and exclusive end of the selection.
selection_range:
        mov     ecx, [cursor]
        mov     edx, [selection]
        mov     eax, ecx
        cmp     ecx, edx
        cmova   ecx, edx
        cmova   edx, eax
        ret

; RSI points to replacement bytes and EDI contains their length.
; Commit only after the entire replacement is known to fit.
replace_selection:
        call    selection_range
; ECX and EDX may also designate an explicit range to replace.
replace_range:
        mov     r8d, ecx
        mov     r9d, edx
        mov     r10d, [length]
        sub     r10d, r9d
        lea     r11d, [r8 + rdi]
        lea     eax, [r11 + r10]
        cmp     eax, FILE_CAPACITY
        ja      .full
        mov     [length], eax
        mov     [cursor], r11d
        mov     [selection], r11d
        mov     byte [reveal], 1
        mov     r11d, edi
        mov     qword [build_owner], 0
        mov     byte [dirty], 1
        mov     qword [message], 0

        push    rsi
        lea     rsi, [buffer]
        add     rsi, r9
        lea     rdi, [edit_tail]
        mov     ecx, r10d
        rep     movsb
        pop     rsi
        lea     rdi, [buffer]
        add     rdi, r8
        mov     ecx, r11d
        rep     movsb
        lea     rsi, [edit_tail]
        mov     ecx, r10d
        rep     movsb
        clc
        ret
.full:
        stc
        ret

previous_word:
        mov     edx, [cursor]
        lea     rsi, [buffer]
.skip:
        test    edx, edx
        jz      .done
        dec     edx
        call    word_separator
        je      .skip
.word:
        test    edx, edx
        jz      .done
        dec     edx
        call    word_separator
        jne     .word
        inc     edx
.done:
        mov     eax, edx
        ret

next_word:
        mov     edx, [cursor]
        lea     rsi, [buffer]
.word:
        cmp     edx, [length]
        jae     .done
        call    word_separator
        je      .skip
        inc     edx
        jmp     .word
.skip:
        inc     edx
        cmp     edx, [length]
        jae     .done
        call    word_separator
        je      .skip
.done:
        mov     eax, edx
        ret

; ZF set for the original code punctuation and physical line separators.
; OEM letters, including CP866 bytes, stay part of a word.
word_separator:
        mov     al, [rsi + rdx]
        lea     rdi, [word_delimiters]
        mov     ecx, word_delimiters.end - word_delimiters
        repne   scasb
        ret

word_delimiters db ' .;?%"#&*\:/<>|{}()[]=+-,', 39, 9, 10
.end:

copy_selection:
        call    selection_range
        sub     edx, ecx
        jz      .failure
        lea     rsi, [buffer]
        add     rsi, rcx
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
        movzx   r10d, byte [doc_codec]
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .error
        lea     rax, [copied_message]
        mov     [message], rax
        clc
        ret
.error:
        lea     rax, [clip_push_error]
        mov     [message], rax
.failure:
        stc
        ret

fetch_clipboard_text:
        call    clipboard_read_snapshot
        test    rax, rax
        jle     .bad
        cmp     edx, CLIPBOARD_TEXT
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

convert_clipboard_candidate:
        lea     rsi, [candidate]
        lea     rdi, [edit_tail]
        movzx   r8d, byte [doc_codec]
        mov     r10d, FILE_CAPACITY
        jmp     clipboard_convert

paste_clipboard:
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jle     .unavailable
        lea     esi, [rax - 1]
        mov     r8, rdx
        lea     rdx, [candidate]
        mov     r10d, FILE_CAPACITY
        call    fetch_clipboard_text
        jc      .unavailable
        call    convert_clipboard_candidate
        jc      .unavailable
        mov     r13d, eax
        call    normalize_paste
        jc      .unavailable
        lea     rsi, [candidate]
        mov     edi, eax
        call    replace_selection
        jnc     .done
        lea     rax, [full_message]
        jmp     .status
.unavailable:
        lea     rax, [clip_paste_error]
.status:
        mov     [message], rax
.done:
        ret

remember_search:
        mov     ecx, [path_length]
        mov     [search_length], ecx
        lea     rsi, [input_path]
        lea     rdi, [search_text]
        ; Keep the original spelling for the next Ctrl+F / Ctrl+H.
        rep     movsb
        ret

; Match the original editor's case-insensitive default for ASCII and CP866.
fold_text:
        cmp     al, 'A'
        jb      .out
        cmp     al, 'Z'
        jbe     .uppercase_pair
        cmp     al, 0x80
        jb      .out
        cmp     al, 0x8f
        jbe     .uppercase_pair
        cmp     al, 0x9f
        jbe     .upper_tail
        cmp     al, 0xf0
        jb      .out
        cmp     al, 0xf7
        ja      .out
        or      al, 1
        ret
.uppercase_pair:
        add     al, 0x20
        ret
.upper_tail:
        add     al, 0x50
.out:
        ret

find_next:
        call    search_document
        jc      .missing
        call    select_match
        mov     qword [message], 0
        ret
.missing:
        lea     rax, [search_missing]
        mov     [message], rax
        ret

select_match:
        mov     [selection], eax
        add     eax, [search_length]
        mov     [cursor], eax
        mov     byte [reveal], 1
        ret

; Try candidate starts from the caret through EOF, then wrap once.
; EAX returns a matching byte offset, CF is set on failure.
search_document:
        mov     ecx, [search_length]
        test    ecx, ecx
        jz      .missing
        mov     r8d, [length]
        sub     r8d, ecx
        jc      .missing
        inc     r8d
        mov     r9d, [cursor]
        cmp     r9d, r8d
        cmova   r9d, r8d
        xor     r10d, r10d
        lea     rdi, [search_text]
.next:
        cmp     r9d, r8d
        jae     .wrap
        lea     rsi, [buffer]
        add     rsi, r9
        xor     edx, edx
.compare:
        mov     al, [rsi + rdx]
        call    display_byte
        call    fold_text
        mov     ah, al
        mov     al, [rdi + rdx]
        call    fold_text
        cmp     al, ah
        jne     .advance
        inc     edx
        cmp     edx, ecx
        jb      .compare
        mov     eax, r9d
        clc
        ret
.advance:
        inc     r9d
        jmp     .next
.wrap:
        ; Continued Replace walks forward like tp-button.asm search.
        ; Never revisit bytes inserted by the preceding replacement.
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jb      .allow_wrap
        cmp     byte [replace_repeat], 0
        jne     .missing
.allow_wrap:
        test    r10d, r10d
        jnz     .missing
        mov     r10d, 1
        cmp     r8d, [cursor]
        cmova   r8d, [cursor]
        xor     r9d, r9d
        jmp     .next
.missing:
        stc
        ret

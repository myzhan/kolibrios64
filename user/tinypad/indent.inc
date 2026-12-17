; Return the first selected byte in ECX and its physical line start in EAX.
; A backwards selection can end on a line other than the caret line.
selection_line:
        call    selection_range
        mov     eax, ecx
        lea     rsi, [buffer]
.scan:
        test    eax, eax
        jz      .out
        cmp     byte [rsi+rax-1], 10
        je      .out
        dec     eax
        jmp     .scan
.out:
        ret

insert_tab:
        call    selection_line
        sub     eax, ecx
        and     eax, TAB_WIDTH-1
        jnz     .insert
        mov     eax, TAB_WIDTH
.insert:
        mov     edi, eax
        lea     rsi, [spaces]
        jmp     replace_selection

insert_newline:
        call    selection_line
        lea     rdi, [candidate]
        mov     byte [rdi], 10
        inc     rdi
        cmp     byte [auto_indent], 0
        je      .finish
        sub     ecx, eax
        add     rsi, rax
.next:
        test    ecx, ecx
        jz      .finish
        cmp     byte [rsi], ' '
        jne     .finish
        movsb
        dec     ecx
        jmp     .next
.finish:
        lea     rsi, [candidate]
        sub     rdi, rsi
        jmp     replace_selection

; Build the saved representation separately. Only compress runs ending
; on an eight-column boundary outside quotes and assembly comments.
optimize_document:
        lea     rsi, [buffer]
        lea     rdi, [candidate]
        mov     ecx, [length]
        xor     edx, edx                ; current column
        xor     r8d, r8d                ; quote delimiter or semicolon
        xor     r9d, r9d                ; consecutive compressible spaces
.next:
        test    ecx, ecx
        jz      .done
        lodsb
        dec     ecx
        inc     edx
        cmp     al, 10
        je      .newline
        test    r8b, r8b
        jnz     .literal
        cmp     al, ' '
        jne     .other
        stosb
        inc     r9d
        test    edx, TAB_WIDTH-1
        jnz     .next
        cmp     r9d, 2
        jb      .reset
        sub     rdi, r9
        mov     al, 9
        stosb
.reset:
        xor     r9d, r9d
        jmp     .next
.other:
        cmp     al, 39
        je      .protect
        cmp     al, '"'
        je      .protect
        cmp     al, ';'
        jne     .emit
.protect:
        mov     r8b, al
        jmp     .emit
.literal:
        cmp     r8b, ';'
        je      .emit
        cmp     r8b, al
        jne     .emit
        xor     r8d, r8d
        jmp     .emit
.newline:
        xor     edx, edx
        xor     r8d, r8d
.emit:
        stosb
        jmp     .reset
.done:
        lea     rdx, [candidate]
        sub     rdi, rdx
        mov     r10d, edi
        ret

spaces db TAB_WIDTH dup ' '

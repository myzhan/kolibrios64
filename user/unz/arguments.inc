; The final token names the archive. -f accepts one or more preceding
; member names and can repeat. Double quotes delimit an entire token.
CLI_VALUE = 0
CLI_HIDE = 1
CLI_OUTPUT = 2
CLI_FILE = 3
CLI_MAX_SIZE = 4
CLI_INVALID = 5

unz_arguments:
        mov     r12, rdi
        lea     r13, [cli_text]
        lea     r14, [cli_values]
        lea     r15, [cli_kinds]
        xor     ebx, ebx
.lex:
        call    cli_next
        test    rax, rax
        js      zip_error
        jz      .options
        cmp     ebx, CLI_TOKENS
        jae     zip_error
        mov     [r14 + rbx*8], rax
        mov     [r15 + rbx], dl
        cmp     edx, CLI_HIDE
        jne     .advance
        mov     byte [batch_hidden], 1
.advance:
        inc     ebx
        jmp     .lex
.options:
        test    ebx, ebx
        jz      .done
        dec     ebx
        cmp     byte [r15 + rbx], CLI_VALUE
        jne     zip_error
        mov     [cli_count], ebx
        mov     rsi, [r14 + rbx*8]
        lea     rdi, [archive_path]
        mov     ecx, PATH_BYTES - 1
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     zip_error
        xor     ebx, ebx
.option:
        cmp     ebx, [cli_count]
        jae     .done
        movzx   eax, byte [r15 + rbx]
        inc     ebx
        cmp     eax, CLI_HIDE
        je      .option
        cmp     eax, CLI_OUTPUT
        je      .output
        cmp     eax, CLI_MAX_SIZE
        je      .max_size
        cmp     eax, CLI_FILE
        jne     zip_error
        cmp     ebx, [cli_count]
        jae     zip_error
        cmp     byte [r15 + rbx], CLI_VALUE
        jne     zip_error
.file:
        mov     ecx, [filter_count]
        mov     rax, [r14 + rbx*8]
        lea     rdx, [cli_filters]
        mov     [rdx + rcx*8], rax
        inc     dword [filter_count]
        inc     ebx
        cmp     ebx, [cli_count]
        jae     .done
        cmp     byte [r15 + rbx], CLI_VALUE
        je      .file
        jmp     .option
.output:
        cmp     byte [output_explicit], 0
        jne     zip_error
        cmp     ebx, [cli_count]
        jae     zip_error
        cmp     byte [r15 + rbx], CLI_VALUE
        jne     zip_error
        mov     rsi, [r14 + rbx*8]
        lea     rdi, [output_path]
        mov     ecx, PATH_BYTES - 1
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     zip_error
        mov     byte [output_explicit], 1
        inc     ebx
        jmp     .option
.max_size:
        cmp     dword [member_ceiling],0
        jne     zip_error
        cmp     ebx,[cli_count]
        jae     zip_error
        cmp     byte [r15+rbx],CLI_VALUE
        jne     zip_error
        mov     rsi,[r14+rbx*8]
        xor     eax,eax
.digit:
        movzx   edx,byte [rsi]
        inc     rsi
        test    edx,edx
        jz      .limit
        sub     edx,'0'
        cmp     edx,9
        ja      zip_error
        imul    rax,10
        add     rax,rdx
        mov     ecx,eax
        cmp     rcx,rax
        jne     zip_error
        jmp     .digit
.limit:
        test    eax,eax
        jz      zip_error
        mov     [member_ceiling],eax
        inc     ebx
        jmp     .option
.done:
        xor     eax, eax
        ret

; R12 input cursor, R13 compact token storage. Returns pointer and kind,
; zero at end, or -1 on malformed quoting. Input is bounded by the ABI
; to PROCESS_ARGUMENT_BYTES including its terminator.
cli_next:
.space:
        mov     al, [r12]
        cmp     al, ' '
        je      .skip
        cmp     al, 9
        jne     .start
.skip:
        inc     r12
        jmp     .space
.start:
        test    al, al
        jz      .end
        mov     r8, r13
        xor     ecx, ecx
        cmp     al, '"'
        jne     .unquoted
        mov     cl, '"'
        inc     r12
.quoted:
        mov     al, [r12]
        test    al, al
        jz      zip_error
        cmp     al, '"'
        je      .quote_end
        mov     [r13], al
        inc     r13
        inc     r12
        jmp     .quoted
.quote_end:
        inc     r12
        mov     al, [r12]
        cmp     al, ' '
        je      .finish
        cmp     al, 9
        je      .finish
        test    al, al
        jnz     zip_error
        jmp     .finish
.unquoted:
        mov     al, [r12]
        test    al, al
        jz      .finish
        cmp     al, ' '
        je      .finish
        cmp     al, 9
        je      .finish
        cmp     al, '"'
        je      zip_error
        mov     [r13], al
        inc     r13
        inc     r12
        jmp     .unquoted
.finish:
        cmp     r13, r8
        je      zip_error
        mov     byte [r13], 0
        inc     r13
        mov     rax, r8
        xor     edx, edx
        test    ecx, ecx
        jnz     .out
        cmp     byte [rax], '-'
        jne     .out
        mov     edx, CLI_INVALID
        cmp     byte [rax + 1], 0
        je      .out
        cmp     byte [rax + 2], 0
        jne     .out
        cmp     byte [rax + 1], 'h'
        je      .hide
        cmp     byte [rax + 1], 'o'
        je      .output
        cmp     byte [rax + 1], 'm'
        je      .limit
        cmp     byte [rax + 1], 'f'
        jne     .out
        mov     edx, CLI_FILE
        ret
.hide:
        mov     edx, CLI_HIDE
        ret
.output:
        mov     edx, CLI_OUTPUT
.out:
        ret
.limit:
        mov     edx, CLI_MAX_SIZE
        ret
.end:
        xor     eax, eax
        ret

; Resolve every requested name before any extraction begins. ASCII case
; folding follows the FAT32 destination; matching a path uses all its
; components. Repeated names mark the same member once.
zip_filter_members:
        xor     r12d, r12d
.filter:
        cmp     r12d, [filter_count]
        jae     .done
        lea     rax, [cli_filters]
        mov     r13, [rax + r12*8]
        xor     ebx, ebx
        mov     rbp, [members]
.member:
        cmp     ebx, [entry_count]
        jae     .missing
        cmp     word [rbp + member_path_length], 0
        je      .advance_member
        mov     rsi, r13
        lea     rdi, [rbp + member_path]
        call    zip_name_equal
        test    eax, eax
        jz      .found
.advance_member:
        add     rbp, MEMBER_BYTES
        inc     ebx
        jmp     .member
.found:
        mov     byte [rbp + member_selected], 1
        inc     r12d
        jmp     .filter
.missing:
        mov     byte [filter_failed], 1
        ; Leave the archive browsable without a subset from a failed
        ; query. A new archive or a new launch can supply a new query.
        xor     eax, eax
.clear:
        cmp     eax, [entry_count]
        jae     .failed
        push    rax
        call    member_at
        mov     byte [rbp + member_selected], 0
        pop     rax
        inc     eax
        jmp     .clear
.failed:
        jmp     zip_error
.done:
        xor     eax, eax
        ret

zip_name_equal:
.next:
        lodsb
        movzx   edx, byte [rdi]
        inc     rdi
        movzx   eax, al
        lea     ecx, [rax - 'A']
        cmp     ecx, 25
        ja      .right
        add     eax, 'a' - 'A'
.right:
        lea     ecx, [rdx - 'A']
        cmp     ecx, 25
        ja      .compare
        add     edx, 'a' - 'A'
.compare:
        cmp     eax, edx
        jne     zip_error
        test    eax, eax
        jnz     .next
        ret

zip_extract_batch:
        cmp     byte [filter_failed], 0
        jne     zip_error
        xor     r12d, r12d
.next:
        cmp     r12d, [entry_count]
        jae     .done
        mov     eax, r12d
        call    member_at
        cmp     dword [filter_count], 0
        je      .extract
        cmp     byte [rbp + member_selected], 0
        je      .advance
.extract:
        call    zip_extract
        test    eax, eax
        jnz     .failed
.advance:
        inc     r12d
        jmp     .next
.done:
        xor     eax, eax
.failed:
        ret

; By default use the stem of the archive next to the input file.
zip_default_output:
        cmp     byte [output_explicit], 0
        jne     .done
        lea     rsi, [archive_path]
        lea     rdi, [output_path]
        mov     byte [rdi], '/'
        cmp     byte [rsi], 0
        je      .empty
        cmp     byte [rsi], '/'
        je      .scan
        cmp     word [rsi + 1], ':/'
        je      .scan
        inc     rdi
        ; A shorter replacement path may leave stale bytes after its NUL.
        push    rdi
        mov     rdi, rsi
        mov     ecx, PATH_BYTES - 1
        xor     eax, eax
        repne   scasb
        pop     rdi
        jne     .empty
.scan:
        mov     r8, rdi                ; start of last component
        xor     edx, edx
.next:
        lodsb
        test    al, al
        jz      .stem
        cmp     al, '/'
        jne     .dot
        xor     edx, edx
        lea     r8, [rdi + 1]
.dot:
        cmp     al, '.'
        cmove   rdx, rdi
        stosb
        jmp     .next
.stem:
        cmp     rdx, r8
        jbe     .no_suffix
        mov     byte [rdx], 0
        ret
.no_suffix:
        ; A suffix-less archive and its destination need distinct names.
        lea     rax, [output_path + PATH_BYTES - 4]
        cmp     rdi, rax
        jae     .empty
        mov     dword [rdi], '.out'
        add     rdi, 4
        mov     byte [rdi], 0
.done:
        ret
.empty:
        ; Never redirect an oversized implicit destination to the volume root.
        mov     byte [output_path], 0
        ret

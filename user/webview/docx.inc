; Keep the document URL on the package. Unz extracts only the body XML,
; validates the member and limits its decoded size to the browser buffer.
load_docx:
        lea     rsi,[page_path]
.path_byte:
        lodsb
        cmp     al,'"'
        je      .failed
        test    al,al
        jnz     .path_byte
        call    prepare_source_directory
        mov     r12d,32
.reserve:
        call    next_source_path_stem
        mov     dword [rdi-1],'.DOC'
        mov     byte [rdi+3],0
        lea     rsi,[source_copy_path]
        mov     edi,1
        mov     eax,11
        syscall
        test    rax,rax
        jz      .owned
        cmp     rax,-4
        jne     .failed
        dec     r12d
        jnz     .reserve
        jmp     .failed
.owned:
        lea     rdi,[docx_args]
        lea     rsi,[docx_args_head]
        mov     ecx,docx_args_head.end-docx_args_head
        rep movsb
        mov     eax,RAW_MAX
        call    format_decimal
        dec     rdi
        lea     rsi,[docx_args_output]
        mov     ecx,docx_args_output.end-docx_args_output
        rep movsb
        lea     rsi,[source_copy_path]
        mov     ecx,127
        call    copy_bounded_text
        add     rdi,rax
        lea     rsi,[docx_args_member]
        mov     ecx,docx_args_member.end-docx_args_member
        rep movsb
        lea     rsi,[page_path]
        ; Leave room for the closing quote and NUL in Unz's argument page.
        lea     rcx,[docx_args+PROCESS_ARGUMENT_BYTES-2]
        sub     rcx,rdi
        jbe     .discard
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .discard
        add     rdi,rax
        mov     word [rdi],'"'
        lea     rsi,[docx_unz_program]
        lea     rdx,[docx_args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .discard
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        or      rax,rdx
        jnz     .discard
        lea     rdi,[docx_entry_path]
        lea     rsi,[source_copy_path]
        mov     ecx,127
        call    copy_bounded_text
        add     rdi,rax
        lea     rsi,[docx_entry_suffix]
        mov     ecx,docx_entry_suffix.end-docx_entry_suffix
        rep movsb
        lea     rdi,[docx_entry_path]
        mov     rsi,[raw]
        mov     edx,RAW_MAX
        call    load_bounded
        mov     r12,rax
        call    remove_docx_directory
        test    r12,r12
        jle     .failed
        mov     [raw_size],r12d
        mov     byte [document_docx],1
        call    display_document
        cmp     byte [source_mode],0
        jne     .done
        cmp     byte [docx_root],0
        je      .failed
.done:
        ret
.discard:
        call    remove_docx_directory
.failed:
        mov     byte [document_ready],0
        lea     rax,[docx_error]
        mov     [message],rax
        mov     dword [phase],FAILED
        ret

remove_docx_directory:
        lea     rsi,[source_copy_path]
        mov     edi,10                 ; remove the owned directory and its member
        mov     eax,11
        syscall
        ret

docx_unz_program db '/PROGRAMS/UNZ.BIN',0
docx_args_head db '-h -m '
.end:
docx_args_output db ' -o "'
.end:
docx_args_member db '" -f "word/document.xml" "'
.end:
docx_entry_suffix db '/word/document.xml',0
.end:
docx_error db 'Cannot open DOCX body (256 KiB XML limit).',0

include 'docx-layout.inc'

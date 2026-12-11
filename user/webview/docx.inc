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
        mov     ecx,127
        call    copy_bounded_text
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

; Remember the prefix of the main document so similarly named elements
; from drawing and metadata namespaces do not become document text.
docx_layout_tag:
        lea     rsi,[tag_name]
        xor     ecx,ecx
.name:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .unprefixed
        inc     ecx
        cmp     al,':'
        jne     .name
        jmp     .local
.unprefixed:
        xor     ecx,ecx
.local:
        lea     r8,[rsi+rcx]
        cmp     byte [docx_root],0
        jne     .matching
        mov     rax,'document'
        cmp     [r8],rax
        jne     .out
        cmp     byte [r8+8],0
        jne     .out
        cmp     byte [close_tag],0
        jne     .out
        mov     [docx_prefix_len],cl
        lea     rdi,[docx_prefix]
        rep movsb
        mov     byte [docx_root],1
        ret
.matching:
        cmp     cl,[docx_prefix_len]
        jne     .out
        lea     rdi,[docx_prefix]
        repe cmpsb
        jne     .out
        call    docx_table_code
        cmp     byte [table_probe],0
        jne     docx_measure_table_tag
        cmp     byte [docx_cell_merge],DOCX_MERGE_CONTINUE
        je      docx_skip_merged_tag
        cmp     dword [r8],'body'
        jne     .content
        cmp     byte [r8+4],0
        jne     .out
        cmp     byte [close_tag],0
        sete    [docx_body]
        mov     byte [docx_text],0
        ret
.content:
        cmp     byte [docx_body],0
        je      .out
        test    r14d,r14d
        jnz     docx_layout_table_tag
        mov     rax,'tblgrid'
        cmp     [r8],rax
        je      docx_table_grid
        mov     rax,'gridcol'
        cmp     [r8],rax
        je      docx_table_grid_column
        cmp     word [r8],'r'
        je      docx_layout_run
        cmp     dword [r8],'rpr'
        je      docx_layout_run_properties
        cmp     dword [r8],'ppr'
        je      docx_layout_paragraph_properties
        cmp     word [r8],'t'
        jne     .paragraph
        mov     byte [docx_text],0
        cmp     byte [close_tag],0
        jne     .out
        mov     rax,[tag_end]
        cmp     byte [rax-1],'/'
        setne   [docx_text]
        ret
.paragraph:
        cmp     word [r8],'p'
        jne     .control
        jmp     docx_layout_paragraph
.control:
        cmp     byte [close_tag],0
        jne     .out
        mov     eax,[r8]
        cmp     ax,'br'
        je      .break
        cmp     ax,'cr'
        je      .break
        cmp     eax,'tab'
        je      emit_tab_spaces
        cmp     byte [docx_run_properties],1
        je      docx_apply_run_property
        cmp     byte [docx_paragraph_properties],1
        jne     .out
        and     eax,0xffffff
        cmp     eax,'jc'
        je      docx_apply_alignment
.out:
        ret
.break:
        shr     eax,16
        test    al,al
        jz      newline
        ret

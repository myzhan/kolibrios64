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

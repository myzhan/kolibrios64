; Each layout record contains x, Unicode glyph, y, ink, paper, style and
; link index. Link and anchor strings refer to slices of the original page.
layout_document:
        call    build_hit_metrics
        mov     dword [body_link_active],0xff0000
        mov     dword [disclosure_depth],0
        mov     dword [disclosure_hidden],0
        mov     dword [form_label_count],0
        mov     qword [form_label_open],0
        mov     dword [form_node_count],0
        mov     qword [form_owner],0
        mov     qword [form_table_node],0
        mov     dword [form_count],0
        mov     byte [form_overflow],0
        call    selection_clear
        mov     rsi, [raw]
        mov     eax, [raw_size]
        add     rax, rsi
        mov     [html_end], rax
        movzx   eax, byte [document_bom]
        add     rsi, rax
        mov     [html_cursor], rsi
        call    clear_image_links
        mov     dword [total_glyphs], 0
        mov     dword [link_count], 0
        mov     dword [anchor_count], 0
        mov     dword [depth], 0
        mov     dword [block_gap_kind],0
        mov     qword [sheet_nodes],0
        mov     dword [sheet_hidden_depth],0
        mov     qword [sheet_cached],0
        mov     dword [style], 0
        mov     al,[document_plain]
        or      al,[source_mode]
        mov     [plain_render],al
        jz      .page_style
        mov     dword [style],STYLE_PRE
.page_style:
        mov     dword [link_id], 0
        mov     dword [link_color],0x0000ff
        mov     dword [foreground], 0
        mov     dword [background], -1
        mov     dword [paper_color], 0xffffff
        mov     dword [sheet_backdrop],0xffffff
        mov     dword [sheet_backdrop+4],0xffffff
        mov     dword [margin], 8
        mov     dword [right_margin], RIGHT_X-4
        mov     dword [layout_x], 8
        mov     dword [layout_y], 8
        mov     dword [layout_align],0
        mov     dword [list_depth],0
        mov     dword [float_count],0
        call    reset_line_height
        mov     dword [title_len], 0
        mov     byte [title_columns], 0
        mov     byte [doc_title], 0
        mov     byte [title_mode], 0
        mov     dword [skip_tag], 0
        mov     dword [table_depth],0
        mov     dword [bg_page+tb_brush],0
        mov     dword [table_box_count],0
        mov     byte [table_row_open],0
        mov     byte [table_cell_open],0
        mov     byte [table_probe],0
        mov     byte [need_space], 0
        mov     dword [word_start], 0
        mov     dword [line_start], 0
        mov     byte [wrap_word], 0
        mov     byte [overflowed], 0
        mov     byte [docx_root],0
        mov     byte [docx_body],0
        mov     byte [docx_text],0
        cmp     byte [document_docx],0
        je      .loop
        mov     dword [style],STYLE_PRE
        mov     byte [docx_run],0
        mov     byte [docx_run_properties],0
        mov     byte [docx_paragraph_properties],0
        mov     byte [docx_grid_open],0
        mov     byte [docx_cell_merge],0
.loop:
        mov     rsi, [html_cursor]
        cmp     rsi, [html_end]
        jae     .done
        movzx   eax, byte [rsi]
        inc     rsi
        mov     [html_cursor], rsi
        cmp     al, '<'
        jne     .character
        cmp     byte [plain_render],0
        jne     .character
        call    read_tag
        jmp     .loop
.character:
        cmp     byte [document_docx],0
        je      .skip
        cmp     byte [plain_render],0
        jne     .skip
        cmp     byte [docx_text],0
        je      .loop
.skip:
        cmp     dword [disclosure_hidden],0
        jne     .loop
        cmp     dword [sheet_hidden_depth],0
        jne     .loop
        cmp     dword [skip_tag], 0
        jne     .loop
        cmp     al, '&'
        jne     .utf8
        cmp     byte [plain_render],0
        jne     .utf8
        call    read_entity
        jmp     .scalar
.utf8:
        cmp     al, 0x80
        jb      .scalar
        call    decode_document_byte
.scalar:
        cmp     byte [title_mode], 0
        je      .visible
        cmp     eax, 32
        jb      .loop
        call    append_title_scalar
        jmp     .loop
.visible:
        call    emit_document_scalar
        cmp     byte [overflowed], 0
        je      .loop
.done:
        call    bind_form_controls
        call    table_finish_document
        mov     eax,[layout_x]
        mov     ecx,[total_glyphs]
        call    align_line
        call    block_finish_document
        call    position_reach
.bottom:
        cmp     eax,[float_bottom]
        cmovb   eax,[float_bottom]
        cmp     eax,[float_bottom+4]
        cmovb   eax,[float_bottom+4]
        add     eax, 8
        mov     [page_height], eax
        jmp     find_rebuild

include 'line-layout.inc'
include 'document-scalar.inc'

; Decode literal text without letting a multibyte sequence escape its span.
emit_text_span:
        push    qword [html_cursor]
        push    qword [html_end]
        lea     rax,[rsi+rcx]
        mov     [html_end],rax
        mov     [html_cursor],rsi
.next:
        mov     rsi,[html_cursor]
        cmp     rsi,[html_end]
        jae     .restore
        movzx   eax,byte [rsi]
        inc     rsi
        mov     [html_cursor],rsi
        cmp     al,0x80
        jb      .emit
        call    decode_document_byte
.emit:
        call    emit_character
        jmp     .next
.restore:
        pop     qword [html_end]
        pop     qword [html_cursor]
        ret

include 'tags.inc'

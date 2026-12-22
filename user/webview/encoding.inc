ENC_UTF8 = 1
ENC_CP866 = 2

; Prefer explicit declarations and accept valid UTF-8 in undeclared pages.
select_document_encoding:
        mov     byte [document_bom],0
        mov     rsi,[raw]
        cmp     dword [raw_size],3
        jb      .override
        mov     eax,[rsi]
        and     eax,0xffffff
        cmp     eax,0xbfbbef
        jne     .override
        mov     byte [document_bom],3
.override:
        mov     al,[encoding_override]
        test    al,al
        jnz     .use
        mov     eax,ENC_UTF8
        cmp     byte [document_bom],0
        jne     .use
        mov     al,[http_encoding]
        test    al,al
        jnz     .use
        cmp     byte [document_plain],0
        jne     .validate
        call    probe_document_encoding
        mov     al,[document_encoding]
        test    al,al
        jnz     .use
.validate:
        mov     rdi,[raw]
        mov     esi,[raw_size]
        call    qword [unicode_validate]
        test    eax,eax
        mov     eax,ENC_UTF8
        mov     edx,ENC_CP866
        cmovnz  eax,edx
.use:
        mov     [document_encoding],al
        ret

; Use the layout tokenizer so comments and quoted attributes cannot supply
; accidental declarations. Suppress all layout operations during the probe.
probe_document_encoding:
        mov     byte [encoding_probe],1
        mov     byte [document_encoding],0
        mov     dword [skip_tag],0
        mov     rsi,[raw]
        mov     [html_cursor],rsi
        mov     eax,1024
        cmp     [raw_size],eax
        cmovb   eax,[raw_size]
        add     rax,rsi
        mov     [html_end],rax
.next:
        mov     rsi,[html_cursor]
        cmp     rsi,[html_end]
        jae     .done
        lodsb
        mov     [html_cursor],rsi
        cmp     al,'<'
        jne     .next
        call    read_tag
        cmp     byte [document_encoding],0
        je      .next
.done:
        mov     byte [encoding_probe],0
        ret

probe_meta_encoding:
        cmp     byte [close_tag],0
        jne     .done
        cmp     r14d,T_SKIP_SCRIPT
        je      .skip
        cmp     r14d,T_SKIP_STYLE
        je      .skip
        cmp     r14d,T_TITLE
        je      .skip
        cmp     r14d,T_IFRAME
        je      .skip
        cmp     r14d,T_META
        jne     .done
        lea     rsi,[attr_charset]
        call    attribute
        jc      .pragma
        call    charset_name
        test    eax,eax
        jnz     .set
.pragma:
        lea     rsi,[attr_http_equiv]
        call    attribute
        jc      .done
        lea     rdi,[content_type_name]
        call    style_word_equals
        jne     .done
        lea     rsi,[attr_content]
        call    attribute
        jc      .done
        call    charset_parameter
.set:
        mov     [document_encoding],al
.done:
        ret
.skip:
        mov     [skip_tag],r14d
        ret

probe_xml_encoding:
        cmp     byte [encoding_probe],1
        jne     .done
        lea     rax,[r12-1]
        cmp     rax,[raw]               ; XML declaration must open the document
        jne     .done
        lea     rax,[r12+4]
        cmp     rax,[tag_end]
        jae     .done
        cmp     dword [r12],'?xml'
        jne     .done
        cmp     byte [rax],32
        ja      .done
        mov     [attrs],rax
        lea     rsi,[attr_encoding]
        call    attribute
        jc      .done
        call    charset_name
        mov     [document_encoding],al
.done:
        ret

; Find a charset in a bounded Content-Type value, ignoring semicolons inside
; quoted parameters. Both HTTP headers and HTML Content-Type pragmas use this.
charset_parameter:
        lea     r10,[rsi+rcx]
        mov     r9,rsi
        xor     ecx,ecx
.scan:
        cmp     r9,r10
        jae     .unknown
        mov     al,[r9]
        inc     r9
        test    cl,cl
        jz      .unquoted
        cmp     al,cl
        je      .close
        cmp     al,92                   ; quoted-pair
        jne     .scan
        inc     r9
        jmp     .scan
.close:
        xor     ecx,ecx
        jmp     .scan
.unquoted:
        cmp     al,';'
        je      .parameter
        cmp     al,'"'
        je      .quote
        cmp     al,39
        jne     .scan
.quote:
        mov     cl,al
        jmp     .scan
.parameter:
        cmp     r9,r10
        jae     .unknown
        cmp     byte [r9],32
        ja      .key
        inc     r9
        jmp     .parameter
.key:
        mov     rsi,r9
        lea     rax,[r9+7]
        cmp     rax,r10
        jae     .scan
        lea     rdi,[attr_charset]
        mov     ecx,7
        call    style_word_equals
        mov     ecx,0                   ; preserve the comparison flags
        jne     .scan
        lea     rdi,[r9+7]
.equals:
        cmp     rdi,r10
        jae     .unknown
        mov     al,[rdi]
        inc     rdi
        cmp     al,32
        jbe     .equals
        cmp     al,'='
        jne     .scan
.space:
        cmp     rdi,r10
        jae     .unknown
        cmp     byte [rdi],32
        ja      .value
        inc     rdi
        jmp     .space
.value:
        mov     r9,rdi
        mov     al,[rdi]
        cmp     al,'"'
        je      .quoted_value
        cmp     al,39
        jne     .token
.quoted_value:
        mov     cl,al
        inc     rdi
.token:
        mov     rsi,rdi
.span:
        cmp     rdi,r10
        jae     .end
        mov     al,[rdi]
        test    cl,cl
        jnz     .delimiter
        cmp     al,32
        jbe     .end
        cmp     al,';'
        je      .end
.delimiter:
        cmp     al,cl
        je      .end
        inc     rdi
        jmp     .span
.end:
        test    cl,cl
        jz      .name
        cmp     rdi,r10
        jae     .unknown
.name:
        mov     rcx,rdi
        sub     rcx,rsi
        call    charset_name
        test    eax,eax
        jnz     .done
        xor     ecx,ecx
        jmp     .scan
.unknown:
        xor     eax,eax
.done:
        ret

; RSI/ECX is a bounded encoding label. Return an encoding index or zero.
charset_name:
.trim_left:
        test    ecx,ecx
        jz      .unknown
        cmp     byte [rsi],32
        ja      .trim_right
        inc     rsi
        dec     ecx
        jmp     .trim_left
.trim_right:
        cmp     byte [rsi+rcx-1],32
        ja      .lookup
        dec     ecx
        jmp     .trim_right
.lookup:
        lea     r11,[charset_aliases]
.next:
        mov     rdi,[r11]
        test    rdi,rdi
        jz      .unknown
        call    style_word_equals
        lea     r11,[r11+16]
        jne     .next
        mov     eax,[r11-8]
        ret
.unknown:
        xor     eax,eax
        ret

decode_document_byte:
        movzx   edx,byte [document_encoding]
        cmp     edx,ENC_UTF8
        jbe     read_scalar
        lea     rcx,[codepage_tables-ENC_CP866*8]
        mov     rdx,[rcx+rdx*8]
        movzx   eax,word [rdx+rax*2-0x100]
        ret

; The renderer stores BMP scalars. Encode up to 15 of them for the tab.
append_title_scalar:
        cmp     byte [title_columns],20
        jae     .done
        inc     byte [title_columns]
        mov     ecx,[title_len]
        lea     r8,[doc_title]
        lea     rdi,[r8+rcx]
        call    append_bmp_utf8
        mov     byte [rdi],0
        sub     rdi,r8
        mov     [title_len],edi
.done:
        ret

attr_charset db 'charset',0
attr_encoding db 'encoding',0
content_type_name db 'content-type',0

encoding_labels dq encoding_auto,encoding_utf8,encoding_cp866,encoding_cp1251
                dq encoding_koi8r,encoding_koi8u,encoding_iso,encoding_cp1252
encoding_auto db 'Automatic',0
encoding_utf8 db 'UTF-8',0
encoding_cp866 db 'CP866',0
encoding_cp1251 db 'Windows-1251',0
encoding_koi8r db 'KOI8-R',0
encoding_koi8u db 'KOI8-U',0
encoding_iso db 'ISO-8859-5',0
encoding_cp1252 db 'Windows-1252',0

include 'codepages.inc'

open_encoding_menu:
        cmp     edi,ENCODING_X
        jb      .done
        cmp     byte [document_encoding],0
        je      .done
        mov     byte [popup],2
.done:
        ret

encoding_menu_click:
        mov     byte [popup],0
        cmp     edi,ENCODING_X
        jb      .done
        sub     esi,ENCODING_TOP
        cmp     esi,ENCODING_COUNT*20
        jae     .done
        mov     eax,esi
        xor     edx,edx
        mov     ecx,20
        div     ecx
        cmp     al,[encoding_override]
        je      .done
        mov     [encoding_override],al
        mov     rbx,[active_tab]
        mov     edx,eax
        call    current_visit
        mov     [rax+visit_encoding],dl
        mov     dword [focus_link],0
        mov     qword [form_focus],0
        lea     rdi,[form_slots]
        xor     eax,eax
        mov     ecx,FC_BYTES*FORM_MAX
        rep stosb
        ; A previous asset may still own wire and the HTTP connection.
        call    release_download
        mov     byte [asset_mode],0
        mov     byte [assets_paused],0
        mov     dword [phase],IDLE
        mov     dword [asset_count],0
        mov     dword [asset_next],0
        mov     dword [bg_count],0
        mov     dword [img_count],0
        mov     dword [img_used],0
        call    select_document_encoding
        call    select_page_base
        call    prepare_sheets
        call    layout_document
        call    update_tab_title
        mov     eax,[scroll_y]
        jmp     set_scroll
.done:
        ret

paint_encoding_menu:
        canvas_box ENCODING_X,ENCODING_TOP,116,ENCODING_COUNT*20,0x555555
        xor     r12d,r12d
.row:
        mov     edi,ENCODING_X+1
        imul    esi,r12d,20
        add     esi,ENCODING_TOP+1
        mov     edx,114
        mov     r8d,19
        mov     ecx,0xf2f2f2
        cmp     [encoding_override],r12b
        jne     .box
        mov     ecx,0xc8def7
.box:
        call    fill_box
        mov     edi,ENCODING_X+8
        imul    esi,r12d,20
        add     esi,ENCODING_TOP+2
        xor     edx,edx
        lea     rcx,[encoding_labels]
        mov     rcx,[rcx+r12*8]
        call    draw_text
        inc     r12d
        cmp     r12d,ENCODING_COUNT
        jb      .row
        jmp     present_canvas

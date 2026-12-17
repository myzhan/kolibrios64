; Resolve the first BASE before layout, even when an image or link precedes
; it. Only navigation changes doc_url. Reflows share this decoded base.
select_page_base:
        mov     dword [sheet_backdrop],0xffffff
        mov     dword [sheet_backdrop+4],0xffffff
        mov     dword [sheet_links],0
        mov     dword [sheet_prepared],0
        mov     dword [sheet_next],0
        mov     dword [sheet_remote_count],0
        mov     dword [sheet_remote_started],0
        mov     byte [sheet_has_display],0
        mov     byte [sheet_table_ready],0
        mov     qword [sheet_cached],0
        lea     rdi,[bg_ranges]
        xor     eax,eax
        mov     ecx,CSS_LINKS
        rep stosq
        lea     rdi,[sheet_keys]
        xor     eax,eax
        mov     ecx,66*64/8
        rep stosq
        mov     dword [sheet_hidden_depth],0
        mov     rdi,[sheet_tree]
        xor     eax,eax
        mov     ecx,(16+2048+32)/4     ; Tree header, buckets and implicit root
        rep stosd
        mov     dword [sheet_count],0
        mov     dword [sheet_used],0
        mov     byte [base_changed],0
        mov     byte [base_seen],0
        mov     qword [refresh_ref],0
        lea     rsi,[doc_url]
        call    install_page_base
        mov     al,[history_listing]
        or      al,[document_plain]
        or      al,[document_docx]
        or      al,[source_mode]
        jnz     .done
        ; Inline CSS tables also need matching opening and closing tags.
        ; The metadata pass keeps the original tag names for selectors.
.probe:
        mov     byte [encoding_probe],2
        mov     byte [table_probe],0
        mov     dword [skip_tag],0
        mov     rsi,[raw]
        mov     eax,[raw_size]
        add     rax,rsi
        mov     [html_end],rax
.next:
        cmp     rsi,[html_end]
        jae     .end
        lodsb
        cmp     al,'<'
        jne     .next
        mov     [html_cursor],rsi
        call    read_tag
        mov     rsi,[html_cursor]
        jmp     .next
.end:
        mov     dword [skip_tag],0
        mov     byte [encoding_probe],0
.done:
        ret

probe_page_base:
        cmp     byte [close_tag],0
        jne     .out
        cmp     r14d,T_SKIP_SCRIPT
        je      .skip
        cmp     r14d,T_SKIP_STYLE
        je      .skip
        cmp     r14d,T_TITLE
        je      .skip
        cmp     r14d,T_IFRAME
        je      .skip
        cmp     r14d,T_AREA
        je      .skip
        cmp     r14d,T_LINK
        je      queue_sheet
        cmp     r14d,T_META
        je      probe_refresh
        cmp     r14d,T_BASE
        jne     .out
        cmp     byte [base_seen],0
        jne     .out
        mov     byte [base_seen],1
        lea     rsi,[attr_href]
        call    attribute
        jc      .out
.trim:
        test    ecx,ecx
        jz      .out
        cmp     byte [rsi],32
        ja      .right
        inc     rsi
        dec     ecx
        jmp     .trim
.right:
        cmp     byte [rsi+rcx-1],32
        ja      .decode
        dec     ecx
        jmp     .trim
.decode:
        lea     rdi,[reference]
        mov     eax,URL_MAX
        call    decode_attribute_text
        test    eax,eax
        jle     .out
        lea     rsi,[reference]
        call    resolve_link_target
        jc      .out
        call    link_http_scheme
        test    eax,eax
        jnz     .remote
        ; Local references must resolve to a real volume or rooted path.
        cmp     byte [page_network],0
        jne     .out
        cmp     byte [rsi],'/'
        je      .accept
        cmp     word [rsi+1],':/'
        je      .accept
        cmp     dword [rsi],'file'
        jne     .out
        cmp     dword [rsi+4],':///'
        jne     .out
        jmp     .accept
.remote:
        push    rsi
        lea     rsi,[rsi+rax+6]
        lea     rdi,[base_host]
        call    http_read_authority
        pop     rsi
        jc      .out
.accept:
        mov     byte [base_changed],1
        jmp     install_page_base
.skip:
        mov     [skip_tag],r14d
.out:
        ret

install_page_base:
        lea     rdi,[page_base]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        lea     rsi,[page_base]
        call    link_http_scheme
        test    eax,eax
        setnz   [page_network]
        ret

attr_href db 'href',0

; RSI points to a terminated reference. Return the resolved target in RSI.
resolve_link_target:
        cmp     byte [history_listing],0
        jne     .done                ; the history entry already has its complete URL
        lea     r11,[page_base]
        jmp     resolve_against_base
.done:
        clc
        ret

; R11 selects the document or stylesheet base. The reference remains
; in the shared reference buffer for local path assembly.
resolve_against_base:
        call    link_http_scheme
        test    eax,eax
        jnz     .done
        cmp     word [rsi],'//'
        je      .network
        push    rsi
        mov     rsi,r11
        call    link_http_scheme
        pop     rsi
        test    eax,eax
        jnz     .network
        cmp     byte [rsi],'/'
        je      .done
        cmp     byte [rsi],'#'
        je      .same_document
        cmp     byte [rsi],'?'
        je      .same_document
        cmp     dword [rsi],'file'
        jne     .volume_path
        cmp     dword [rsi+4],':///'
        je      .done
.volume_path:
        cmp     word [rsi+1],':/'
        jne     .relative_file
        mov     al,[rsi]
        sub     al,'0'
        cmp     al,9
        jbe     .done
        mov     al,[rsi]
        or      al,32
        sub     al,'a'
        cmp     al,25
        jbe     .done
.relative_file:
        ; A different scheme must not turn into a local subdirectory.
        mov     rdi,rsi
.segment:
        mov     al,[rdi]
        test    al,al
        jz      .parent
        cmp     al,'/'
        je      .parent
        cmp     al,'?'
        je      .parent
        cmp     al,'#'
        je      .parent
        cmp     al,':'
        je      .bad
        inc     rdi
        jmp     .segment
.parent:
        lea     rdi,[next_url]
        call    local_parent
        jc      .bad
        jmp     .append
.same_document:
        lea     rdi,[next_url]
        mov     rsi,r11
.prefix:
        lodsb
        test    al,al
        jz      .append
        cmp     al,'#'
        je      .append
        cmp     al,'?'
        jne     .write
        cmp     byte [reference],'?'
        je      .append
.write:
        stosb
        jmp     .prefix
.append:
        lea     rcx,[next_url+URL_MAX]
        sub     rcx,rdi
        lea     rsi,[reference]
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .bad
        jmp     .resolved
.network:
        mov     rdx,r11
        call    resolve_http_against
        jc      .bad
.resolved:
        lea     rsi,[next_url]
.done:
        clc
        ret
.bad:
        stc
        ret

; Copy the parent of the current local URL. Preserve the encoded spelling
; until the complete child address is decoded. Queries can contain slashes.
; RDI = URL_MAX+1 bytes. Return RDI at the append position. Preserve R9/R10.
local_parent:
        mov     rsi,r11
        cmp     byte [rsi],'/'
        je      .start
        cmp     word [rsi+1],':/'
        je      .start
        cmp     dword [rsi],'file'
        jne     .internal
        cmp     dword [rsi+4],':///'
        jne     .internal
        add     rsi,7
        jmp     .start
.internal:
        lea     rsi,[page_path]
.start:
        mov     rdx,rdi
        mov     rcx,rdi
.next:
        lodsb
        test    al,al
        jz      .end
        cmp     al,'?'
        je      .end
        cmp     al,'#'
        je      .end
        stosb
        cmp     al,'/'
        cmove   rcx,rdi
        jmp     .next
.end:
        mov     rdi,rcx
        cmp     rdi,rdx
        je      .bad
        clc
        ret
.bad:
        stc
        ret

include 'meta-refresh.inc'

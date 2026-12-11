; History entries own their URL and scroll offset. Network redirects update the
; current entry, so relative links resolve against the document actually loaded.
remember_scroll:
        mov     rax, [active_tab]
        mov     ecx, [rax+tab_at]
        mov     edx, [scroll_y]
        mov     [rax+hist_pos+rcx*4], edx
        ret

navigate:
        xor     edx,edx
navigate_with_mode:
        cmp     byte [rsi], 0
        je      .done
        push    rdx
        lea     rdi, [address]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        call    remember_scroll
        mov     rbx, [active_tab]
        xor     eax, eax
        cmp     dword [rbx+tab_count], 0
        je      .slot
        mov     eax, [rbx+tab_at]
        inc     eax
        cmp     eax, HISTORY_MAX
        jb      .slot
        lea     rsi, [rbx+hist_url+URL_MAX+1]
        lea     rdi, [rbx+hist_url]
        mov     ecx, (HISTORY_MAX-1)*(URL_MAX+1)/8
        rep movsq
        lea     rsi, [rbx+hist_pos+4]
        lea     rdi, [rbx+hist_pos]
        mov     ecx, HISTORY_MAX-1
        rep movsd
        lea     rsi, [rbx+hist_encoding+1]
        lea     rdi, [rbx+hist_encoding]
        mov     ecx, HISTORY_MAX-1
        rep movsb
        lea     rsi,[rbx+hist_source+1]
        lea     rdi,[rbx+hist_source]
        mov     ecx,HISTORY_MAX-1
        rep movsb
        mov     eax, HISTORY_MAX-1
.slot:
        pop     rdx
        mov     [rbx+hist_source+rax],dl
        mov     [rbx+tab_at], eax
        mov     dword [rbx+hist_pos+rax*4], 0
        mov     byte [rbx+hist_encoding+rax], 0
        lea     edx, [rax+1]
        mov     [rbx+tab_count], edx
        shl     eax, 11
        lea     rdi, [rbx+rax+hist_url]
        lea     rsi, [address]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        jmp     load_current
.done:
        ret

history_back:
        call    remember_scroll
        mov     rbx, [active_tab]
        cmp     dword [rbx+tab_at], 0
        je      history_done
        dec     dword [rbx+tab_at]
        jmp     load_current
history_forward:
        call    remember_scroll
        mov     rbx, [active_tab]
        mov     eax, [rbx+tab_at]
        inc     eax
        cmp     eax, [rbx+tab_count]
        jae     history_done
        mov     [rbx+tab_at], eax
        jmp     load_current
history_done:
        ret

load_current:
        call    release_download
        mov     byte [asset_mode], 0
        mov     byte [assets_paused], 0
        mov     dword [asset_count], 0
        mov     dword [asset_next], 0
        mov     dword [img_used], 0
        mov     rbx, [active_tab]
        mov     eax, [rbx+tab_at]
        mov     dl,[rbx+hist_source+rax]
        mov     [source_mode],dl
        mov     dl, [rbx+hist_encoding+rax]
        mov     [encoding_override], dl
        mov     edx, [rbx+hist_pos+rax*4]
        mov     [restore_y], edx
        shl     eax, 11
        lea     rsi, [rbx+rax]
        lea     rdi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        call    save_doc_url
        mov     byte [editing], 0
        mov     byte [popup], 0
        mov     dword [total_glyphs], 0
        mov     dword [img_count], 0
        mov     dword [anchor_count], 0
        mov     dword [link_count], 0
        mov     byte [history_listing],0
        mov     dword [focus_link], 0
        mov     dword [scroll_y], 0
        mov     dword [page_height], 0
        mov     dword [raw_size], 0
        mov     byte [document_ready],0
        mov     byte [document_docx],0
        mov     byte [document_plain],0
        mov     byte [document_encoding],0
        mov     byte [http_encoding],0
        mov     dword [paper_color], 0xffffff
        mov     byte [overflowed], 0
        mov     byte [rbx+tab_title], 0
        mov     byte [shortcut_hops],0
        mov     dword [phase], IDLE
load_document_url:
        mov     byte [page_path],0
        lea     rsi, [url]
        call    is_history_url
        je      render_history_page
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'http'
        jne     .local
        mov     al, [rsi+4]
        or      al, 32
        cmp     al, 's'
        je      .tls
        call    parse_url
        jc      .unsupported
        jmp     begin_download
.local:
        cmp     dword [rsi], 'abou'
        jne     .file
        lea     rdi, [home_uri]
        mov     ecx, 11
        repe cmpsb
        jne     .unsupported
        lea     rsi, [home_path]
        jmp     .path
.file:
        cmp     dword [rsi], 'file'
        jne     .path
        cmp     dword [rsi+4], ':///'
        jne     .unsupported
        add     rsi, 7
.path:
        call    local_path
        jc      .unsupported
        lea     rax,[page_path+5]
        cmp     rdi,rax
        jb      .read
        cmp     byte [rdi-5],'.'
        jne     .read
        mov     eax,[rdi-4]
        or      eax,0x20202020
        cmp     eax,'docx'
        je      load_docx
.read:
        lea     rdi, [page_path]
        mov     rsi, [raw]
        mov     edx, RAW_MAX
        call    load_bounded
        test    rax, rax
        js      .failed
        mov     [raw_size], eax
        call    local_document_type
        cmp     eax,1
        jne     display_document
        cmp     byte [source_mode],0
        jne     display_document
        call    read_internet_shortcut
        jc      display_document
        cmp     byte [shortcut_hops],4
        jae     .shortcut_loop
        inc     byte [shortcut_hops]
        call    http_url_changed
        jmp     load_document_url
.shortcut_loop:
        lea     rax,[shortcut_error]
        jmp     .error
.failed:
        lea     rax, [file_error]
        jmp     .error
.tls:
        lea     rax, [tls_error]
        jmp     .error
.unsupported:
        lea     rax, [bad_scheme]
.error:
        mov     [message], rax
        mov     dword [phase], FAILED
        ret

; Convert filesystem URLs to bounded native paths. The stock big distro's
; /kolibrios mount denotes the root of the system media.
local_path:
        cmp     byte [rsi], '/'
        je      .root
        cmp     word [rsi+1], ':/'
        jne     .bad
        jmp     .copy
.root:
        mov     rax, '/kolibri'
        cmp     [rsi], rax
        jne     .copy
        cmp     word [rsi+8], 'os'
        jne     .copy
        cmp     byte [rsi+10], '/'
        jne     .copy
        add     rsi, 10
.copy:
        lea     rdi, [page_path]
        mov     ecx, 127
.next:
        lodsb
        cmp     al, '#'
        je      .end
        test    al, al
        jz      .end
        test    ecx, ecx
        jz      .bad
        stosb
        dec     ecx
        jmp     .next
.end:
        mov     byte [rdi], 0
        clc
        ret
.bad:
        stc
        ret

; A local non-HTML document is shown verbatim with preformatted whitespace.
local_document_type:
        lea     rsi,[page_path]
        xor     edx,edx
.next:
        lodsb
        test    al,al
        jz      .type
        cmp     al,'/'
        jne     .dot
        xor     edx,edx
.dot:
        cmp     al,'.'
        cmove   rdx,rsi
        jmp     .next
.type:
        mov     byte [document_plain],1
        test    rdx,rdx
        jz      .out
        dec     rsi
        sub     rsi,rdx
        cmp     esi,3
        jne     .long
        mov     eax,[rdx]
        or      eax,0x20202020
        cmp     eax,0x206d7468         ; htm
        je      .html
        cmp     eax,0x206c6d78         ; xml
        je      .html
        cmp     eax,0x206c7275         ; url
        sete    al
        movzx   eax,al
        ret
.long:
        cmp     esi,4
        jne     .xhtml
        mov     eax,[rdx]
        or      eax,0x20202020
        cmp     eax,'html'
        jne     .out
        jmp     .html
.xhtml:
        cmp     esi,5
        jne     .out
        mov     eax,[rdx+1]
        or      eax,0x20202020
        cmp     eax,'html'
        jne     .out
        mov     al,[rdx]
        or      al,32
        cmp     al,'x'
        jne     .out
.html:
        mov     byte [document_plain],0
.out:
        xor     eax,eax
        ret

read_internet_shortcut:
        mov     rdi,[raw]
        mov     ecx,[raw_size]
        lea     rsi,[internet_shortcut_section]
        lea     rdx,[internet_shortcut_key]
        call    ini_value
        jc      .invalid
        test    ecx,ecx
        jz      .invalid
        cmp     ecx,URL_MAX
        ja      .invalid
        mov     rdi,rsi
        push    rcx
        xor     eax,eax
        repne scasb
        pop     rcx
        je      .invalid
        lea     rdi,[url]
        rep movsb
        mov     byte [rdi],0
        clc
        ret
.invalid:
        stc
        ret

internet_shortcut_section db 'InternetShortcut',0
internet_shortcut_key db 'URL',0
shortcut_error db 'Shortcut redirect limit reached.',0

http_url_changed:
        cmp     byte [asset_mode], 0
        jne     history_done
        mov     rbx, [active_tab]
        mov     eax, [rbx+tab_at]
        shl     eax, 11
        lea     rdi, [rbx+rax]
        lea     rsi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
save_doc_url:
        lea     rdi, [doc_url]
        lea     rsi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
sync_address:
        lea     rdi, [address]
        lea     rsi, [doc_url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        mov     rsi, rdi
        jmp     field_from_string

http_output_begin:
        cmp     byte [asset_mode], 0
        je      .page
        mov     dword [wire_size], 0
        xor     eax, eax
        ret
.page:
        mov     al,[http_text_plain]
        mov     [document_plain],al
        lea     rsi,[http_content_type]
        xor     ecx,ecx
.type_length:
        cmp     byte [rsi+rcx],0
        je      .charset
        inc     ecx
        jmp     .type_length
.charset:
        call    charset_parameter
        mov     [http_encoding],al
        mov     dword [raw_size], 0
        xor     eax, eax
        ret
http_output_write:
        cmp     byte [asset_mode], 0
        je      .page
        mov     eax, [wire_size]
        lea     rcx, [rax+rdx]
        cmp     rcx, WIRE_BYTES
        ja      .full
        mov     [wire_size], ecx
        mov     rdi, [wire]
        jmp     .copy
.page:
        mov     eax, [raw_size]
        lea     rcx, [rax+rdx]
        cmp     rcx, RAW_MAX
        ja      .full
        mov     [raw_size], ecx
        mov     rdi, [raw]
.copy:
        add     rdi, rax
        mov     rcx, rdx
        rep movsb
        xor     eax, eax
        ret
.full:
        mov     rax, -10
        ret
http_output_abort:
        cmp     byte [asset_mode], 0
        jne     http_output_commit
        mov     dword [raw_size], 0
http_output_commit:
        xor     eax, eax
        ret

display_document:
        mov     byte [document_ready],1
        mov     rax, [raw]
        mov     edx, [raw_size]
        mov     qword [rax+rdx], 0      ; bounded lookahead at end of input
        call    select_document_encoding
        call    layout_document
        call    update_tab_title
        lea     rax, [ready_text]
        cmp     byte [overflowed], 0
        je      .status
        lea     rax, [layout_full]
.status:
        mov     [message], rax
        mov     dword [phase], IDLE
        mov     eax,[restore_y]
        call    set_scroll
        cmp     dword [restore_y],0
        jne     history_done
        lea     rsi,[doc_url]
.find_fragment:
        lodsb
        test    al,al
        jz      history_done
        cmp     al,'#'
        jne     .find_fragment
        jmp     jump_anchor_name

update_tab_title:
        mov     rdi, [active_tab]
        add     rdi, tab_title
        lea     rsi,[source_title]
        mov     ecx,15
        cmp     byte [source_mode],0
        jne     copy_bounded_text
        lea     rsi, [doc_title]
        mov     ecx, 45
        cmp     byte [rsi], 0
        jne     copy_bounded_text
        lea     rsi, [doc_url]
        mov     ecx, 15
        jmp     copy_bounded_text

set_scroll:
        mov     ecx, [page_height]
        sub     ecx, VIEW_HEIGHT
        mov     edx, 0
        cmovs   ecx, edx
        cmp     eax, ecx
        cmovg   eax, ecx
        test    eax, eax
        cmovs   eax, edx
        mov     [scroll_y], eax
        ret

open_link:
        call    read_link_reference
        jc      history_done
        cmp     byte [history_listing],0
        jne     .absolute
        cmp     byte [rsi],'#'
        je      jump_anchor
.absolute:
        call    resolve_link_target
        jc      history_done
        jmp     navigate

; Read a one-based layout link index into the bounded reference buffer.
read_link_reference:
        dec     eax
        cmp     eax,[link_count]
        jae     .bad
        cmp     byte [history_listing],0
        jne     read_history_link
        lea     rdi,[links]
        mov     esi,[rdi+rax*8]
        add     rsi,[raw]
        mov     ecx,[rdi+rax*8+4]
        lea     rdi,[reference]
        rep movsb
        mov     byte [rdi],0
        lea     rsi,[reference]
        clc
        ret
.bad:
        stc
        ret

; RSI points to a terminated reference. Return the resolved target in RSI.
resolve_link_target:
        cmp     byte [history_listing],0
        jne     .done                ; the history entry already has its complete URL
        call    link_http_scheme
        test    eax,eax
        jnz     .done
        cmp     word [rsi],'//'
        je      .network
        mov     eax,dword [doc_url]
        or      eax,0x20202020
        cmp     eax,'http'
        je      .network
        cmp     byte [rsi],'/'
        je      .done
        cmp     byte [rsi],'#'
        je      .same_document
        cmp     dword [rsi],'file'
        jne     .volume_path
        cmp     dword [rsi+4],':///'
        je      .done
.volume_path:
        cmp     word [rsi+1],':/'
        jne     .relative_file
        mov     al,[rsi]
        or      al,32
        sub     al,'a'
        cmp     al,25
        jbe     .done
.relative_file:
        lea     rdi,[next_url]
        lea     rsi,[page_path]
        mov     ecx,127
        call    copy_bounded_text
        add     rdi,rax
        lea     rdx,[next_url]
.directory:
        cmp     rdi,rdx
        je      .bad
        cmp     byte [rdi-1],'/'
        je      .append
        dec     rdi
        jmp     .directory
.same_document:
        lea     rdi,[next_url]
        lea     rsi,[doc_url]
.prefix:
        lodsb
        test    al,al
        jz      .append
        cmp     al,'#'
        je      .append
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
        lea     rdx,[doc_url]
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

; Return 1 for HTTP, 2 for HTTPS, or zero for a different reference.
link_http_scheme:
        xor     eax,eax
        mov     edx,[rsi]
        or      edx,0x20202020
        cmp     edx,'http'
        jne     .done
        cmp     word [rsi+4],':/'
        jne     .tls
        cmp     byte [rsi+6],'/'
        jne     .done
        mov     eax,1
        ret
.tls:
        mov     dl,[rsi+4]
        or      dl,32
        cmp     dl,'s'
        jne     .done
        cmp     word [rsi+5],':/'
        jne     .done
        cmp     byte [rsi+7],'/'
        jne     .done
        mov     eax,2
.done:
        ret

new_tab:
        call    allocate_tab
        jc      history_done
        lea     rsi,[home_uri]
        jmp     navigate

view_source:
        cmp     byte [document_ready],0
        je      history_done
        call    allocate_tab
        jc      history_done
        lea     rsi,[doc_url]
        mov     edx,1
        jmp     navigate_with_mode

allocate_tab:
        mov     eax, [tab_total]
        cmp     eax, TAB_MAX
        jae     .full
        call    remember_scroll
        mov     eax, [tab_total]
        inc     dword [tab_total]
        mov     [tab_index], eax
        imul    eax, TAB_BYTES
        lea     rdi, [tab_store]
        add     rdi, rax
        mov     [active_tab], rdi
        mov     ecx, TAB_BYTES
        xor     eax, eax
        rep stosb
        clc
        ret
.full:
        stc
        ret

switch_tab:
        cmp     eax, [tab_total]
        jae     history_done
        push    rax
        call    remember_scroll
        pop     rax
.activate:
        mov     [tab_index], eax
        imul    eax, TAB_BYTES
        lea     rcx, [tab_store]
        add     rax, rcx
        mov     [active_tab], rax
        jmp     load_current
close_tab:
        cmp     dword [tab_total], 1
        je      quit
        mov     rdi, [active_tab]
        lea     rsi, [rdi+TAB_BYTES]
        mov     eax, [tab_index]
        dec     dword [tab_total]
        mov     ecx, [tab_total]
        sub     ecx, eax
        imul    ecx, TAB_BYTES
        rep movsb
        cmp     eax, [tab_total]
        jb      switch_tab.activate
        dec     eax
        jmp     switch_tab.activate

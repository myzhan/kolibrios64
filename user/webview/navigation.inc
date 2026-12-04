; History entries own their URL and scroll offset. Network redirects update the
; current entry, so relative links resolve against the document actually loaded.
remember_scroll:
        mov     rax, [active_tab]
        mov     ecx, [rax+tab_at]
        mov     edx, [scroll_y]
        mov     [rax+hist_pos+rcx*4], edx
        ret

navigate:
        cmp     byte [rsi], 0
        je      .done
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
        mov     eax, HISTORY_MAX-1
.slot:
        mov     [rbx+tab_at], eax
        mov     dword [rbx+hist_pos+rax*4], 0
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
        mov     dword [focus_link], 0
        mov     dword [scroll_y], 0
        mov     dword [page_height], 0
        mov     dword [raw_size], 0
        mov     dword [paper_color], 0xffffff
        mov     byte [overflowed], 0
        mov     byte [rbx+tab_title], 0
        mov     byte [page_path], 0
        mov     dword [phase], IDLE
        lea     rsi, [url]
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
        lea     rdi, [page_path]
        mov     rsi, [raw]
        mov     edx, RAW_MAX
        call    load_bounded
        test    rax, rax
        js      .failed
        mov     [raw_size], eax
        jmp     display_document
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
        mov     rax, [raw]
        mov     edx, [raw_size]
        mov     qword [rax+rdx], 0      ; bounded lookahead at end of input
        call    layout_document
        mov     rdi, [active_tab]
        add     rdi, tab_title
        lea     rsi, [doc_title]
        cmp     byte [rsi], 0
        jne     .title
        lea     rsi, [url]
.title:
        mov     ecx, 63
        call    copy_bounded_text
        lea     rax, [ready_text]
        cmp     byte [overflowed], 0
        je      .status
        lea     rax, [layout_full]
.status:
        mov     [message], rax
        mov     dword [phase], IDLE
        mov     eax, [restore_y]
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
        test    eax, eax
        jz      .done
        dec     eax
        cmp     eax, [link_count]
        jae     .done
        lea     rdi, [links]
        mov     esi, [rdi+rax*8]
        add     rsi, [raw]
        mov     ecx, [rdi+rax*8+4]
        lea     rdi, [reference]
        rep movsb
        mov     byte [rdi], 0
        lea     rsi, [reference]
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'http'
        je      navigate
        cmp     byte [rsi], '#'
        je      .fragment
        cmp     word [rsi], '//'
        je      .network
        mov     eax, dword [doc_url]
        or      eax, 0x20202020
        cmp     eax, 'http'
        je      .network
        cmp     byte [rsi], '/'
        je      navigate
        ; For a local relative path use the parent directory of this page.
        lea     rdi, [next_url]
        lea     rsi, [page_path]
        mov     ecx, 127
        call    copy_bounded_text
        lea     rdi, [next_url]
        add     rdi, rax
        lea     rdx, [next_url]
.trim:
        cmp     rdi, rdx
        je      .append
        cmp     byte [rdi-1], '/'
        je      .append
        dec     rdi
        jmp     .trim
.append:
        lea     rcx, [next_url+URL_MAX]
        sub     rcx, rdi
        lea     rsi, [reference]
        call    copy_bounded_text
        cmp     byte [rsi+rax], 0
        jne     .done
        lea     rsi, [next_url]
        jmp     navigate
.network:
        lea     rdx, [doc_url]
        call    resolve_http_against
        jc      .done
        lea     rsi, [next_url]
        jmp     navigate
.fragment:
        jmp     jump_anchor
.done:
        ret

new_tab:
        mov     eax, [tab_total]
        cmp     eax, TAB_MAX
        jae     history_done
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
        lea     rsi, [home_uri]
        jmp     navigate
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

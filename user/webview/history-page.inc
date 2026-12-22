show_history:
        cmp     byte [history_listing],0
        jne     history_done
        lea     rsi,[history_uri]
        jmp     navigate

; RSI points to a native address. ZF identifies the original internal URI.
is_history_url:
        mov     rax,'WebView:'
        cmp     [rsi],rax
        jne     .out
        mov     rax,'history'
        cmp     [rsi+8],rax
.out:
        ret

render_history_page:
        mov     byte [history_listing],1
        mov     byte [document_plain],0 ; a .url file may have selected this page
        mov     rdi,[active_tab]
        lea     rsi,[history_link_slots]
        mov     edx,HISTORY_ROWS
        call    history_rows
        mov     r13d,eax
        mov     rbx,[active_tab]
        mov     rbx,[rbx+tab_history]
        xor     r12d,r12d
        mov     rdi,[raw]
        lea     rsi,[history_header]
        mov     ecx,history_header.end-history_header
        rep movsb
.entry:
        cmp     r12d,r13d
        jae     .done
        lea     rdx,[history_link_slots]
        mov     eax,[rdx+r12*4]
        cmp     eax,-1
        je      .older
        cmp     eax,-2
        je      .newer
        imul    rax,VISIT_BYTES
        lea     r14,[rbx+rax+visit_url]
        lea     rsi,[history_link_open]
        mov     ecx,history_link_open.end-history_link_open
        rep movsb
        mov     rsi,r14
        call    escape_history_html
        mov     ax,'">'
        stosw
        mov     rsi,r14
        call    escape_history_html
        lea     rsi,[history_link_close]
        mov     ecx,history_link_close.end-history_link_close
        rep movsb
        jmp     .next
.older:
        lea     rsi,[history_older]
        mov     ecx,history_older.end-history_older
        jmp     .button
.newer:
        lea     rsi,[history_newer]
        mov     ecx,history_newer.end-history_newer
.button:
        rep movsb
.next:
        inc     r12d
        jmp     .entry
.done:
        sub     rdi,[raw]
        mov     [raw_size],edi
        jmp     display_document

; A capped history entry expands to at most six bytes per URL byte, twice.
; The attribute is valid HTML, while clicks use the original undecoded URL.
escape_history_html:
.next:
        lodsb
        test    al,al
        jz      .out
        cmp     al,'&'
        je      .amp
        cmp     al,'<'
        je      .lt
        cmp     al,'>'
        je      .gt
        cmp     al,'"'
        je      .quote
        stosb
        jmp     .next
.amp:
        mov     eax,'&amp'
        stosd
        mov     al,';'
        stosb
        jmp     .next
.lt:
        mov     eax,'&lt;'
        stosd
        jmp     .next
.gt:
        mov     eax,'&gt;'
        stosd
        jmp     .next
.quote:
        mov     eax,'&quo'
        stosd
        mov     ax,'t;'
        stosw
        jmp     .next
.out:
        ret

; The pager changes only the displayed slice, never the history cursor.
open_history_link:
        lea     ecx,[rax-1]
        cmp     ecx,HISTORY_ROWS+2
        jae     history_done
        cmp     ecx,[link_count]
        jae     history_done
        lea     rdx,[history_link_slots]
        mov     edx,[rdx+rcx*4]
        test    edx,edx
        jns     open_link.read
        mov     rbx,[active_tab]
        call    current_visit
        cmp     edx,-1
        jne     .newer
        inc     dword [rax+visit_page]
        jmp     .redraw
.newer:
        dec     dword [rax+visit_page]
.redraw:
        mov     dword [restore_y],0
        mov     dword [scroll_y],0
        mov     dword [focus_link],0
        mov     dword [link_count],0
        jmp     render_history_page

read_history_link:
        cmp     eax,HISTORY_ROWS+2
        jae     .pager
        lea     rdx,[history_link_slots]
        mov     eax,[rdx+rax*4]
        mov     rsi,[active_tab]
        cmp     eax,[rsi+tab_count]
        jae     .pager
        imul    rax,VISIT_BYTES
        mov     rsi,[rsi+tab_history]
        lea     rsi,[rsi+rax+visit_url]
        lea     rdi,[reference]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     rsi,rdi
        clc
        ret
.pager:
        stc
        ret

history_older db '<a href="#older">Older visits</a><br>'
.end:
history_newer db '<a href="#newer">Newer visits</a><br>'
.end:
history_uri db 'WebView:history',0
history_header db '<html><title>History</title><body><b>Visited pages</b><br>'
.end:
history_link_open db '<a href="'
.end:
history_link_close db '</a><br>'
.end:

assert VISIT_BYTES = 4112 & visit_url = 16
if HISTORY_ROWS*(12*URL_MAX+history_link_open.end-history_link_open+2+history_link_close.end-history_link_close)+history_header.end-history_header+history_older.end-history_older+history_newer.end-history_newer > RAW_STORAGE
        err 'WebView history exceeds the document buffer'
end if

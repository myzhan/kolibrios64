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
        mov     rbx,[active_tab]
        xor     r12d,r12d
        xor     r13d,r13d
        mov     rdi,[raw]
        lea     rsi,[history_header]
        mov     ecx,history_header.end-history_header
        rep movsb
.entry:
        cmp     r12d,[rbx+tab_at]
        jae     .done
        mov     eax,r12d
        imul    eax,URL_MAX+1
        lea     r14,[rbx+rax+hist_url]
        mov     rsi,r14
        call    is_history_url
        je      .next
        cmp     byte [r14],0
        je      .next
        lea     rdx,[history_link_slots]
        mov     [rdx+r13],r12b
        inc     r13d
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

read_history_link:
        lea     rdx,[history_link_slots]
        movzx   eax,byte [rdx+rax]
        imul    eax,URL_MAX+1
        mov     rsi,[active_tab]
        lea     rsi,[rsi+rax+hist_url]
        lea     rdi,[reference]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     rsi,rdi
        clc
        ret

history_uri db 'WebView:history',0
history_header db '<html><title>History</title><body><b>Visited pages</b><br>'
.end:
history_link_open db '<a href="'
.end:
history_link_close db '</a><br>'
.end:

if (HISTORY_MAX-1)*(12*URL_MAX+history_link_open.end-history_link_open+2+history_link_close.end-history_link_close)+history_header.end-history_header > RAW_STORAGE
        err 'WebView history exceeds the document buffer'
end if

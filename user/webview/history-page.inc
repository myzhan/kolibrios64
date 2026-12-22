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
        mov     rcx,[raw]
        mov     r8d,RAW_STORAGE
        call    history_render
        mov     [raw_size],eax
        jmp     display_document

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

history_uri db 'WebView:history',0
assert VISIT_BYTES = 4112 & visit_url = 16

; Real tab operations with a tiny document pool. Loading and rendering only
; publish the current buffer and report how often the renderer runs.
RESOLVE = 2
RECEIVING = 4
CLIENT_W = 748
TAB_MAX = 5
TAB_DEFAULT_WIDTH = 220
TAB_HEIGHT = 20
URL_MAX = 31
PROCESS_PATH_BYTES = 32
RAW_STORAGE = 64
include 'user/webview/tab-state.inc'
virtual at rbp
tab_store rq 1
tab_total rd 1
phase rd 1
asset_mode db 1
tab_index rd 1
tab_width rd 1
active_tab rq 1
raw rq 1
raw_size rd 1
document_ready db 1
document_docx db 1
document_plain db 1
http_encoding db 1
encoding_override db 1
history_listing db 1
message rq 1
page_path rb PROCESS_PATH_BYTES
doc_url rb URL_MAX+1
test_metadata rb TAB_MAX*TAB_BYTES
test_pool rb TAB_MAX*(RAW_STORAGE+8)
test_draws rd 1
test_mode rd 1
assert $-rbp <= 8192
end virtual

tab_test:
        lea     rax,[test_metadata]
        mov     [tab_store],rax
        mov     [active_tab],rax
        mov     dword [tab_total],1
        lea     rax,[test_pool]
        mov     [raw],rax
        lea     rcx,[rax+RAW_STORAGE+8]
        call    initialize_tab_buffers
        mov     dword [raw_size],4
        mov     dword [rax],'BODY'
        mov     byte [document_ready],1
        mov     byte [document_plain],1
        mov     byte [http_encoding],3
        mov     byte [encoding_override],2
        mov     dword [page_path],'/a'
        call    close_tab
        cmp     dword [tab_total],1
        jne     .failed
        call    view_source
        cmp     dword [test_mode],0x201
        jne     .failed
        cmp     dword [tab_total],2
        jne     .failed
        mov     rax,[raw]
        cmp     dword [rax],'BODY'
        jne     .failed
        mov     dword [rax],'VIEW'
        mov     byte [document_plain],0
        mov     byte [http_encoding],1
        mov     dword [page_path],'/v'
.more:
        call    allocate_tab
        jc      .failed
        mov     rbx,[active_tab]
        mov     rax,[rbx+tab_raw]
        mov     [raw],rax
        mov     ecx,[tab_total]
        mov     [rax],ecx
        cmp     ecx,4
        jb      .more
        jne     .full
        call    measure_tabs
        cmp     dword [tab_width],181
        jne     .failed
        jmp     .more
.full:
        call    measure_tabs
        cmp     dword [tab_width],149
        jne     .failed
        call    allocate_tab
        jnc     .failed
        cmp     dword [tab_total],5
        jne     .failed
        cmp     dword [tab_index],4
        jne     .failed
        mov     eax,2
        call    close_tab_at
        cmp     dword [tab_index],3
        jne     .failed
        mov     rax,[raw]
        cmp     dword [rax],5
        jne     .failed
        call    allocate_tab
        jc      .failed
        mov     rbx,[active_tab]
        mov     rax,[rbx+tab_raw]
        mov     [raw],rax
        mov     dword [rax],'NEW'
        mov     dword [phase],RECEIVING
        xor     eax,eax
        call    switch_tab
        cmp     dword [tab_index],4
        jne     .failed
        mov     dword [phase],0
        xor     eax,eax
        call    switch_tab
        mov     rax,[raw]
        cmp     dword [rax],'BODY'
        jne     .failed
        cmp     byte [document_plain],1
        jne     .failed
        cmp     byte [http_encoding],3
        jne     .failed
        cmp     word [page_path],'/a'
        jne     .failed
        call    close_tab
        mov     rax,[raw]
        cmp     dword [rax],'VIEW'
        jne     .failed
        cmp     byte [document_plain],0
        jne     .failed
        mov     eax,1
        call    switch_tab
        mov     rax,[raw]
        cmp     dword [rax],4
        jne     .failed
        mov     eax,2
        call    switch_tab
        mov     rax,[raw]
        cmp     dword [rax],5
        jne     .failed
        mov     eax,3
        call    switch_tab
        mov     rax,[raw]
        cmp     dword [rax],'NEW'
        jne     .failed
        cmp     dword [test_draws],6
        jne     .failed
        mov     eax,1
        jmp     .done
.failed:
        xor     eax,eax
.done:
        pop     rbx
        pop     rbp
        ret

include 'user/common/fileio.inc'
include 'user/webview/tabs.inc'
home_uri db 0
link_tab_limit db 0
history_no_memory db 0
; The native allocator and the original history code are covered by the
; separate history driver. These tabs contain only snapshot documents.
history_prepare:
        mov     eax,1
        ret
history_release:
select_document_encoding:
select_page_base:
address_focus:
history_done:
        ret
layout_loaded_document:
        inc     dword [test_draws]
        ret
navigate:
navigate_with_mode:
        mov     [test_mode],edx
load_current:
        mov     rbx,[active_tab]
        mov     rax,[rbx+tab_raw]
        mov     [raw],rax
        cmp     byte [rbx+tab_saved],0
        jne     restore_tab_document
quit:
        ud2

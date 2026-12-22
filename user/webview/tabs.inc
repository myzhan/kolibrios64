; RBX is the tab. Only use the returned entry until the next navigation.
current_visit:
        mov     eax,[rbx+tab_active]
        dec     eax
        imul    rax,VISIT_BYTES
        add     rax,[rbx+tab_history]
        ret

remember_scroll:
        mov     rbx,[active_tab]
        cmp     dword [rbx+tab_active],0
        je      .done
        call    current_visit
        mov     edx,[scroll_y]
        mov     [rax+visit_scroll],edx
.done:
        ret

; RAX points at the original document area. RCX points past the shared
; renderer, sheet cache and CJK font. Tab moves copy only metadata.
initialize_tab_buffers:
        mov     rdi,[tab_store]
        mov     [rdi+tab_raw],rax
        mov     edx,TAB_MAX-1
.more:
        add     rdi,TAB_BYTES
        mov     [rdi+tab_raw],rcx
        add     rcx,RAW_STORAGE+8
        dec     edx
        jnz     .more
        ret

assert TAB_DEFAULT_WIDTH = 220 & TAB_HEIGHT = 20 & CLIENT_W = 748 & TAB_MAX = 5
assert RESOLVE = 2 & RECEIVING = 4
; Native callers may enter with either stack alignment.
macro tab_call target
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    target
        mov     rsp,rbp
        pop     rbp
end macro

measure_tabs:
        mov     edi,[tab_total]
        tab_call GetTabWidth
        mov     [tab_width],eax
        ret

save_tab_document:
        call    remember_scroll
        mov     rbx,[active_tab]
        mov     byte [rbx+tab_saved],0
        cmp     byte [document_ready],0
        je      .done
        ; The history page's link indices must be rebuilt with the list.
        cmp     byte [history_listing],0
        je      save_tab_metadata
.done:
        ret
save_tab_metadata:
        mov     al,[document_plain]
        mov     [rbx+tab_plain],al
        mov     al,[document_docx]
        mov     [rbx+tab_docx],al
        mov     al,[http_encoding]
        mov     [rbx+tab_http_encoding],al
        mov     eax,[raw_size]
        mov     [rbx+tab_size],eax
        lea     rdi,[rbx+tab_path]
        lea     rsi,[page_path]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        mov     byte [rbx+tab_saved],1
        ret

; Rebuild derived records with the current font settings. Never reissue
; the original request or follow a second meta refresh on activation.
restore_tab_document:
        mov     byte [rbx+tab_saved],0
        mov     al,[rbx+tab_plain]
        mov     [document_plain],al
        mov     al,[rbx+tab_docx]
        mov     [document_docx],al
        mov     al,[rbx+tab_http_encoding]
        mov     [http_encoding],al
        mov     eax,[rbx+tab_size]
        mov     [raw_size],eax
        mov     rdi,[raw]
        mov     qword [rdi+rax],0
        lea     rsi,[rbx+tab_path]
        lea     rdi,[page_path]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        mov     byte [document_ready],1
        call    select_document_encoding
        call    select_page_base
        jmp     layout_loaded_document

new_tab:
        call    allocate_tab
        jc      history_done
        lea     rsi,[home_uri]
        call    navigate
        jmp     address_focus

view_source:
        cmp     byte [document_ready],0
        je      history_done
        call    allocate_tab
        jc      history_done
        ; Source must describe the response on screen, even for a POST
        ; or a URL that is no longer available.
        mov     rbx,[active_tab]
        mov     rdi,[rbx+tab_raw]
        mov     rsi,[raw]
        mov     ecx,[raw_size]
        rep movsb
        call    save_tab_metadata
        lea     rsi,[doc_url]
        mov     edx,1
        mov     dh,[encoding_override]
        jmp     navigate_with_mode

allocate_tab:
        lea     rdi,[tab_store]
        mov     esi,TAB_BYTES
        tab_call TabPrepare
        test    rax,rax
        jz      .full
        mov     rdi,rax
        call    history_prepare
        test    eax,eax
        jz      .memory
        call    save_tab_document
        mov     edx,[tab_total]
        call    set_active_tab
        clc
        ret
.memory:
        lea     rax,[history_no_memory]
        jmp     .report
.full:
        lea     rax,[link_tab_limit]
.report:
        mov     [message],rax
        stc
        ret

switch_tab:
        mov     esi,eax
        lea     rdi,[tab_store]
        mov     edx,[phase]
        movzx   ecx,byte [asset_mode]
        push    rsi
        tab_call EventTabClick
        pop     rdx
        test    eax,eax
        jz      history_done
        push    rdx
        call    save_tab_document
        pop     rdx
        call    set_active_tab
        jmp     load_current

set_active_tab:
        lea     rdi,[tab_store]
        mov     esi,TAB_BYTES
        tab_call TabActivate
        ret

close_tab:
        mov     eax,[tab_index]
close_tab_at:
        cmp     eax,[tab_total]
        jae     history_done
        cmp     dword [tab_total],1
        je      history_done
        push    rax
        imul    edi,eax,TAB_BYTES
        add     rdi,[tab_store]
        call    history_release
        pop     rdx
        lea     rdi,[tab_store]
        mov     esi,TAB_BYTES
        tab_call EventTabClose
        test    eax,eax
        jnz     load_current
        ret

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

; Match GetTabWidth in the original tabs.h. At capacity the plus button
; disappears and the full client width is available to the tabs.
measure_tabs:
        mov     ecx,[tab_total]
        mov     eax,CLIENT_W
        cmp     ecx,TAB_MAX
        je      .divide
        sub     eax,TAB_HEIGHT+2
.divide:
        xor     edx,edx
        div     ecx
        mov     ecx,TAB_DEFAULT_WIDTH
        cmp     eax,ecx
        cmova   eax,ecx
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
        mov     eax, [tab_total]
        cmp     eax, TAB_MAX
        jae     .full
        imul    eax,TAB_BYTES
        add     rax,[tab_store]
        mov     rdi,rax
        mov     ecx,tab_raw
        xor     eax,eax
        rep stosb
        sub     rdi,tab_raw
        call    history_prepare
        test    eax,eax
        jz      .memory
        call    save_tab_document
        mov     eax,[tab_total]
        inc     dword [tab_total]
        call    set_active_tab
        clc
        ret
.memory:
        lea     rax,[history_no_memory]
        mov     [message],rax
        stc
        ret
.full:
        lea     rax,[link_tab_limit]
        mov     [message],rax
        stc
        ret

switch_tab:
        ; A pending main response belongs to the current tab. Its request
        ; may be a POST that cannot be replayed when the tab is restored.
        cmp     byte [asset_mode],0
        jne     .check
        mov     ecx,[phase]
        sub     ecx,RESOLVE
        cmp     ecx,RECEIVING-RESOLVE
        jbe     history_done
.check:
        cmp     eax, [tab_total]
        jae     history_done
        cmp     eax,[tab_index]
        je      history_done
        push    rax
        call    save_tab_document
        pop     rax
.activate:
        call    set_active_tab
        jmp     load_current

set_active_tab:
        mov     [tab_index], eax
        imul    eax, TAB_BYTES
        mov     rcx, [tab_store]
        add     rax, rcx
        mov     [active_tab], rax
        ret

close_tab:
        mov     eax,[tab_index]
close_tab_at:
        cmp     eax,[tab_total]
        jae     history_done
        cmp     dword [tab_total], 1
        je      history_done
        mov     edx,eax
        imul    eax,TAB_BYTES
        mov     rdi,[tab_store]
        add     rdi,rax
        push    rdi
        push    rdx
        call    history_release
        pop     rdx
        pop     rdi
        mov     r8,[rdi+tab_raw]
        lea     rsi, [rdi+TAB_BYTES]
        dec     dword [tab_total]
        mov     ecx, [tab_total]
        sub     ecx,edx
        imul    ecx, TAB_BYTES
        rep movsb
        ; Recycle the removed slot's buffer, never the shifted tab's.
        mov     [rdi+tab_raw],r8
        mov     eax,[tab_index]
        cmp     eax,edx
        je      .active_closed
        jbe     history_done
        dec     eax
        jmp     set_active_tab           ; retain the current page and transfer
.active_closed:
        cmp     eax,[tab_total]
        jb      switch_tab.activate
        dec     eax
        jmp     switch_tab.activate

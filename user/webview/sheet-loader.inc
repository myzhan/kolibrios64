; The document owns raw. Stylesheets and images take turns using wire.
; Resolve only after the metadata scan so a late BASE applies to every link.
prepare_sheets:
        mov     eax,[sheet_prepared]
.next:
        cmp     eax,[sheet_links]
        jae     .out
        inc     dword [sheet_prepared]
        push    rax
        call    sheet_target
        jc      .skip
        mov     eax,[rsp]
        call    remember_sheet_target
        jc      .skip
        call    link_http_scheme
        test    eax,eax
        jz      .local
        mov     eax,[rsp]
        imul    eax,SL_BYTES
        lea     rdi,[sheet_list]
        mov     dword [rdi+rax+sl_remote],1
        inc     dword [sheet_remote_count]
        jmp     .skip
.local:
        cmp     byte [page_network],0
        jne     .skip
        cmp     dword [rsi],'file'
        jne     .path
        cmp     dword [rsi+4],':///'
        jne     .skip
        add     rsi,7
.path:
        lea     rdi,[img_path]
        call    local_file_path
        jc      .skip
        lea     rdi,[img_path]
        mov     rsi,[wire]
        mov     edx,WIRE_BYTES
        call    load_bounded
        test    rax,rax
        jle     .skip
        mov     edx,eax
        mov     eax,[rsp]
        mov     rsi,[wire]
        call    sheet_import
.skip:
        pop     rax
        inc     eax
        jmp     .next
.out:
        ret

; Start at most one HTTP transfer. CF clear when the image queue may run.
start_sheet:
.next:
        mov     eax,[sheet_next]
        cmp     eax,[sheet_links]
        jae     .done
        inc     dword [sheet_next]
        mov     edx,eax
        imul    edx,SL_BYTES
        lea     rdi,[sheet_list]
        cmp     dword [rdi+rdx+sl_remote],0
        je      .next
        inc     dword [sheet_remote_started]
        imul    eax,URL_MAX+1
        lea     rsi,[sheet_addresses]
        add     rsi,rax
        lea     rdi,[url]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     byte [asset_mode],ASSET_SHEET
        call    parse_url
        jc      .failed
        call    cache_lookup
        jnc     .download
        call    finish_sheet
        mov     byte [asset_mode],0
        jmp     .next
.download:
        call    begin_download
        cmp     dword [phase],FAILED
        je      .failed
        stc
        ret
.failed:
        mov     byte [asset_mode],0
        mov     dword [phase],IDLE
        lea     rax,[ready_text]
        mov     [message],rax
        jmp     .next
.done:
        clc
        ret

finish_sheet:
        mov     eax,[sheet_next]
        dec     eax
        ; Relative imports use the effective URL after HTTP redirects.
        push    rax
        imul    eax,URL_MAX+1
        lea     rdi,[sheet_addresses]
        add     rdi,rax
        lea     rsi,[url]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        pop     rax
        mov     edx,[wire_size]
        mov     rsi,[wire]
        mov     ecx,[sheet_count]
        push    rcx
        call    sheet_import
        call    prepare_sheets
        pop     rcx
        cmp     ecx,[sheet_count]
        je      .done
        ; No remote images have started. Rebuild their queue because
        ; new display and dimension rules can change converter requests.
        mov     dword [asset_count],0
        mov     dword [asset_next],0
        call    layout_document
        mov     eax,[scroll_y]
        call    set_scroll
.done:
        ret

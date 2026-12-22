http_output_begin:
        cmp     byte [asset_mode], 0
        je      .page
        mov     dword [wire_size], 0
        xor     eax, eax
        ret
.page:
if defined WEBVIEW_HANDOFF
        call    transfer_classify
        test    eax,eax
        jnz     transfer_begin
end if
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
if defined WEBVIEW_HANDOFF
        cmp     qword [transfer_writer],0
        jne     transfer_write
end if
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
if defined WEBVIEW_HANDOFF
        cmp     qword [transfer_writer],0
        jne     transfer_abort
end if
        cmp     byte [asset_mode], 0
        jne     .out
        mov     dword [raw_size], 0
.out:
        xor     eax,eax
        ret
http_output_commit:
if defined WEBVIEW_HANDOFF
        cmp     qword [transfer_writer],0
        jne     transfer_commit
end if
        call    cache_store
        xor     eax, eax
        ret

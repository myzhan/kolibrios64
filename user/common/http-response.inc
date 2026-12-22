; Incremental RFC 9112 response framing. R12..R13 is one arbitrary TCP read.
; Only completed body spans are appended, never status, chunk or trailer bytes.
consume_response:
.next:
        cmp     r12, r13
        jae     .out
        mov     eax, [body_state]
        cmp     eax, H_DONE
        jae      .out
        cmp     eax, H_LENGTH
        je      .body
        cmp     eax, H_TO_EOF
        je      .body
        cmp     eax, H_CHUNK_DATA
        je      .body
        mov     bl, [r12]
        inc     r12
        cmp     eax, H_CHUNK_CR
        je      .after_data
        cmp     eax, H_CHUNK_LF
        je      .after_cr
        cmp     eax, H_CHUNK
        je      .line
        inc     dword [header_bytes]
        cmp     dword [header_bytes], HTTP_HEADER_LIMIT
        ja      download_http_error
.line:
        cmp     byte [line_cr], 0
        jne     .end_line
        cmp     bl, 13
        je      .cr
        cmp     bl, 9
        je      .store
        cmp     bl, 32
        jb      download_http_error
        cmp     bl, 127
        je      download_http_error
.store:
        mov     ecx, [line_len]
        cmp     ecx, HTTP_LINE_MAX
        jae     download_http_error
        lea     rdi, [header_line]
        mov     [rdi+rcx], bl
        inc     dword [line_len]
        jmp     .next
.cr:
        mov     byte [line_cr], 1
        jmp     .next
.end_line:
        cmp     bl, 10
        jne     download_http_error
        mov     byte [line_cr], 0
        lea     rsi, [header_line]
        mov     ecx, [line_len]
        mov     byte [rsi+rcx], 0
        mov     dword [line_len], 0
if defined HTTP_RAW_RESPONSE
        call    http_capture_line
end if
        call    process_line
if defined HTTP_RAW_RESPONSE
        jc      http_invalid_header
else
        jc      download_http_error
end if
        cmp     dword [phase], FAILED
        je      .out
        jmp     .next
.after_data:
        cmp     bl, 13
        jne     download_http_error
        mov     dword [body_state], H_CHUNK_LF
        jmp     .next
.after_cr:
        cmp     bl, 10
        jne     download_http_error
        mov     dword [body_state], H_CHUNK
        jmp     .next
.body:
        mov     r14, r13
        sub     r14, r12
        cmp     eax, H_TO_EOF
        je      .append
        cmp     r14, [remain]
        cmova   r14, [remain]
.append:
        mov     rsi, r12
        mov     rdx, r14
        call    http_output_write
        test    rax, rax
        jnz     download_write_error
        add     r12, r14
        add     [total_read], r14
        cmp     dword [body_state], H_TO_EOF
        je      .next
        sub     [remain], r14
        jnz     .next
        mov     eax, H_CHUNK_CR
        cmp     dword [body_state], H_CHUNK_DATA
        je      .advance
        mov     eax, H_DONE
.advance:
        mov     [body_state], eax
        jmp     .next
.out:
        ret

process_line:
        cmp     dword [body_state], H_STATUS
        je      .status
        cmp     dword [body_state], H_CHUNK
        je      .chunk
        test    ecx, ecx
        jz      .end_headers
        ; A field name consists exclusively of token characters. In
        ; particular, leading whitespace and space before ':' are invalid.
        mov     r8, rsi
.name:
        lodsb
        cmp     al, ':'
        je      .value
        cmp     al, '0'
        jb      .punctuation
        cmp     al, '9'
        jbe     .name
        mov     dl, al
        or      dl, 32
        cmp     dl, 'a'
        jb      .punctuation
        cmp     dl, 'z'
        jbe     .name
.punctuation:
        test    al, al
        jz      .bad
        lea     rdi, [token_punctuation]
        mov     ecx, token_punctuation.end-token_punctuation
        repne scasb
        jne     .bad
        jmp     .name
.value:
        lea     rcx, [rsi-1]
        sub     rcx, r8
        jz      .bad
        cmp     dword [body_state], H_TRAILERS
        je      .ok
        mov     r9, rsi
.leading:
        mov     al, [r9]
        cmp     al, ' '
        je      .skip
        cmp     al, 9
        jne     .trim
.skip:
        inc     r9
        jmp     .leading
.trim:
        mov     rdi, r9
        xor     eax, eax
        mov     edx, ecx
        mov     ecx, HTTP_LINE_MAX+1
        repne scasb
        dec     rdi
.trailing:
        cmp     rdi, r9
        je      .field
        cmp     byte [rdi-1], ' '
        je      .strip
        cmp     byte [rdi-1], 9
        jne     .field
.strip:
        dec     rdi
        mov     byte [rdi], 0
        jmp     .trailing
.field:
if defined HTTP_RESPONSE_CACHE
        call    cache_field
end if
if defined HTTP_SESSION_COOKIES
        cmp     edx,10
        jne     .other
        lea     rdi,[cookie_field]
        call    field_equals
        jne     .ok
        call    cookie_receive
        jmp     .ok
.other:
end if
if defined HTTP_CAPTURE_CONTENT_TYPE
        cmp     edx,12
        je      .content_type
end if
        cmp     edx, 8
        je      .location
        cmp     edx, 19
        je      .disposition
        cmp     edx, 14
        jne     .transfer
        lea     rdi, [length_field]
        call    field_equals
        jne     .ok
        mov     rsi, r9
        cmp     byte [rsi], 0
        je      .bad
        xor     ebx, ebx
.decimal:
        movzx   eax, byte [rsi]
        inc     rsi
        test    al, al
        jz      .length
        sub     eax, '0'
        cmp     eax, 9
        ja      .bad
        imul    rbx, 10
        jo      .bad
        add     rbx, rax
        jo      .bad
        jmp     .decimal
.length:
        cmp     byte [has_length], 0
        je      .save_length
        cmp     [expected], rbx
        jne     .bad
.save_length:
        mov     [expected], rbx
        mov     byte [has_length], 1
        jmp     .ok
.location:
        lea     rdi, [location_field]
        call    field_equals
        jne     .ok
        cmp     byte [location], 0
        jne     .bad
        mov     rsi, r9
        lea     rdi, [location]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        cmp     byte [rsi+rax], 0
        jne     .bad
        jmp     .ok
.disposition:
        lea     rdi, [disposition_field]
        call    field_equals
        jne     .ok
if defined HTTP_CAPTURE_CONTENT_TYPE
        mov     r8,r9
        lea     rdi,[attachment_token]
        mov     edx,10
        call    field_equals
        jne     .filename
        mov     al,[rsi]
        test    al,al
        jz      .attachment
        cmp     al,';'
        je      .attachment
        cmp     al,' '
        je      .attachment
        cmp     al,9
        jne     .filename
.attachment:
        mov     byte [http_attachment],1
.filename:
end if
        mov     rsi, r9
        lea     rdi,[content_name]
        call    read_attachment_name
        jmp     .ok
if defined HTTP_CAPTURE_CONTENT_TYPE
.content_type:
        lea     rdi,[type_field]
        call    field_equals
        jne     .ok
        mov     byte [http_text_plain],0
        mov     rsi,r9
        lea     rdi,[http_content_type]
        mov     ecx,HTTP_LINE_MAX
        call    copy_bounded_text
        mov     r8,r9
        mov     edx,10
        lea     rdi,[plain_type]
        call    field_equals
        jne     .ok
        mov     al,[r9+10]
        test    al,al
        jz      .plain
        cmp     al,';'
        je      .plain
        cmp     al,' '
        je      .plain
        cmp     al,9
        jne     .ok
.plain:
        mov     byte [http_text_plain],1
        jmp     .ok
end if
.transfer:
        cmp     edx, 17
        jne     .ok
        lea     rdi, [transfer_field]
        call    field_equals
        jne     .ok
        cmp     byte [chunked], 0
        jne     .bad
        mov     edx, 7
        mov     r8, r9
        lea     rdi, [chunked_field]
        call    field_equals
        jne     .bad
        cmp     byte [r9+7], 0
        jne     .bad
        mov     byte [chunked], 1
.ok:
        clc
        ret
.bad:
        stc
        ret
.status:
        cmp     ecx, 12
        jb      .bad
        cmp     dword [rsi], 'HTTP'
        jne     .bad
        cmp     word [rsi+4], '/1'
        jne     .bad
        cmp     byte [rsi+6], '.'
        jne     .bad
        mov     al, [rsi+7]
        sub     al, '0'
        cmp     al, 1
        ja      .bad
        cmp     byte [rsi+8], ' '
        jne     .bad
        cmp     byte [rsi+12], 0
        je      .code
        cmp     byte [rsi+12], ' '
        jne     .bad
.code:
        add     rsi, 9
        mov     ecx, 3
        xor     edx, edx
.digit:
        lodsb
        movzx   eax, al
        sub     eax, '0'
        cmp     eax, 9
        ja      .bad
        imul    edx, 10
        add     edx, eax
        loop    .digit
        cmp     edx, 100
        jb      .bad
        cmp     edx, 101
        je      .bad
if ~ defined HTTP_RAW_RESPONSE
        cmp     edx, 300
        jb      .accepted
        cmp     edx, 301
        je      .accepted
        cmp     edx, 302
        je      .accepted
        cmp     edx, 303
        je      .accepted
        cmp     edx, 307
        je      .accepted
        cmp     edx, 308
        jne     .bad
.accepted:
end if
        mov     [status_code], edx
        mov     dword [body_state], H_FIELDS
        jmp     .ok
.end_headers:
        cmp     dword [body_state], H_TRAILERS
        je      .complete
        cmp     dword [status_code], 200
        jae     .final
        ; An interim response (e.g. 103) cannot supply a final Location.
        mov     byte [content_name],0
        mov     byte [location], 0
        mov     dword [body_state], H_STATUS
        mov     byte [has_length], 0
        mov     byte [chunked], 0
if defined HTTP_CAPTURE_CONTENT_TYPE
        mov     byte [http_text_plain],0
        mov     byte [http_attachment],0
        mov     byte [http_content_type],0
end if
        jmp     .ok
.final:
if ~ defined HTTP_RAW_RESPONSE
        cmp     dword [status_code], 300
        jb      .open_output
        cmp     byte [location], 0
        je      .bad
        mov     dword [body_state], H_REDIRECT
        jmp     .ok
end if
.open_output:
        ; Reject ambiguous framing before opening a file or moving a socket.
        cmp     byte [chunked],0
        je      .begin
        cmp     byte [has_length],0
        jne     .bad
.begin:
        call    http_output_begin
        test    rax, rax
        jz      .opened
        call    download_file_error
        jmp     .ok
.opened:
        mov     byte [staged], 1
if defined WEBVIEW_HANDOFF
        cmp     qword [transfer_writer],0
        jne     .complete              ; DL owns the body and any prefetched bytes
end if
        cmp     dword [status_code], 204
        je      .complete
        cmp     byte [chunked], 0
        je      .fixed
        mov     dword [body_state], H_CHUNK
        jmp     .ok
.fixed:
        mov     dword [body_state], H_TO_EOF
        cmp     byte [has_length], 0
        je      .ok
        mov     rax, [expected]
        mov     [remain], rax
        test    rax, rax
        jz      .complete
        mov     dword [body_state], H_LENGTH
        jmp     .ok
.complete:
        mov     dword [body_state], H_DONE
        jmp     .ok
.chunk:
        test    ecx, ecx
        jz      .bad
        xor     edx, edx
        xor     ebx, ebx
.hex:
        lodsb
        test    al, al
        jz      .size
        cmp     al, ';'
        je      .size
        sub     al, '0'
        cmp     al, 9
        jbe     .hex_digit
        add     al, '0'
        or      al, 32
        sub     al, 'a'
        cmp     al, 5
        ja      .bad
        add     al, 10
.hex_digit:
        movzx   eax, al
        mov     rcx, rbx
        shr     rcx, 59
        jnz     .bad
        shl     rbx, 4
        add     rbx, rax
        inc     edx
        jmp     .hex
.size:
        test    edx, edx
        jz      .bad
        mov     [remain], rbx
        mov     dword [body_state], H_TRAILERS
        test    rbx, rbx
        jz      .ok
        mov     dword [body_state], H_CHUNK_DATA
        jmp     .ok

include 'http-filename.inc'

length_field db 'content-length'
transfer_field db 'transfer-encoding'
if defined HTTP_CAPTURE_CONTENT_TYPE
type_field db 'content-type'
plain_type db 'text/plain'
end if
chunked_field db 'chunked'
token_punctuation db "!#$%&'*+-.^_",96,'|~'
.end:

location_field db 'location'
if defined HTTP_CAPTURE_CONTENT_TYPE
attachment_token db 'attachment'
end if
disposition_field db 'content-disposition'

; Resolve Location against the effective HTTP URL. Fragment-only loops and
; redirect cycles share the original Download Manager's four-hop limit.
if ~ defined HTTP_RAW_RESPONSE
follow_redirect:
        inc     dword [redirects]
        cmp     dword [redirects], 5
        jae     download_http_error
        lea     rsi, [location]
        call    resolve_http_reference
        jc      download_http_error
        call    close_http_connection
        lea     rsi, [next_url]
        lea     rdi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
if defined HTTP_POST_FORMS
        call    form_redirect
else
        call    parse_url
end if
        jc      download_http_error
        call    http_url_changed
        jmp     start_http_request
end if

; RSI = nonempty terminated URI reference (<= URL_MAX). Write next_url.
resolve_http_reference:
        lea     rdx, [url]
resolve_http_against:
        mov     r8, rsi
        lea     rdi, [next_url]
        mov     ecx, URL_MAX
        push    rdx
        call    link_http_scheme
        pop     rdx
        test    eax,eax
        jnz     .append
        cmp     word [rsi], '//'
        jne     .base
        mov     eax, 'http'
        stosd
        mov     eax,[rdx]
        or      eax,0x20202020
        cmp     eax,'http'
        jne     .colon
        mov     al,[rdx+4]
        or      al,32
        cmp     al,'s'
        jne     .colon
        stosb
        dec     ecx
.colon:
        mov     al, ':'
        stosb
        sub     ecx, 5
        jmp     .append
.base:
        mov     r10, rsi
.scheme:
        mov     al, [r10]
        test    al, al
        jz      .origin
        cmp     al, ':'
        je      .bad
        cmp     al, '/'
        je      .origin
        cmp     al, '?'
        je      .origin
        cmp     al, '#'
        je      .origin
        inc     r10
        jmp     .scheme
.origin:
        mov     rsi, rdx
        lea     r10, [rsi+7]
        cmp     byte [rsi+4],':'
        je      .host
        inc     r10
.host:
        mov     al, [r10]
        test    al, al
        jz      .cut
        cmp     al, '/'
        je      .cut
        cmp     al, '?'
        je      .cut
        cmp     al, '#'
        je      .cut
        inc     r10
        jmp     .host
.cut:
        mov     r9, r10
        cmp     byte [r8], '/'
        je      .prefix
        cmp     byte [r8], '?'
        je      .keep_path
        cmp     byte [r8], '#'
        je      .keep_query
        cmp     byte [r10], '/'
        jne     .add_slash
.directory:
        mov     al, [r10]
        test    al, al
        jz      .prefix
        cmp     al, '?'
        je      .prefix
        cmp     al, '#'
        je      .prefix
        inc     r10
        cmp     al, '/'
        cmove   r9, r10
        jmp     .directory
.add_slash:
        mov     rcx, r9
        sub     rcx, rsi
        cmp     ecx, URL_MAX-1
        ja      .bad
        rep movsb
        mov     al, '/'
        stosb
        jmp     .room
.keep_path:
        cmp     byte [r9], '?'
        je      .prefix
.keep_query:
        cmp     byte [r9], '#'
        je      .prefix
        cmp     byte [r9], 0
        je      .prefix
        inc     r9
        cmp     byte [r8], '?'
        je      .keep_path
        jmp     .keep_query
.prefix:
        mov     rcx, r9
        sub     rcx, rsi
        rep movsb
.room:
        lea     rcx, [next_url+URL_MAX]
        sub     rcx, rdi
        mov     rsi, r8
.append:
        call    copy_bounded_text
        cmp     byte [rsi+rax], 0
        jne     .bad
        ; Remove literal . and .. path segments, without decoding escaped
        ; slashes or rewriting the query. Preserve empty ordinary segments.
        lea     rsi, [next_url+7]
        cmp     byte [next_url+4],':'
        je      .path
        inc     rsi
.path:
        mov     al, [rsi]
        test    al, al
        jz      .ok
        cmp     al, '?'
        je      .ok
        cmp     al, '#'
        je      .ok
        cmp     al, '/'
        je      .start
        inc     rsi
        jmp     .path
.start:
        inc     rsi
        mov     rdi, rsi
        mov     r8, rdi                ; output immediately after root slash
.segment:
        mov     r9, rsi
.end:
        mov     al, [rsi]
        test    al, al
        jz      .part
        cmp     al, '?'
        je      .part
        cmp     al, '#'
        je      .part
        cmp     al, '/'
        je      .part
        inc     rsi
        jmp     .end
.part:
        mov     r10, rsi
        mov     rcx, rsi
        sub     rcx, r9
        cmp     ecx, 1
        jne     .parent
        cmp     byte [r9], '.'
        je      .skip_part
.parent:
        cmp     ecx, 2
        jne     .normal
        cmp     word [r9], '..'
        jne     .normal
        cmp     rdi, r8
        jbe     .skip_part
        dec     rdi
.rewind:
        cmp     rdi, r8
        jbe     .skip_part
        cmp     byte [rdi-1], '/'
        je      .skip_part
        dec     rdi
        jmp     .rewind
.normal:
        mov     rsi, r9
        rep movsb
        cmp     byte [r10], '/'
        jne     .tail
        mov     al, '/'
        stosb
.skip_part:
        cmp     byte [r10], '/'
        jne     .tail
        lea     rsi, [r10+1]
        jmp     .segment
.tail:
        mov     rsi, r10
.copy_tail:
        lodsb
        stosb
        test    al, al
        jnz     .copy_tail
.ok:
        clc
        ret
.bad:
        stc
        ret

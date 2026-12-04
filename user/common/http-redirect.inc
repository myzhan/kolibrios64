; Resolve Location against the effective HTTP URL. Fragment-only loops and
; redirect cycles share the original Download Manager's four-hop limit.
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
        call    parse_url
        jc      download_http_error
        call    http_url_changed
        jmp     start_http_request

; RSI = nonempty terminated URI reference (<= URL_MAX). Write next_url.
resolve_http_reference:
        lea     rdx, [url]
resolve_http_against:
        mov     r8, rsi
        lea     rdi, [next_url]
        mov     ecx, URL_MAX
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'http'
        jne     .relative
        cmp     word [rsi+4], ':/'
        jne     .relative
        cmp     byte [rsi+6], '/'
        je      .append
.relative:
        cmp     word [rsi], '//'
        jne     .base
        mov     eax, 'http'
        stosd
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

; Accept a single safe ASCII leaf name from Content-Disposition. Keep quoted
; parameters intact while scanning; an invalid filename leaves the URL default.
read_attachment_name:
.next:
        lodsb
        test    al, al
        jz      .out
        cmp     al, '"'
        je      .skip_quoted
        cmp     al, ';'
        jne     .next
.space:
        lodsb
        cmp     al, ' '
        je      .space
        cmp     al, 9
        je      .space
        dec     rsi
        mov     r8, rsi
        lea     rdi, [filename_param]
        mov     edx, 8
        call    field_equals
        jne     .resume
.ws:
        lodsb
        cmp     al, ' '
        je      .ws
        cmp     al, 9
        je      .ws
        cmp     al, '='
        jne     .resume
.value:
        lodsb
        cmp     al, ' '
        je      .value
        cmp     al, 9
        je      .value
        xor     r8d, r8d
        cmp     al, '"'
        sete    r8b
        test    r8d, r8d
        jnz     .leaf
        dec     rsi
.leaf:
        lea     rdi, [content_name]
        xor     ecx, ecx
.char:
        lodsb
        test    al, al
        jz      .terminator
        cmp     al, '"'
        je      .quote_end
        test    r8d, r8d
        jnz     .safe
        cmp     al, ';'
        je      .finish
        cmp     al, ' '
        jbe     .finish
.safe:
        cmp     al, ' '
        jb      .invalid
        cmp     al, 127
        jae     .invalid
        push    rdi
        push    rcx
        lea     rdi, [unsafe_filename]
        mov     ecx, unsafe_filename.end-unsafe_filename
        repne scasb
        pop     rcx
        pop     rdi
        je      .invalid
        cmp     ecx, 126
        jae     .invalid
        stosb
        inc     ecx
        jmp     .char
.terminator:
        test    r8d, r8d
        jnz     .invalid
        jmp     .finish
.quote_end:
        test    r8d, r8d
        jz      .invalid
.finish:
        test    ecx, ecx
        jz      .invalid
        cmp     byte [rdi-1], '.'
        je      .invalid
        cmp     byte [rdi-1], ' '
        je      .invalid
        mov     byte [rdi], 0
.out:
        ret
.invalid:
        mov     byte [content_name], 0
        ret
.resume:
        mov     rsi, r8
        jmp     .next
.skip_quoted:
        lodsb
        test    al, al
        jz      .out
        cmp     al, '"'
        jne     .skip_quoted
        jmp     .next
filename_param db 'filename'
unsafe_filename db '/:',92,'*?"<>|'
.end:

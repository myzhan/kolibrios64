; Return 1 for HTTP, 2 for HTTPS, or zero for a different reference.
link_http_scheme:
        xor     eax,eax
        mov     edx,[rsi]
        or      edx,0x20202020
        cmp     edx,'http'
        jne     .done
        cmp     word [rsi+4],':/'
        jne     .tls
        cmp     byte [rsi+6],'/'
        jne     .done
        mov     eax,1
        ret
.tls:
        mov     dl,[rsi+4]
        or      dl,32
        cmp     dl,'s'
        jne     .done
        cmp     word [rsi+5],':/'
        jne     .done
        cmp     byte [rsi+7],'/'
        jne     .done
        mov     eax,2
.done:
        ret

parse_url:
        push    rbx
        call    .prepare
        pop     rbx
        ret
.prepare:
        lea     rsi,[url]
        call    link_http_scheme
        test    eax,eax
        jz      .bad
if defined HTTP_SESSION_COOKIES
        cmp     eax,1
        sete    [cookie_direct]
end if
        cmp     eax,2
        je      .secure
        add     rsi,7
        xor     ebx,ebx
        jmp     .parse
.secure:
        cmp     byte [proxy_address],0
        je      .bad
        ; First validate the origin and derive its filename. Only the
        ; second pass supplies the wire request, DNS name and TCP port.
        add     rsi,8
        xor     ebx,ebx
        call    .parse
        jc      .bad
        lea     rsi,[proxy_address+7]
        mov     ebx,1
.parse:
        mov     r12, rsi
        lea     rdi, [hostname]
        call    http_read_authority
        jc      .bad
        mov     [remote_port],edx
        mov     r13,rsi
        lea     rdi, [authority]
        mov     rsi, r12
        rep movsb
        mov     byte [rdi], 0
        lea     rdi, [request]
        mov     eax, 'GET '
        stosd
        mov     rsi, r13
        cmp     byte [rsi], '/'
        je      .path
        mov     al, '/'
        stosb
        cmp     byte [rsi], '?'
        je      .path
        cmp     byte [rsi], '#'
        je      .path
        cmp     byte [rsi], 0
        jne     .bad
.path:
        ; Keep the original URL for history. Derive the filename from
        ; the encoded path, so raw UTF-8 and %XX produce the same leaf.
        mov     r14, rdi
        mov     r15, rdi
        xor     edx, edx
.character:
        lodsb
        test    al, al
        jz      .headers
        cmp     al, '#'
        je      .headers
        cmp     al, 32
        jb      .bad
        je      .escape
        cmp     al, 127
        je      .bad
        ja      .escape
        stosb
        test    edx, edx
        jnz     .character
        cmp     al, '?'
        je      .query
        mov     r15, rdi
        cmp     al, '/'
        jne     .character
        mov     r14, rdi
        jmp     .character
.escape:
        mov     byte [rdi],'%'
        inc     rdi
        call    http_hex_byte
        test    edx,edx
        jnz     .character
        mov     r15,rdi
        jmp     .character
.query:
        inc     edx
        jmp     .character
.headers:
        test    ebx,ebx
        jz      .host_header
        call    append_proxy_site
        jc      .bad
.host_header:
        lea     rsi, [http_host]
        mov     ecx, http_host.end-http_host
        rep movsb
        lea     rsi, [authority]
.copy_authority:
        lodsb
        test    al, al
        jz      .finish
        stosb
        jmp     .copy_authority
.finish:
if defined HTTP_SESSION_COOKIES
        call    cookie_request
end if
        lea     rsi, [http_close]
        mov     ecx, http_close.end-http_close
        rep movsb
        lea     rax, [request]
        sub     rdi, rax
        mov     [req_len], edi
        test    ebx,ebx
        jnz     .ok
        sub     r15, r14
        test    r15, r15
        jz      .index
        mov     rsi,r14
        mov     ecx,r15d
        mov     r10d,1
        lea     rdi,[suggested_path+1]
        call    http_decode_leaf
        jc      .index
        mov     byte [suggested_path],'/'
.ok:
        clc
        ret
.index:
        lea     rsi, [index_name]
        lea     rdi, [suggested_path]
        mov     ecx, index_name.end-index_name
        rep movsb
        clc
        ret
.bad:
        stc
        ret

http_host db ' HTTP/1.1',13,10,'Host: '
.end:
http_close db 13,10,'Connection: close',13,10,13,10
.end:
index_name db '/index.html',0
.end:

; RSI starts after the scheme, RDI has room for 254 hostname bytes.
; Return RSI on the resource, ECX authority length and EDX port. The
; browser also validates BASE here without overwriting the live request.
http_read_authority:
        mov     r8,rsi
        xor     ecx, ecx
.host:
        mov     al, [rsi]
        test    al, al
        jz      .authority
        cmp     al, ':'
        je      .authority
        cmp     al, '/'
        je      .authority
        cmp     al, '?'
        je      .authority
        cmp     al, '#'
        je      .authority
        cmp     al, '.'
        je      .copy_host
        cmp     al, '-'
        je      .copy_host
        cmp     al, '0'
        jb      .bad
        cmp     al, '9'
        jbe     .copy_host
        or      al, 32
        cmp     al, 'a'
        jb      .bad
        cmp     al, 'z'
        ja      .bad
.copy_host:
        inc     ecx
        cmp     ecx, 253
        ja      .bad
        stosb
        inc     rsi
        jmp     .host
.authority:
        test    ecx, ecx
        jz      .bad
        mov     byte [rdi], 0
        mov     edx,80
        cmp     al, ':'
        jne     .resource
        inc     rsi
        xor     edx, edx
.port:
        movzx   eax, byte [rsi]
        sub     eax, '0'
        cmp     eax, 9
        ja      .port_end
        imul    edx, 10
        add     edx, eax
        cmp     edx, 65535
        ja      .bad
        inc     rsi
        jmp     .port
.port_end:
        test    edx, edx
        jz      .bad
        mov     al,[rsi]
        test    al,al
        jz      .resource
        cmp     al,'/'
        je      .resource
        cmp     al,'?'
        je      .resource
        cmp     al,'#'
        jne     .bad
.resource:
        mov     rcx, rsi
        sub     rcx,r8
        cmp     rcx, 261
        ja      .bad
        clc
        ret
.bad:
        stc
        ret

; AL = octet. Append two uppercase hex digits, preserving the query flag.
http_hex_byte:
        lea     r8,[.digits]
        movzx   ecx,al
        shr     ecx,4
        and     eax,15
        mov     cl,[r8+rcx]
        mov     [rdi],cl
        mov     al,[r8+rax]
        mov     [rdi+1],al
        add     rdi,2
        ret
.digits db '0123456789ABCDEF'

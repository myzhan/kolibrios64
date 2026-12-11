; Parse a plain HTTP URL into a request, authority and default local filename.
parse_url:
        lea     rsi, [url]
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'http'
        jne     .bad
        cmp     word [rsi+4], ':/'
        jne     .bad
        cmp     byte [rsi+6], '/'
        jne     .bad
        add     rsi, 7
        mov     r12, rsi
        lea     rdi, [hostname]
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
        mov     dword [remote_port], 80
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
        mov     [remote_port], edx
.resource:
        mov     r13, rsi
        mov     rcx, rsi
        sub     rcx, r12
        cmp     rcx, 261
        ja      .bad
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
        mov     r14, rsi
        mov     r15, rsi
        xor     edx, edx
.character:
        lodsb
        test    al, al
        jz      .headers
        cmp     al, '#'
        je      .headers
        cmp     al, 33
        jb      .bad
        cmp     al, 127
        jae     .bad
        stosb
        test    edx, edx
        jnz     .character
        cmp     al, '?'
        je      .query
        mov     r15, rsi
        cmp     al, '/'
        jne     .character
        mov     r14, rsi
        jmp     .character
.query:
        inc     edx
        jmp     .character
.headers:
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
        lea     rsi, [http_close]
        mov     ecx, http_close.end-http_close
        rep movsb
        lea     rax, [request]
        sub     rdi, rax
        mov     [req_len], edi
        sub     r15, r14
        test    r15, r15
        jz      .index
        cmp     r15, 126
        ja      .index
        cmp     byte [r14+r15-1], '.'
        je      .index
        lea     rdi, [suggested_path]
        mov     al, '/'
        stosb
        mov     rsi, r14
        mov     ecx, r15d
.name:
        lodsb
        cmp     al, ':'
        je      .index
        cmp     al, 92
        je      .index
        cmp     al, '*'
        je      .index
        cmp     al, '"'
        je      .index
        cmp     al, '<'
        je      .index
        cmp     al, '>'
        je      .index
        cmp     al, '|'
        je      .index
        stosb
        loop    .name
        mov     byte [rdi], 0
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

begin_download:
        mov     dword [redirects], 0
start_http_request:
if defined HTTP_CAPTURE_CONTENT_TYPE
        mov     byte [http_text_plain],0
        mov     byte [http_content_type],0
end if
        mov     byte [location], 0
        mov     byte [content_name], 0
        mov     qword [total_read], 0
        mov     dword [req_sent], 0
        mov     dword [body_state], H_STATUS
        mov     dword [line_len], 0
        mov     dword [header_bytes], 0
        mov     byte [line_cr], 0
        mov     byte [has_length], 0
        mov     byte [chunked], 0
        lea     rax, [downloading]
        mov     [message], rax
        lea     rsi, [hostname]
        call    parse_ipv4_text
        jnc     connect_http
        call    build_query
        jc      download_dns_error
        mov     edi, SYSTEM_NET_CONFIG
        lea     rsi, [config]
        call    system_call
        test    rax, rax
        js      download_dns_error
        cmp     dword [config+NET_CFG_DNS], 0
        je      download_dns_error
        mov     edi, SYSTEM_NET_UDP_OPEN
        xor     esi, esi
        call    system_call
        test    rax, rax
        js      download_dns_error
        mov     byte [udp_open], 1
        mov     ebx, eax
        call    refresh_deadline
        xor     ebx, edx
        mov     word [query], bx
        mov     edi, SYSTEM_NET_UDP_SEND
        lea     rsi, [query]
        mov     edx, [query_length]
        mov     r10d, dword [config+NET_CFG_DNS]
        mov     r8d, DNS_PORT
        call    system_call
        test    rax, rax
        js      download_dns_error
        mov     dword [phase], RESOLVE
        ret

connect_http:
        mov     esi, eax
        mov     edx, [remote_port]
        mov     edi, SYSTEM_NET_TCP_CONNECT
        call    system_call
        test    rax, rax
        js      download_http_error
        mov     byte [tcp_open], 1
        mov     dword [phase], SENDING
        jmp     refresh_deadline

advance_download:
        ; Time out a stalled operation even when keyboard/pointer activity
        ; causes a wakeup ahead of the polling deadline.
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rdx, [deadline]
        jae     download_http_error
        cmp     dword [phase], RESOLVE
        je      .dns
        cmp     dword [phase], RECEIVING
        je      .receive
        mov     edi, SYSTEM_NET_TCP_SEND
        lea     rsi, [request]
        mov     eax, [req_sent]
        add     rsi, rax
        mov     edx, [req_len]
        sub     edx, eax
        call    system_call
        cmp     rax, NET_TCP_AGAIN
        je      .out
        test    rax, rax
        jle     download_http_error
        add     eax, [req_sent]
        mov     [req_sent], eax
        cmp     eax, [req_len]
        jne     refresh_deadline
        mov     dword [phase], RECEIVING
        jmp     refresh_deadline
.dns:
        mov     edi, SYSTEM_NET_UDP_RECV
        lea     rsi, [answer]
        mov     edx, NET_UDP_PAYLOAD
        call    system_call
        cmp     rax, NET_UDP_AGAIN
        je      .out
        test    rax, rax
        js      download_dns_error
        cmp     edx, dword [config+NET_CFG_DNS]
        jne     .out
        cmp     r8d, DNS_PORT
        jne     .out
        call    read_answer
        jc      .out
        cmp     eax, DNS_RESOLVED
        jne     download_dns_error
        call    close_dns
        mov     eax, [addresses]
        jmp     connect_http
.receive:
        mov     edi, SYSTEM_NET_TCP_RECV
        lea     rsi, [incoming]
        mov     edx, 4096
        call    system_call
        cmp     rax, NET_TCP_AGAIN
        je      .out
        test    rax, rax
        js      download_http_error
        jz      .eof
        lea     r12, [incoming]
        lea     r13, [r12+rax]
        call    consume_response
        cmp     dword [phase], RECEIVING
        jne     .out
        cmp     dword [body_state], H_REDIRECT
        je      follow_redirect
        cmp     dword [body_state], H_DONE
        je      finish_download
        jmp     refresh_deadline
.eof:
        cmp     dword [body_state], H_TO_EOF
        jne     download_http_error
        jmp     finish_download
.out:
        ret

finish_download:
        call    http_output_commit
        test    rax, rax
        jnz     download_write_error
        mov     byte [staged], 0
        call    release_download
        mov     dword [phase], COMPLETE
        lea     rax, [completed]
        mov     [message], rax
        ret
download_write_error:
        lea     rax, [disk_full]
        jmp     fail_download
download_file_error:
        lea     rax, [file_error]
        jmp     fail_download
download_dns_error:
        lea     rax, [dns_error]
        jmp     fail_download
download_http_error:
        lea     rax, [http_error]
fail_download:
        mov     [message], rax
        mov     dword [phase], FAILED
release_download:
        call    close_http_connection
        cmp     byte [staged], 0
        je      .done
        call    http_output_abort
        mov     byte [staged], 0
.done:
        ret
close_http_connection:
        call    close_dns
        cmp     byte [tcp_open], 0
        je      .file
        mov     edi, SYSTEM_NET_TCP_CLOSE
        call    system_call
        mov     byte [tcp_open], 0
.file:
        ret
close_dns:
        cmp     byte [udp_open], 0
        je      .out
        mov     edi, SYSTEM_NET_UDP_CLOSE
        call    system_call
        mov     byte [udp_open], 0
.out:
        ret
refresh_deadline:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        lea     rax, [rdx+30*EVENT_TICKS_PER_SECOND]
        mov     [deadline], rax
        ret
system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

http_host db ' HTTP/1.1',13,10,'Host: '
.end:
http_close db 13,10,'Connection: close',13,10,13,10
.end:
index_name db '/index.html',0
.end:

include 'http-redirect.inc'

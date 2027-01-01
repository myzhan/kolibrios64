include 'http-proxy.inc'
include 'http-url.inc'

reset_http_response:
if defined HTTP_CAPTURE_CONTENT_TYPE
        mov     byte [http_attachment],0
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
        ret

begin_download:
        mov     dword [redirects], 0
start_http_request:
        call    reset_http_response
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
if defined HTTP_RAW_RESPONSE
        jae     http_timeout
else
        jae     download_http_error
end if
        cmp     dword [phase], RESOLVE
        je      .dns
        cmp     dword [phase], RECEIVING
        je      .receive
        mov     edi, SYSTEM_NET_TCP_SEND
if defined HTTP_RAW_RESPONSE
        mov     rsi, [outbound]        ; HTTP.K64 may borrow a large POST
else
        lea     rsi, [request]
end if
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
if ~ defined HTTP_RAW_RESPONSE
        cmp     dword [body_state], H_REDIRECT
        je      follow_redirect
end if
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
if defined HTTP_POST_FORMS
        call    form_clear_post
end if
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
if defined HTTP_RAW_RESPONSE
        lea     rax, [rdx+5*EVENT_TICKS_PER_SECOND]
else
        lea     rax, [rdx+30*EVENT_TICKS_PER_SECOND]
end if
        mov     [deadline], rax
        ret
system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

if ~ defined HTTP_RAW_RESPONSE
include 'http-redirect.inc'
end if

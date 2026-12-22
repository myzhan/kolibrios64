; -wv <reader>. The parent transfers ownership just after spawning DL.
relay_argument:
        xor     eax,eax
.next:
        movzx   edx,byte [rsi]
        inc     rsi
        test    edx,edx
        jz      .end
        sub     edx,'0'
        cmp     edx,9
        ja      .bad
        imul    rax,10
        jo      .bad
        add     rax,rdx
        jo      .bad
        jmp     .next
.end:
        test    rax,rax
        jz      .bad
        mov     [relay_reader],rax
        clc
        ret
.bad:
        stc
        ret

; Returns start ticks in RDX. Clear parser state also when a library
; caller previously stopped halfway through a header or chunk size.
relay_begin:
        call    reset_http_response
        mov     dword [relay_state],0
        mov     dword [status_code],0
        ; Also close a transferred connection on malformed/aborted prefaces.
        mov     byte [tcp_open],1
        mov     dword [phase],RECEIVING
        call    refresh_deadline
        lea     rax,[relay_magic]
        mov     [relay_ptr],rax
        mov     dword [relay_left],relay_header_size
        ret

relay_close:
        xor     esi,esi
        xchg    rsi,[relay_reader]
        test    rsi,rsi
        jz      .done
        mov     edi,PROCESS_PIPE_CLOSE
        mov     eax,10
        syscall
.done:
        ret

; Keep partial fields between wakeups. Never wait inside a pipe read.
relay_pump:
        mov     dword [relay_budget],32
.read:
        mov     rsi,[relay_reader]
        mov     rdx,[relay_ptr]
        mov     r10d,[relay_left]
        mov     r8d,PROCESS_PIPE_NONBLOCK
        mov     edi,PROCESS_PIPE_READ
        mov     eax,10
        syscall
        cmp     rax,PROCESS_PIPE_AGAIN
        je      .wait
        cmp     rax,-3
        jne     .received
        cmp     dword [relay_left],relay_header_size
        jne     .fail
        cmp     dword [relay_state],0
        jne     .fail
.wait:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rdx,[deadline]
        jae     .fail
        ret
.received:
        test    rax,rax
        jle     .fail
        add     [relay_ptr],rax
        sub     [relay_left],eax
        call    refresh_deadline
        cmp     dword [relay_left],0
        jne     .more
        mov     eax,[relay_state]
        test    eax,eax
        jz      .header
        cmp     eax,1
        je      .url
        cmp     eax,2
        je      .name
        jmp     .resume
.header:
        cmp     dword [relay_magic],'WVD2'
        jne     .fail
        cmp     dword [relay_chunked],1
        ja      .fail
        cmp     dword [relay_prefix_size],4096
        ja      .fail
        cmp     dword [relay_header_bytes],HTTP_HEADER_LIMIT
        ja      .fail
        mov     eax,[relay_kind]
        dec     eax
        cmp     eax,1
        ja      .fail
        cmp     dword [relay_leaf_size],HTTP_LEAF_BYTES
        jae     .fail
        mov     rax,[relay_expected]
        cmp     rax,-1
        je      .unknown
        mov     edx,0xffffffff
        cmp     rax,rdx
        ja      .fail
        mov     [expected],rax
        mov     byte [has_length],1
.unknown:
        mov     ecx,[relay_url_size]
        test    ecx,ecx
        jz      .fail
        cmp     ecx,URL_MAX
        ja      .fail
        lea     rdi,[url]
        mov     eax,1
        jmp     .field
.url:
        lea     rdi,[url]
        mov     ecx,[relay_url_size]
        xor     eax,eax
        repne scasb
        je      .fail
        stosb
        call    parse_url
        jc      .fail
if defined HTTP_HANDOFF_EDITOR
        lea     rsi,[url]
        call    field_from_string
end if
        mov     ecx,[relay_leaf_size]
        test    ecx,ecx
        jz      .prefix
        lea     rdi,[relay_leaf]
        mov     eax,2
        jmp     .field
.name:
        lea     rsi,[relay_leaf]
        mov     ecx,[relay_leaf_size]
        lea     rdi,[content_name]
        mov     r10d,2
        call    http_decode_leaf
        jc      .fail
.prefix:
        mov     ecx,[relay_prefix_size]
        test    ecx,ecx
        jz      .resume
        mov     eax,3
        lea     rdi,[incoming]
.field:
        mov     [relay_state],eax
        mov     [relay_ptr],rdi
        mov     [relay_left],ecx
.more:
        dec     dword [relay_budget]
        jnz     .read
        ret
.resume:
        call    relay_close
        mov     edi,SYSTEM_NET_TCP_STATUS
        call    system_call
        cmp     rax,1
        jne     download_http_error
        ; Resume exactly at the empty line following the final headers.
        ; The prefix may end inside a size line, a CRLF or a trailer.
        mov     eax,[relay_chunked]
        mov     [chunked],al
        mov     eax,[relay_header_bytes]
        mov     [header_bytes],eax
        mov     dword [status_code],200
        call    process_line.open_output
        jc      download_http_error
        cmp     dword [phase],FAILED
        je      .done
        lea     r12,[incoming]
        mov     r13d,[relay_prefix_size]
        add     r13,r12
        call    consume_response
        cmp     dword [phase],RECEIVING
        jne     .done
        cmp     dword [body_state],H_DONE
        je      finish_download
        jmp     refresh_deadline
.done:
        ret
.fail:
        call    relay_close
        jmp     download_http_error

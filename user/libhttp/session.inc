; The shared download driver always closes at finish_download. Keep its
; resolver, sender and incremental parser, and decide here whether a
; complete direct response leaves a usable connection for this owner.
peek_http:
        mov     edi,SYSTEM_NET_STREAM_PEEK
        xor     r10d,r10d
        call    system_call
        cmp     rax,NET_TCP_AGAIN
        ret

read_response:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rdx,[deadline]
        jae     http_timeout
        mov     edi,SYSTEM_NET_TCP_RECV
        lea     rsi,[incoming]
        mov     edx,4096
        call    system_call
        cmp     rax,NET_TCP_AGAIN
        je      .out
        test    rax,rax
        js      download_http_error
        jz      .eof
        lea     r12,[incoming]
        lea     r13,[r12+rax]
        call    consume_response
        cmp     dword [phase],RECEIVING
        jne     .out
        cmp     r12,r13
        jne     http_invalid_header     ; no pipelining
        cmp     dword [body_state],H_DONE
        je      .complete
        cmp     byte [no_body],0
        je      refresh_deadline
        cmp     byte [staged],0         ; still reading the final header
        je      refresh_deadline
        mov     dword [body_state],H_DONE
.complete:
        cmp     byte [keep],0
        je      finish_download
        mov     rdi,[owner]
        test    dword [rdi+FLAGS],1     ; require HTTP/1.1
        jz      finish_download
        cmp     dword [status_code],204
        jne     .probe
        cmp     byte [has_length],0    ; forbidden framing on 204
        jne     finish_download
        cmp     byte [chunked],0
        jne     finish_download
.probe:
        call    peek_http
        je      .retain
        test    rax,rax
        jg      http_invalid_header
        jmp     finish_download
.retain:
        mov     byte [staged],0
        mov     dword [phase],COMPLETE
.out:
        ret
.eof:
        cmp     dword [body_state],H_TO_EOF
        jne     download_http_error
        jmp     finish_download

; Connection is a case-insensitive list, possibly spread over several
; fields. An exact close token wins even if keep-alive appears later.
; Treat malformed options conservatively and never retain that socket.
check_connection:
        cmp     ecx,11
        jb      .out
        mov     r8,rsi
        mov     edx,11
        lea     rdi,[connection_name]
        call    field_equals
        jne     .out
.option:
        call    .ows
        mov     r8,rsi
.token:
        mov     al,[rsi]
        cmp     al,'0'
        jb      .punct
        cmp     al,'9'
        jbe     .next
        or      al,32
        cmp     al,'a'
        jb      .punct
        cmp     al,'z'
        jbe     .next
.punct:
        mov     al,[rsi]
        lea     rdi,[token_punctuation]
        mov     ecx,token_punctuation.end-token_punctuation
        repne scasb
        jne     .end
.next:
        inc     rsi
        jmp     .token
.end:
        mov     rdx,rsi
        sub     rdx,r8
        jz      .close
        cmp     edx,5
        jne     .separator
        push    rsi
        lea     rdi,[close_token]
        call    field_equals
        pop     rsi
        je      .close
.separator:
        call    .ows
        lodsb
        test    al,al
        jz      .out
        cmp     al,','
        je      .option
.close:
        mov     byte [keep],0
.out:
        ret
.ows:
        cmp     byte [rsi],' '
        je      .skip
        cmp     byte [rsi],9
        jne     .out
.skip:
        inc     rsi
        jmp     .ows

connection_name db 'connection:'
close_token db 'close'
http_keep db 13,10,'Connection: keep-alive',13,10,13,10
.end:

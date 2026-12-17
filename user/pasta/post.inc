; Same content= field and form encoding as stock Pasta's HTTP_escape.
make_post:
        mov     ecx,ebx
        lea     rsi,[plain]
        call    utf8_validate
        test    eax,eax
        jnz     .invalid
        lea     rdi,[body]
        mov     rax,'content='
        stosq
        lea     rsi,[plain]
        lea     r8,[hex_digits]
.encode:
        lodsb
        cmp     al,'-'
        je      .literal
        cmp     al,'.'
        je      .literal
        cmp     al,'_'
        je      .literal
        cmp     al,'~'
        je      .literal
        lea     edx,[rax-'0']
        cmp     dl,9
        jbe     .literal
        mov     dl,al
        or      dl,32
        sub     dl,'a'
        cmp     dl,25
        jbe     .literal
        movzx   edx,al
        mov     al,'%'
        stosb
        mov     ecx,edx
        shr     edx,4
        mov     al,[r8+rdx]
        stosb
        and     ecx,15
        mov     al,[r8+rcx]
.literal:
        stosb
        dec     ebx
        jnz     .encode
        lea     rbx,[body]
        sub     rdi,rbx
        mov     rbx,rdi
        ; Reuse the WebView GET-to-POST conversion without redirect replay.
        lea     rsi,[request]
        mov     ecx,[req_len]
        sub     ecx,2
        add     rsi,rcx
        mov     rdi,rsi
        dec     rsi
        push    rdi
        std
        rep movsb
        cld
        pop     rdi
        mov     dword [request],'POST'
        inc     rdi
        lea     rsi,[post_headers]
        mov     ecx,post_headers.end-post_headers
        rep movsb
        mov     rax,rbx
        call    format_decimal
        dec     rdi
        mov     eax,0x0a0d0a0d
        stosd
        mov     ecx,ebx
        lea     rsi,[body]
        rep movsb
        lea     rax,[request]
        sub     rdi,rax
        mov     [req_len],edi
        clc
        ret
.invalid:
form_redirect:
        stc
        ret

; A paste link is accepted only in the final 201 header block. Never
; replay the form at a redirect target or treat response text as a link.
http_output_begin:
        cmp     dword [status_code],201
        jne     .bad
        lea     rsi,[location]
        call    link_http_scheme
        test    eax,eax
        jz      .bad
        lea     rsi,[rsi+rax+6]
        lea     rdi,[hostname]
        call    http_read_authority
        jc      .bad
.scan:
        lodsb
        test    al,al
        jz      .ok
        cmp     al,33
        jb      .bad
        cmp     al,126
        ja      .bad
        cmp     al,92
        je      .bad
        jmp     .scan
.bad:
        mov     rax,-1
        ret
.ok:
http_output_write:
http_output_abort:
http_url_changed:
        xor     eax,eax
        ret

form_clear_post:
        xor     eax,eax
        lea     rdi,[plain]
        mov     ecx,MAX_INPUT
        rep stosb
        lea     rdi,[body]
        mov     ecx,8+3*MAX_INPUT
        rep stosb
        lea     rdi,[request]
        mov     ecx,[req_len]
        rep stosb
        ret

http_output_commit:
        lea     rsi,[location]
        xor     edx,edx
.length:
        cmp     byte [rsi+rdx],0
        je      .push
        inc     edx
        jmp     .length
.push:
        ; Keep the previous clipboard history, including any edits made
        ; while this window was open.
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        mov     r10d,CLIP_UTF8
        jmp     system_call

notify:
        lea     rdi,[notice+NOTICE_REQ_TEXT]
        mov     eax,'Past'
        stosd
        mov     eax,'a!'
        stosw
        mov     al,10
        stosb
        lea     rsi,[location]
        mov     ecx,NOTICE_LINE_MAX-1
        call    copy_bounded_text
        add     eax,7
        mov     dword [notice+NOTICE_REQ_LENGTH],eax
        mov     dword [notice+NOTICE_REQ_FLAGS],NOTICE_TITLE
        mov     edi,SYSTEM_NOTICE_POST
        lea     rsi,[notice]
        jmp     system_call

hex_digits db '0123456789ABCDEF'
post_headers db 'Content-Type: application/x-www-form-urlencoded',13,10,'Content-Length: '
.end:
include '../common/utf8.inc'

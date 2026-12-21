; The stock WebView proxy takes one URL in a query parameter. It sees all
; data in clear text. There is deliberately no built-in proxy or fallback.
; At startup request is unused and can hold the same 8 KiB APP.INI as Notes.
load_http_proxy:
        push    rdi
        mov     byte [proxy_address],0
        lea     rdi,[proxy_ini]
        lea     rsi,[request]
        mov     edx,8192
        call    load_bounded
        push    rax
        test    rax,rax
        js      .done
        mov     ecx,eax
        lea     rdi,[request]
        lea     rsi,[proxy_section]
        lea     rdx,[proxy_key]
        call    ini_value
        jc      .done
        call    set_http_proxy
.done:
        pop     rax
        pop     rdi
        ret

; Validate the whole endpoint before publishing it. parse_url validates
; the host and port again before establishing any network connection.
set_http_proxy:
        lea     rdi,[proxy_address]
set_http_endpoint:
        mov     byte [rdi],0
        cmp     ecx,12
        jb      .out
        cmp     ecx,255
        ja      .out
        cmp     byte [rsi+rcx-1],'='
        jne     .out
        call    link_http_scheme
        cmp     eax,1
        jne     .out
        xor     edx,edx
        xor     r8d,r8d
.scan:
        mov     al,[rsi+rdx]
        cmp     al,33
        jb      .out
        cmp     al,127
        jae     .out
        cmp     al,'#'
        je      .out
        cmp     al,'?'
        jne     .next
        mov     r8d,edx
.next:
        inc     edx
        cmp     edx,ecx
        jb      .scan
        cmp     r8d,8
        jb      .out
        add     r8d,3
        cmp     r8d,ecx
        ja      .out
        rep movsb
        mov     byte [rdi],0
.out:
        ret

; Append the original URL to the request target. The proxy decodes once.
; The inner URL needs its own escapes for spaces and non-ASCII octets.
append_proxy_site:
        lea     rsi,[url]
.next:
        lodsb
        test    al,al
        jz      .done
        cmp     al,32
        jb      .bad
        je      .inner
        cmp     al,127
        je      .bad
        ja      .inner
        cmp     al,'%'
        je      .escape
        cmp     al,'&'
        je      .escape
        cmp     al,'#'                 ; fragments belong to the client
        je      .done
        cmp     al,'+'
        jne     .write
        mov     al,'B'
        jmp     .prefix
.inner:
        mov     word [rdi],'%2'
        mov     byte [rdi+2],'5'
        add     rdi,3
        call    http_hex_byte
        jmp     .next
.escape:
        add     al,'0'-32
.prefix:
        mov     word [rdi],'%2'
        add     rdi,2
.write:
        stosb
        jmp     .next
.done:
        clc
        ret
.bad:
        stc
        ret

proxy_ini db '/SETTINGS/APP.INI',0
proxy_section db 'WebView',0
proxy_key db 'proxy_address',0
proxy_missing db 'HTTPS requires proxy_address in APP.INI.',0
proxy_label db 'HTTP proxy',0

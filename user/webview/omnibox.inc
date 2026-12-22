; At startup load_http_proxy returns the byte count of the shared APP.INI
; in EAX. Its contents remain in request until the first navigation.
load_browser_settings:
        push    rdi
        push    r12
        mov     r12d,eax
        lea     rsi,[default_engine]
        lea     rdi,[search_engine]
        mov     ecx,255
        call    copy_bounded_text
        test    r12d,r12d
        jle     .done
        lea     rdx,[images_key]
        call    .disabled
        setz    [images_hidden]
        lea     rdx,[css_key]
        call    .disabled
        setz    [css_hidden]
        lea     rdx,[font_key]
        call    .value
        cmp     ecx,1
        jne     .converter
        cmp     byte [rsi],'1'
        sete    [font_compact]
.converter:
        lea     rdx,[converter_key]
        call    .value
        jc      .engine
        lea     rdi,[image_converter]
        call    set_http_endpoint
.engine:
        lea     rdx,[engine_key]
        call    .value
        jc      .done
        ; A blank or malformed override disables search. Do not silently
        ; send a query to a different provider on a configuration error.
        mov     byte [search_engine],0
        cmp     ecx,255
        ja      .done
        cmp     ecx,8
        jb      .done
        call    link_http_scheme
        test    eax,eax
        jz      .done
        xor     edx,edx
.validate:
        mov     al,[rsi+rdx]
        cmp     al,33
        jb      .done
        cmp     al,127
        jae     .done
        cmp     al,'#'
        je      .done
        inc     edx
        cmp     edx,ecx
        jb      .validate
        lea     rdi,[search_engine]
        rep     movsb
        mov     byte [rdi],0
.done:
        pop     r12
        pop     rdi
        ret
.disabled:
        call    .value
        cmp     ecx,1
        jne     .return
        cmp     byte [rsi],'0'
.return:
        ret
.value:
        lea     rdi,[request]
        mov     ecx,r12d
        lea     rsi,[proxy_section]
        jmp     ini_value

open_browser_settings:
        mov     byte [control_down],0
        mov     byte [popup],0
        lea     rsi,[source_editor_program]
        lea     rdx,[proxy_ini]
        jmp     launch_webview_tool

encode_search:
        lea     rax,[next_url]
        add     rdi,rax
        lea     rsi,[address]
        lea     r8,[next_url+URL_MAX]
        call    encode_query_value
        jc      .full
        mov     byte [rdi],0
        mov     eax,1
        ret
.full:
        xor     eax,eax
        ret
; RSI terminated UTF-8, RDI output, R8 reserved terminator position.
encode_query_value:
        lea     r9,[query_digits]
.next:
        lodsb
        test    al,al
        jz      .open
        cmp     rdi,r8
        jae     .overflow
        cmp     al,' '
        jne     .literal
        mov     al,'+'
        jmp     .write
.literal:
        cmp     al,'-'
        je      .write
        cmp     al,'.'
        je      .write
        cmp     al,'_'
        je      .write
        cmp     al,'~'
        je      .write
        mov     dl,al
        sub     dl,'0'
        cmp     dl,9
        jbe     .write
        mov     dl,al
        or      dl,32
        sub     dl,'a'
        cmp     dl,25
        jbe     .write
        ; Encode reserved characters and each UTF-8 byte before handing
        ; this URL to the independent proxy encoder, if configured.
        lea     rdx,[rdi+3]
        cmp     rdx,r8
        ja      .overflow
        movzx   edx,al
        shr     al,4
        movzx   eax,al
        mov     byte [rdi],'%'
        inc     rdi
        mov     al,[r9+rax]
        stosb
        and     edx,15
        mov     al,[r9+rdx]
.write:
        stosb
        jmp     .next
.open:
        clc
        ret
.overflow:
        stc
        ret

http_prefix db 'http://'
default_engine db 'https://lite.duckduckgo.com/lite/?q=',0
engine_key db 'search_engine',0
font_key db 'small_font',0
images_key db 'show_images',0
css_key db 'show_css',0
query_digits db '0123456789ABCDEF'
local_host db 'localhost',0
search_disabled db 'Set search_engine in APP.INI (Ctrl+E).',0

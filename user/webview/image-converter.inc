; next_url is the absolute image source. R12D/R13D hold the requested
; width and height. Build url separately so overflow never sends a prefix.
; asset_mode 1 = direct, 2 = converter, 3 = converter-fitted SVG.
image_request_url:
        mov     byte [asset_mode],1
        lea     rsi,[next_url]
        call    link_http_scheme
        test    eax,eax
        jz      .bad
        lea     rsi,[rsi+rax+6]
        lea     rdi,[base_host]
        call    http_read_authority
        jc      .bad
        cmp     byte [rsi],'/'
        jne     .original
        inc     rsi
        call    image_webp_twin
        cmp     byte [image_converter],0
        je      .original
        ; image_webp_twin leaves RDI at the query/fragment delimiter
        ; and ECX at the length of the possibly shortened path.
        cmp     ecx,4
        jb      .original
        mov     eax,[rdi-4]
        or      eax,0x20202020
        cmp     eax,'.svg'
        je      .svg
        cmp     ecx,5
        jb      .original
        cmp     byte [rdi-5],'.'
        jne     .original
        cmp     eax,'svgz'
        je      .svg
        cmp     eax,'webp'
        je      .webp
.original:
        lea     rsi,[next_url]
        lea     rdi,[url]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        clc
        ret
.bad:
        mov     byte [asset_mode],0
        stc
        ret
.svg:
        mov     r14d,'=png'
        jmp     .convert
.webp:
        mov     r14d,'=jpg'
.convert:
        mov     byte [asset_mode],2
        lea     rsi,[image_converter]
        lea     rdi,[url]
.prefix:
        lodsb
        test    al,al
        jz      .source
        stosb
        jmp     .prefix
.source:
        lea     rsi,[next_url]
        lea     r8,[url+URL_MAX]
        lea     r9,[query_digits]
.next:
        lodsb
        test    al,al
        jz      .tail
        cmp     al,'#'                ; do not forward private fragments
        je      .tail
        cmp     rdi,r8
        jae     .bad
        cmp     al,32
        jbe     .escape
        cmp     al,127
        jae     .escape
        cmp     al,'%'
        je      .escape
        cmp     al,'&'
        je      .escape
        cmp     al,'+'
        je      .escape
        cmp     al,'?'
        je      .escape
        cmp     al,'='
        jne     .write
.escape:
        lea     rdx,[rdi+3]
        cmp     rdx,r8
        ja      .bad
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
.tail:
        ; Stage the suffix separately to check its exact encoded length.
        mov     r15,rdi
        lea     rdi,[reference]
        mov     rax,'&output='
        stosq
        dec     rdi
        mov     eax,r14d
        stosd
        test    r12d,r12d
        jz      .height
        mov     eax,'&w='
        stosd
        dec     rdi
        mov     eax,r12d
        call    format_decimal
        dec     rdi
        cmp     r14d,'=png'
        jne     .finish
.height:
        test    r13d,r13d
        jz      .finish
        mov     eax,'&h='
        stosd
        dec     rdi
        mov     eax,r13d
        call    format_decimal
        dec     rdi
        test    r12d,r12d
        jz      .finish
        mov     byte [asset_mode],3
        mov     rax,'&fit=ins'
        stosq
        mov     eax,'ide'
        stosd
        dec     rdi
.finish:
        lea     rsi,[reference]
        mov     rcx,rdi
        sub     rcx,rsi
        lea     rax,[r15+rcx]
        lea     rdx,[url+URL_MAX]
        cmp     rax,rdx
        ja      .bad
        mov     rdi,r15
        rep movsb
        mov     byte [rdi],0
        clc
        ret

converter_key db 'image_converter',0

; The high bit distinguishes a resolved background URL slot from an HTML
; byte offset. Slots survive reflows, including late stylesheet arrivals.
background_fetch:
        lea     rsi,[bg_url]
        lea     rdi,[reference]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        lea     rsi,[reference]
        mov     eax,[rsi]
        or      eax,0x20202020
        cmp     eax,'data'
        jne     .resolve
        cmp     byte [rsi+4],':'
        je      .intern
.resolve:
        lea     r11,[page_base]
        mov     eax,[bg_owner]
        cmp     eax,[sheet_links]
        jae     .base
        imul    eax,URL_MAX+1
        lea     r11,[sheet_addresses]
        add     r11,rax
.base:
        call    resolve_against_base
        jc      .out
.intern:
        mov     r12,rsi
        mov     r13,[bg_names]
        xor     r14d,r14d
.search:
        cmp     r14d,[bg_count]
        jae     .new
        mov     rdi,r13
        mov     rsi,r12
.compare:
        lodsb
        scasb
        jne     .advance
        test    al,al
        jnz     .compare
        jmp     .lookup
.advance:
        inc     r14d
        add     r13,URL_MAX+1
        jmp     .search
.new:
        cmp     r14d,IMAGE_LIMIT
        jae     .out
        inc     dword [bg_count]
        mov     rdi,r13
        mov     rsi,r12
        mov     ecx,URL_MAX
        call    copy_bounded_text
.lookup:
        or      r14d,0x80000000
        mov     [img_key],r14d
        lea     r15,[images]
        xor     edx,edx
.cached:
        cmp     edx,[img_count]
        jae     .load
        cmp     r14d,[r15+img_tag]
        je      .hit
        add     r15,IMG_BYTES
        inc     edx
        jmp     .cached
.hit:
        inc     edx
        mov     [bg_brush],edx
.out:
        ret
.load:
        cmp     edx,IMAGE_LIMIT
        jae     .out
        mov     rsi,r13
        mov     eax,[rsi]
        or      eax,0x20202020
        cmp     eax,'data'
        jne     .file
        cmp     byte [rsi+4],':'
        jne     .file
        mov     rdi,rsi
        xor     eax,eax
        mov     ecx,URL_MAX+1
        repne scasb
        sub     rdi,rsi
        lea     ecx,[rdi-1]
        call    decode_image_data
        jmp     .result
.file:
        call    link_http_scheme
        test    eax,eax
        jnz     .remote
        cmp     byte [page_network],0
        jne     .out
        call    load_local_image
.result:
        test    eax,eax
        jnz     .out
        mov     eax,[img_count]
        mov     [bg_brush],eax
        ret
.remote:
        xor     ecx,ecx
        jmp     queue_image

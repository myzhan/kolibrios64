; Process-local FIFO shared by tabs. Only reuse explicitly fresh direct GETs.
; Zero seconds means no policy yet, -1 vetoes the whole response.
cache_clear:
        mov     rdi,[cache_base]
        mov     ecx,CACHE_SLOTS
        mov     edx,CACHE_STRIDE
        call    .reset
        mov     ecx,PAGE_CACHE_SLOTS
        mov     edx,PAGE_CACHE_STRIDE
        call    .reset
        mov     dword [cache_next],0
        mov     dword [page_cache_next],0
        ; A POST or Set-Cookie must veto the pending response as well.
        mov     dword [cache_seconds],-1
        ret
.reset:
        mov     qword [rdi],0
        add     rdi,rdx
        loop    .reset
        ret

; R8 base, R9D count, R10D stride, R11 address of FIFO cursor.
cache_bank:
        mov     r8,[cache_base]
        mov     r9d,CACHE_SLOTS
        mov     r10d,CACHE_STRIDE
        lea     r11,[cache_next]
        cmp     byte [asset_mode],0
        jne     .out
        add     r8,PAGE_CACHE_OFFSET
        mov     r9d,PAGE_CACHE_SLOTS
        mov     r10d,PAGE_CACHE_STRIDE
        lea     r11,[page_cache_next]
.out:
        ret

; Called after parse_url. CF set when raw or wire already holds the body.
cache_lookup:
        mov     dword [cache_seconds],-1
        cmp     byte [cookie_direct],1
        jne     .miss
        ; parse_url has already generated the request header. A cookie
        ; belonging to another host or port does not personalize this GET.
        cmp     byte [cookie_sent],0
        jne     .miss
        lea     rsi,[url]
        xor     ecx,ecx
.scan:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .key
        cmp     al,'#'                  ; local anchors never go on the wire
        je      .key
        cmp     al,'?'
        jne     .advance
        cmp     byte [asset_mode],0
        je      .miss
.advance:
        inc     ecx
        jmp     .scan
.key:
        mov     [cache_key_size],ecx
        call    cache_clock
        mov     [cache_start],rdx
        mov     dword [cache_seconds],0
        call    cache_bank
.next:
        cmp     [r8],rdx
        jbe     .skip
        mov     al,[asset_mode]
        cmp     al,[r8+12]
        jne     .skip
        lea     rsi,[url]
        lea     rdi,[r8+16]
        mov     ecx,[cache_key_size]
        cmp     byte [rdi+rcx],0
        jne     .skip
        repe cmpsb
        jne     .skip
        ; F5 discards only matching entries. An error or no-store reply
        ; must not make the old body visible on the next history visit.
        cmp     byte [cache_refresh],0
        je      .hit
        mov     qword [r8],0
        jmp     .miss
.hit:
        mov     ecx,[r8+8]
        lea     rsi,[r8+CACHE_BODY]
        test    al,al
        jnz     .asset
        mov     al,[r8+13]
        mov     [document_plain],al
        mov     al,[r8+14]
        mov     [http_encoding],al
        mov     [raw_size],ecx
        mov     rdi,[raw]
        jmp     .copy
.asset:
        mov     [wire_size],ecx
        mov     rdi,[wire]
.copy:
        rep movsb
        stc
        ret
.skip:
        add     r8,r10
        dec     r9d
        jnz     .next
.miss:
        clc
        ret

; Only http_output_commit calls this, before decoding or layout.
cache_store:
        cmp     dword [cache_seconds],0
        jle     .out
        cmp     dword [redirects],0
        jne     .out
        cmp     dword [status_code],200
        jne     .out
        call    cache_bank
        mov     ecx,[wire_size]
        mov     rsi,[wire]
        cmp     byte [asset_mode],0
        jne     .size
        mov     ecx,[raw_size]
        mov     rsi,[raw]
.size:
        mov     eax,r10d
        sub     eax,CACHE_BODY
        test    ecx,ecx
        jz      .out
        cmp     ecx,eax
        ja      .out
        mov     eax,[r11]
        lea     edx,[rax+1]
        cmp     edx,r9d
        jb      .advance
        xor     edx,edx
.advance:
        mov     [r11],edx
        imul    eax,r10d
        add     rax,r8
        imul    edx,[cache_seconds],EVENT_TICKS_PER_SECOND
        add     rdx,[cache_start]
        mov     [rax],rdx
        mov     [rax+8],ecx
        mov     dl,[asset_mode]
        mov     [rax+12],dl
        mov     dl,[document_plain]
        mov     [rax+13],dl
        mov     dl,[http_encoding]
        mov     [rax+14],dl
        lea     rdi,[rax+CACHE_BODY]
        rep movsb
        lea     rdi,[rax+16]
        lea     rsi,[url]
        mov     ecx,[cache_key_size]
        rep movsb
        mov     byte [rdi],0
.out:
        ret

; Preserve R8/R9/EDX for the ordinary field parser. Reject policies outside
; the supported subset, including duplicate max-age and unknown directives.
cache_field:
        cmp     dword [status_code],200
        jne     .out
        cmp     edx,13
        je      .control
        lea     rdi,[cache_vary]
        cmp     edx,4
        je      .deny
        lea     rdi,[cache_age]
        cmp     edx,3
        je      .deny
        lea     rdi,[cache_pragma]
        cmp     edx,6
        je      .deny
        lea     rdi,[cookie_field]
        cmp     edx,10
        jne     .out
.deny:
        call    field_equals
        jne     .out
.veto:
        mov     dword [cache_seconds],-1
.out:
        ret
.control:
        lea     rdi,[cache_control]
        call    field_equals
        jne     .out
        mov     rsi,r9
.directive:
        call    .space
        lea     rdi,[cache_public]
        cmp     al,'p'
        je      .public
        cmp     dword [cache_seconds],0
        jne     .veto
        lea     rdi,[cache_max_age]
        call    .literal
        jne     .veto
        cmp     byte [rsi],'='
        jne     .veto
        inc     rsi
        xor     ecx,ecx
.number:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .end_number
        inc     rsi
        imul    ecx,10
        add     ecx,eax
        cmp     ecx,300
        jbe     .number
        mov     ecx,300
        jmp     .number
.end_number:
        test    ecx,ecx
        jz      .veto
        mov     [cache_seconds],ecx
        jmp     .separator
.public:
        call    .literal
        jne     .veto
.separator:
        call    .space
        cmp     byte [rsi],0
        je      .out
        cmp     byte [rsi],','
        jne     .veto
        inc     rsi
        jmp     .directive
.space:
        mov     al,[rsi]
        cmp     al,9
        je      .skip
        cmp     al,' '
        jne     .lower
.skip:
        inc     rsi
        jmp     .space
.lower:
        or      al,32
        ret
.literal:
        lodsb
        or      al,32
        scasb
        jne     .out
        cmp     byte [rdi],0
        jne     .literal
        ret
cache_control db 'cache-control'
cache_age db 'age'
cache_vary db 'vary'
cache_pragma db 'pragma'
cache_max_age db 'max-age',0
cache_public db 'public',0

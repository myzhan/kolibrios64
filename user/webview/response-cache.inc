; Shared public assets on tmp0, other entries private to this browser. Only reuse explicitly fresh direct GETs.
; Zero seconds means no policy yet, -1 vetoes the whole response.
include 'asset-cache.inc'

cache_clear:
        ; Keep RAX for startup and R9 for the Set-Cookie field parser.
        cmp     qword [asset_cache],0
        je      .pages
        push    rax
        push    r9
        lea     rdi,[asset_cache]
        xor     esi,esi
        call    asset_resize
        pop     r9
        pop     rax
        mov     qword [asset_cache],0
        mov     dword [asset_used],0
        mov     dword [asset_capacity],0
.pages:
        mov     rdi,[cache_base]
        mov     ecx,PAGE_CACHE_SLOTS
.reset:
        mov     qword [rdi],0
        add     rdi,PAGE_CACHE_STRIDE
        loop    .reset
        mov     dword [page_cache_next],0
        mov     dword [cache_seconds],-1
        ret

; Called after parse_url. CF set when raw or wire already holds the body.
cache_lookup:
        mov     byte [cache_share],0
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
        movzx   ecx,byte [asset_mode]
        mov     [cache_kind],ecx
        test    ecx,ecx
        jz      .page
        mov     r8,rdx
        mov     r9,[wire]
        cmp     byte [cache_refresh],0
        je      .asset
        xor     r9d,r9d
.asset:
        lea     rdi,[asset_cache]
        lea     rsi,[url]
        mov     edx,[cache_key_size]
        call    asset_lookup
        test    eax,eax
        jnz     .found
        ; A refresh removes the old disk entry even if the new request fails.
        movzx   edi,byte [cache_refresh]
        lea     rsi,[cache_start]
        lea     rdx,[url]
        mov     rcx,[wire]
        xor     r8d,r8d
        call    disk_cache
        test    eax,eax
        jz      .miss
.found:
        mov     [wire_size],eax
        stc
        ret
.page:
        mov     r8,[cache_base]
        mov     r9d,PAGE_CACHE_SLOTS
.next:
        cmp     [r8],rdx
        jbe     .skip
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
        mov     al,[r8+13]
        mov     [document_plain],al
        mov     al,[r8+14]
        mov     [http_encoding],al
        mov     [raw_size],ecx
        mov     rdi,[raw]
        rep movsb
        stc
        ret
.skip:
        add     r8,PAGE_CACHE_STRIDE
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
        imul    edx,[cache_seconds],EVENT_TICKS_PER_SECOND
        add     rdx,[cache_start]
        mov     [cache_deadline],rdx
        cmp     byte [asset_mode],0
        je      .document
        cmp     byte [cache_share],0
        je      .private
        mov     edi,2
        lea     rsi,[cache_start]
        lea     rdx,[url]
        mov     rcx,[wire]
        mov     r8d,[wire_size]
        call    disk_cache
        test    eax,eax
        jnz     .out
.private:
        lea     rdi,[asset_cache]
        lea     rsi,[cache_start]
        lea     rdx,[url]
        mov     rcx,[wire]
        mov     r8d,[wire_size]
        jmp     asset_store
.document:
        mov     ecx,[raw_size]
        mov     rsi,[raw]
        test    ecx,ecx
        jz      .out
        cmp     ecx,RAW_MAX
        ja      .out
        mov     eax,[page_cache_next]
        lea     edx,[rax+1]
        cmp     edx,PAGE_CACHE_SLOTS
        jb      .advance
        xor     edx,edx
.advance:
        mov     [page_cache_next],edx
        imul    eax,PAGE_CACHE_STRIDE
        add     rax,[cache_base]
        mov     rdx,[cache_deadline]
        mov     [rax],rdx
        mov     [rax+8],ecx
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
        mov     byte [cache_share],1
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

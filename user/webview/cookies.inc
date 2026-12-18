; Session-only, shared by tabs. Each entry is a size word, a port word,
; the lower-case host including NUL, then the exact name=value bytes.
; R10 points to an entry, R11 to its end. Return RSI at the pair on ZF.
cookie_matches:
        movzx   eax,word [r10]
        lea     r11,[r10+rax]
        mov     ax,word [remote_port]
        cmp     ax,[r10+2]
        jne     .out
        lea     rsi,[r10+4]
        lea     rdi,[hostname]
.host:
        lodsb
        scasb
        jne     .out
        test    al,al
        jnz     .host
.out:
        ret

; RDI is the end of the Host field. The caller supplies the final CRLF.
cookie_request:
        mov     byte [cookie_sent],0
        cmp     byte [asset_mode],ASSET_SHEET
        je      .normal
        cmp     byte [asset_mode],2
        jb      .normal
        mov     byte [cookie_direct],0
.normal:
        cmp     byte [cookie_direct],0
        je      .out
        mov     r8,rdi
        mov     r9,rdi
        lea     r10,[cookie_jar]
        mov     edx,[cookie_used]
        add     rdx,r10
.next:
        cmp     r10,rdx
        jae     .done
        call    cookie_matches
        jne     .skip
        mov     rcx,r11
        sub     rcx,rsi
        lea     rax,[r8+rcx+2]
        cmp     r8,r9
        jne     .limit
        add     rax,8
.limit:
        sub     rax,r9
        cmp     eax,COOKIE_HEADER_MAX
        ja      .skip
        mov     rdi,r8
        cmp     r8,r9
        jne     .separator
        mov     ax,0x0a0d
        stosw
        mov     rax,'Cookie: '
        stosq
        jmp     .pair
.separator:
        mov     ax,'; '
        stosw
.pair:
        rep movsb
        mov     r8,rdi
.skip:
        mov     r10,r11
        jmp     .next
.done:
        cmp     r8,r9
        setne   [cookie_sent]
        mov     rdi,r8
.out:
        ret

; R9 points to a NUL-terminated field value from process_line. Preserve
; the receive span in R12:R13. Ignore malformed names and Secure on HTTP.
cookie_receive:
        cmp     byte [cookie_direct],0
        je      .out
        cmp     dword [status_code],200
        jb      .out
        call    cache_clear
        mov     rsi,r9
.name:
        lodsb
        cmp     al,'='
        je      .equals
        cmp     al,'0'
        jb      .punct
        cmp     al,'9'
        jbe     .name
        mov     dl,al
        or      dl,32
        cmp     dl,'a'
        jb      .punct
        cmp     dl,'z'
        jbe     .name
.punct:
        lea     rdi,[token_punctuation]
        mov     ecx,token_punctuation.end-token_punctuation
        repne scasb
        je      .name
.out:
        ret
.equals:
        mov     r14,rsi
        sub     r14,r9
        cmp     r14d,1
        jbe     .out
.value:
        mov     al,[rsi]
        test    al,al
        jz      .end
        cmp     al,';'
        je      .end
        cmp     al,32
        jb      .out
        cmp     al,127
        jae     .out
        inc     rsi
        jmp     .value
.end:
        mov     r15,rsi
.trim:
        cmp     byte [r15-1],' '
        jne     .attrs
        dec     r15
        jmp     .trim
.attrs:
        lodsb
        test    al,al
        jz      .store
        cmp     al,';'
        jne     .attrs
.space:
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .secure
.advance:
        inc     rsi
        jmp     .space
.secure:
        mov     r8,rsi
        lea     rdi,[cookie_secure]
        mov     edx,6
        call    field_equals
        jne     .other
        cmp     byte [rsi],32
        jbe     .out
        cmp     byte [rsi],';'
        je      .out
        cmp     byte [rsi],'='
        je      .out
.other:
        mov     rsi,r8
        jmp     .attrs
.store:
        sub     r15,r9
        cmp     r15d,COOKIE_HEADER_MAX-10
        ja      .out
        lea     r10,[cookie_jar]
        mov     edx,[cookie_used]
        add     rdx,r10
.find:
        cmp     r10,rdx
        jae     .new
        call    cookie_matches
        jne     .next
        lea     rax,[rsi+r14]
        cmp     rax,r11
        ja      .next
        mov     rdi,r9
        mov     ecx,r14d
        repe cmpsb
        je      .replace
.next:
        mov     r10,r11
        jmp     .find
.new:
        mov     r11,r10
.replace:
        ; Compute the final size before moving anything. An oversized
        ; replacement must leave the earlier cookie intact.
        lea     rdi,[hostname]
        xor     eax,eax
        mov     ecx,254
        repne scasb
        mov     eax,254
        sub     eax,ecx
        lea     eax,[rax+r15+4]
        mov     r8d,[cookie_used]
        sub     r8,r11
        add     r8,r10
        cmp     r14d,r15d
        je      .compact
        add     r8d,eax
        cmp     r8d,COOKIE_JAR_MAX
        ja      .out
.compact:
        mov     [cookie_used],r8d
        mov     rcx,rdx
        sub     rcx,r11
        mov     rdi,r10
        mov     rsi,r11
        rep movsb
        cmp     r14d,r15d
        je      .out
        lea     ecx,[rax-4]
        sub     ecx,r15d
        stosw
        mov     ax,word [remote_port]
        stosw
        lea     rsi,[hostname]
        rep movsb
        mov     rsi,r9
        mov     ecx,r15d
        rep movsb
        ret
cookie_secure db 'secure'
cookie_field db 'set-cookie'

; Save the first refresh URL without resolving it yet. A BASE element may
; appear later. The original WebView treats up to ten seconds as immediate.
probe_refresh:
        cmp     qword [refresh_ref],0
        jne     .out
        lea     rsi,[attr_http_equiv]
        call    attribute
        jc      .out
        lea     rdi,[refresh_word]
        call    style_word_equals
        jne     .out
        lea     rsi,[attr_content]
        call    attribute
        jc      .out
        lea     rdi,[refresh_text]
        mov     eax,URL_MAX
        call    decode_attribute_text
        test    eax,eax
        jle     .out
        lea     rsi,[refresh_text]
        call    .space
        xor     edx,edx
.seconds:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .separator
        imul    edx,10
        add     edx,eax
        cmp     edx,10
        ja      .long
        inc     rsi
        jmp     .seconds
.long:
        mov     edx,11
        inc     rsi
        jmp     .seconds
.separator:
        call    .space
        cmp     byte [rsi],';'
        je      .skip
        cmp     byte [rsi],','
        jne     .url
.skip:
        inc     rsi
        call    .space
.url:
        lea     rax,[refresh_text+URL_MAX]
        sub     rax,rsi
        cmp     eax,4
        jb      .out
        mov     eax,[rsi]
        or      eax,0x202020
        cmp     eax,'url='
        jne     .out
        add     rsi,4
        call    .space
        mov     al,[rsi]
        cmp     al,39
        je      .quoted
        cmp     al,'"'
        je      .quoted
        xor     eax,eax
        jmp     .start
.quoted:
        inc     rsi
.start:
        mov     rdi,rsi
.scan:
        cmp     byte [rdi],0
        je      .end
        cmp     byte [rdi],al
        je      .end
        test    al,al
        jnz     .next
        cmp     byte [rdi],32
        jbe     .end
.next:
        inc     rdi
        jmp     .scan
.end:
        cmp     rdi,rsi
        je      .out
        mov     byte [rdi],0
        mov     [refresh_ref],rsi
        mov     [refresh_delay],dl
.out:
        ret
.space:
        cmp     byte [rsi],0
        je      .out
        cmp     byte [rsi],32
        ja      .out
        inc     rsi
        jmp     .space

; CF clear and RSI = target for a short, non-self redirect. Keep this
; separate from layout so a reflow or encoding menu click never navigates.
refresh_target:
        mov     rsi,[refresh_ref]
        test    rsi,rsi
        jz      .stay
        cmp     byte [refresh_delay],10
        ja      .stay
        cmp     byte [refresh_hops],5
        jae     .stay
        lea     rdi,[reference]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        lea     rsi,[reference]
        call    resolve_link_target
        jc      .stay
        push    rsi
        lea     rdi,[doc_url]
.compare:
        lodsb
        scasb
        jne     .different
        test    al,al
        jnz     .compare
        pop     rsi
.stay:
        stc
        ret
.different:
        pop     rsi
        inc     byte [refresh_hops]
        clc
        ret

refresh_word db 'refresh',0
attr_http_equiv db 'http-equiv',0
attr_content db 'content',0

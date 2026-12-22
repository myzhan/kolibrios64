; R8 input field, RDI lowercase literal, EDX length. ZF set on equality.
field_equals:
        mov     ecx, edx
        mov     rsi, r8
.next:
        lodsb
        or      al, 32
        scasb
        jne     .out
        loop    .next
.out:
        ret

; Content-Disposition parameters may appear in either order. A valid
; UTF-8 filename* takes precedence over the ordinary ASCII fallback.
; RSI = value, RDI = destination. Keep the TCP receive cursor in R12.
read_attachment_name:
        push    r12
        mov     r12,rdi
.next:
        lodsb
        test    al,al
        jz      .out
        cmp     al,'"'
        je      .quoted
        cmp     al,';'
        jne     .next
        call    .skip_ws
        mov     r8,rsi
        lea     rdi,[filename_param]
        mov     edx,8
        call    field_equals
        jne     .resume
        xor     r10d,r10d
        cmp     byte [rsi],'*'
        jne     .equal
        inc     rsi
        inc     r10d
.equal:
        call    .skip_ws
        lodsb
        cmp     al,'='
        jne     .resume
        call    .skip_ws
        test    r10d,r10d
        jz      .plain
        mov     r8,rsi
        lea     rdi,[filename_charset]
        mov     edx,6
        call    field_equals
        jne     .resume
.language:
        lodsb
        cmp     al,39
        je      .token
        cmp     al,'-'
        je      .language
        cmp     al,'0'
        jb      .resume
        cmp     al,'9'
        jbe     .language
        or      al,32
        sub     al,'a'
        cmp     al,25
        jbe     .language
        jmp     .resume
.plain:
        cmp     byte [rsi],'"'
        jne     .token
        inc     rsi
        mov     r8,rsi
.string:
        lodsb
        test    al,al
        jz      .out
        cmp     al,92
        je      .escape
        cmp     al,'"'
        jne     .string
        lea     rcx,[rsi-1]
        jmp     .end
.token:
        mov     r8,rsi
.more:
        mov     al,[rsi]
        cmp     al,';'
        je      .token_end
        cmp     al,' '
        jbe     .token_end
        inc     rsi
        jmp     .more
.token_end:
        mov     rcx,rsi
.end:
        sub     rcx,r8
        call    .skip_ws
        cmp     byte [rsi],0
        je      .try
        cmp     byte [rsi],';'
        jne     .next
.try:
        push    rsi
        push    r10
        mov     rsi,r8
        mov     rdi,r12
        call    http_decode_leaf
        pop     r10
        pop     rsi
        jc      .next
        test    r10d,r10d
        jz      .next
.out:
        pop     r12
        ret
.resume:
        mov     rsi,r8
        jmp     .next
.quoted:
        lodsb
        test    al,al
        jz      .out
        cmp     al,'"'
        je      .next
        cmp     al,92
        jne     .quoted
.escape:
        lodsb
        test    al,al
        jnz     .quoted
        jmp     .out
.skip_ws:
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .ready
.advance:
        inc     rsi
        jmp     .skip_ws
.ready:
        ret

; RSI/ECX input, R10D nonzero for percent encoding, RDI destination.
; Validate the decoded component before updating an existing fallback.
http_decode_leaf:
        sub     rsp,HTTP_LEAF_BYTES+8
        mov     [rsp+HTTP_LEAF_BYTES],rdi
        mov     rdi,rsp
        lea     r9,[rsi+rcx]
        xor     r11d,r11d             ; UTF-16 units used on FAT32
.next:
        cmp     rsi,r9
        jae     .end
        lodsb
        cmp     r10d,2                ; already decoded UTF-8 from WebView
        je      .byte
        cmp     al,127
        jae     .bad
        test    r10d,r10d
        jz      .byte
        cmp     al,'%'
        jne     .byte
        lea     rdx,[rsi+2]
        cmp     rdx,r9
        ja      .bad
        lodsb
        call    .hex
        jc      .bad
        shl     al,4
        mov     dl,al
        lodsb
        call    .hex
        jc      .bad
        or      al,dl
.byte:
        cmp     al,32
        jb      .bad
        cmp     al,127
        je      .bad
        cmp     al,128
        jb      .ascii
        cmp     al,192
        jb      .store
        cmp     al,240
        jb      .unit
        inc     r11d
        jmp     .unit
.ascii:
        mov     r8,rdi
        lea     rdi,[unsafe_filename]
        mov     ecx,unsafe_filename.end-unsafe_filename
        repne scasb
        mov     rdi,r8
        je      .bad
.unit:
        inc     r11d
        cmp     r11d,255
        ja      .bad
.store:
        lea     rdx,[rsp+HTTP_LEAF_BYTES-1]
        cmp     rdi,rdx
        jae     .bad
        stosb
        jmp     .next
.end:
        cmp     rdi,rsp
        je      .bad
        cmp     byte [rdi-1],'.'
        je      .bad
        cmp     byte [rdi-1],' '
        je      .bad
        sub     rdi,rsp
        mov     r9d,edi
        mov     ecx,edi
        mov     rsi,rsp
        call    utf8_validate
        test    eax,eax
        jnz     .bad
        mov     rsi,rsp
        mov     rdi,[rsp+HTTP_LEAF_BYTES]
        mov     ecx,r9d
        rep movsb
        mov     byte [rdi],0
        add     rsp,HTTP_LEAF_BYTES+8
        clc
        ret
.bad:
        add     rsp,HTTP_LEAF_BYTES+8
        stc
        ret
.hex:
        sub     al,'0'
        cmp     al,9
        jbe     .ok
        or      al,32
        sub     al,'a'-'0'-10
        cmp     al,10
        jb      .invalid
        cmp     al,15
        ja      .invalid
.ok:
        clc
        ret
.invalid:
        stc
        ret
filename_param db 'filename'
filename_charset db 'utf-8',39
unsafe_filename db '/:',92,'*?"<>|'
.end:

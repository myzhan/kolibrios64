PICKER_FILTER_MAX = 255

; RSI = comma-separated extensions without dots. Return the byte length
; or -1. Empty strings select all files; every listed token must be nonempty.
picker_filter_length:
        xor     eax,eax
        xor     edx,edx
.next:
        mov     cl,[rsi+rax]
        test    cl,cl
        jz      .end
        cmp     eax,PICKER_FILTER_MAX
        jae     .invalid
        cmp     cl,','
        je      .comma
        cmp     cl,'!'
        jb      .invalid
        cmp     cl,'~'
        ja      .invalid
        cmp     cl,'.'
        je      .invalid
        cmp     cl,'*'
        je      .invalid
        cmp     cl,'/'
        je      .invalid
        cmp     cl,92                  ; backslash cannot be a suffix byte
        je      .invalid
        inc     edx
        inc     eax
        jmp     .next
.comma:
        test    edx,edx
        jz      .invalid
        xor     edx,edx
        inc     eax
        jmp     .next
.end:
        test    eax,eax
        jz      .out
        test    edx,edx
        jz      .invalid
.out:
        ret
.invalid:
        mov     eax,-1
        ret

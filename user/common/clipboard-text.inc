; Convert text between native editor encodings. EAX length, RSI input,
; RDI separate scratch buffer, R10D capacity, R9D source, R8D destination.
; On success replace the input and return its new length. On failure the
; input is unchanged and CF is set. Neither buffer requires a terminator.
clipboard_convert:
        cmp     eax, r10d
        ja      .fail
        cmp     r9d, CLIP_ENCODING_MAX
        ja      .fail
        cmp     r8d, CLIP_ENCODING_MAX
        ja      .fail
        cmp     r9d, r8d
        je      .ok
        push    rbx
        push    r12
        push    r13
        push    r14
        mov     r12, rsi
        mov     r13, rdi
        lea     r14, [rsi+rax]
        add     r10, rdi
        ; The single-byte pages occupy consecutive 256-byte tables.
        lea     rbx, [clip_cp866_map - 256]
        mov     edx, r9d
        shl     edx, 8
        add     rbx, rdx
        lea     r11, [clip_cp866_map - 256]
        mov     edx, r8d
        shl     edx, 8
        add     r11, rdx
.next:
        cmp     rsi, r14
        jae     .done
        movzx   eax, byte [rsi]
        inc     rsi
        cmp     eax, 128
        jb      .emit
        test    r9d, r9d
        jz      .decode_utf8
        movzx   eax, word [rbx+rax*2-256]
        test    eax, eax
        jz      .invalid
        test    r8d, r8d
        jnz     .lookup
        ; These single-byte code pages map entirely into the BMP.
        lea     rdx, [rdi+2]
        cmp     eax, 0x800
        jb      .two
        inc     rdx
        cmp     rdx, r10
        ja      .invalid
        mov     ecx, eax
        shr     ecx, 12
        or      cl, 0xe0
        mov     [rdi], cl
        inc     rdi
        mov     ecx, 0x80
        jmp     .tail
.two:
        cmp     rdx, r10
        ja      .invalid
        mov     ecx, 0xc0
.tail:
        mov     edx, eax
        shr     edx, 6
        and     edx, 63
        or      edx, ecx
        mov     [rdi], dl
        inc     rdi
        and     eax, 63
        or      eax, 128
.emit:
        cmp     rdi, r10
        jae     .invalid
        stosb
        jmp     .next
.decode_utf8:
        ; A four-byte scalar cannot be represented by these single-byte pages.
        cmp     eax, 0xc2
        jb      .invalid
        cmp     eax, 0xf0
        jae     .invalid
        mov     ecx, 1
        cmp     eax, 0xe0
        jb      .short
        inc     ecx
        and     eax, 15
        jmp     .decode
.short:
        and     eax, 31
.decode:
        cmp     rsi, r14
        jae     .invalid
        movzx   edx, byte [rsi]
        inc     rsi
        xor     edx, 128
        cmp     edx, 64
        jae     .invalid
        shl     eax, 6
        or      eax, edx
        loop    .decode
        cmp     eax, 0x800
        jae     .lookup
        cmp     byte [rsi-2], 0xc2
        jb      .invalid                  ; overlong three-byte sequence
.lookup:
        push    rdi
        mov     rdi, r11
        mov     ecx, 128
        repne scasw
        pop     rdi
        jne     .invalid
        mov     eax, 255
        sub     eax, ecx
        jmp     .emit
.done:
        sub     rdi, r13
        mov     rax, rdi
        mov     rcx, rdi
        mov     rdi, r12
        mov     rsi, r13
        rep movsb
        clc
        jmp     .restore
.invalid:
        stc
.restore:
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret
.fail:
        stc
        ret
.ok:
        clc
        ret

; Unicode values of bytes 80h..FFh. Zero denotes an undefined byte.
clip_cp866_map:
include 'cp866-unicode.inc'
clip_cp1251_map:
        dw 0x0402,0x0403,0x201a,0x0453,0x201e,0x2026,0x2020,0x2021
        dw 0x20ac,0x2030,0x0409,0x2039,0x040a,0x040c,0x040b,0x040f
        dw 0x0452,0x2018,0x2019,0x201c,0x201d,0x2022,0x2013,0x2014
        dw 0x0000,0x2122,0x0459,0x203a,0x045a,0x045c,0x045b,0x045f
        dw 0x00a0,0x040e,0x045e,0x0408,0x00a4,0x0490,0x00a6,0x00a7
        dw 0x0401,0x00a9,0x0404,0x00ab,0x00ac,0x00ad,0x00ae,0x0407
        dw 0x00b0,0x00b1,0x0406,0x0456,0x0491,0x00b5,0x00b6,0x00b7
        dw 0x0451,0x2116,0x0454,0x00bb,0x0458,0x0405,0x0455,0x0457
        dw 0x0410,0x0411,0x0412,0x0413,0x0414,0x0415,0x0416,0x0417
        dw 0x0418,0x0419,0x041a,0x041b,0x041c,0x041d,0x041e,0x041f
        dw 0x0420,0x0421,0x0422,0x0423,0x0424,0x0425,0x0426,0x0427
        dw 0x0428,0x0429,0x042a,0x042b,0x042c,0x042d,0x042e,0x042f
        dw 0x0430,0x0431,0x0432,0x0433,0x0434,0x0435,0x0436,0x0437
        dw 0x0438,0x0439,0x043a,0x043b,0x043c,0x043d,0x043e,0x043f
        dw 0x0440,0x0441,0x0442,0x0443,0x0444,0x0445,0x0446,0x0447
        dw 0x0448,0x0449,0x044a,0x044b,0x044c,0x044d,0x044e,0x044f
clip_koi8r_map:
        dw 0x2500,0x2502,0x250c,0x2510,0x2514,0x2518,0x251c,0x2524
        dw 0x252c,0x2534,0x253c,0x2580,0x2584,0x2588,0x258c,0x2590
        dw 0x2591,0x2592,0x2593,0x2320,0x25a0,0x2219,0x221a,0x2248
        dw 0x2264,0x2265,0x00a0,0x2321,0x00b0,0x00b2,0x00b7,0x00f7
        dw 0x2550,0x2551,0x2552,0x0451,0x2553,0x2554,0x2555,0x2556
        dw 0x2557,0x2558,0x2559,0x255a,0x255b,0x255c,0x255d,0x255e
        dw 0x255f,0x2560,0x2561,0x0401,0x2562,0x2563,0x2564,0x2565
        dw 0x2566,0x2567,0x2568,0x2569,0x256a,0x256b,0x256c,0x00a9
        dw 0x044e,0x0430,0x0431,0x0446,0x0434,0x0435,0x0444,0x0433
        dw 0x0445,0x0438,0x0439,0x043a,0x043b,0x043c,0x043d,0x043e
        dw 0x043f,0x044f,0x0440,0x0441,0x0442,0x0443,0x0436,0x0432
        dw 0x044c,0x044b,0x0437,0x0448,0x044d,0x0449,0x0447,0x044a
        dw 0x042e,0x0410,0x0411,0x0426,0x0414,0x0415,0x0424,0x0413
        dw 0x0425,0x0418,0x0419,0x041a,0x041b,0x041c,0x041d,0x041e
        dw 0x041f,0x042f,0x0420,0x0421,0x0422,0x0423,0x0416,0x0412
        dw 0x042c,0x042b,0x0417,0x0428,0x042d,0x0429,0x0427,0x042a
assert clip_cp1251_map - clip_cp866_map = 256
assert clip_koi8r_map - clip_cp866_map = 512
assert $ - clip_cp866_map = CLIP_ENCODING_MAX * 256

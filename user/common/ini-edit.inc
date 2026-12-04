; RDI/ECX = mutable INI bytes/length, R9D = capacity, RSI/RDX/R8 = NUL-
; terminated section, key, value. EAX = new length or -1 (no modification).
; Replaces only the matched bytes; missing keys/sections are inserted as CRLF.
ini_store:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,432
        mov     r12,rdi
        mov     r13d,ecx
        mov     r14d,r9d
        mov     r15,r8
        mov     [rsp+400],rsi
        mov     [rsp+408],rdx
        cmp     ecx,r9d
        ja      .bad
        call    ini_value
        jc      .missing
        mov     rbx,rsi                 ; insertion position
        lea     rbp,[rsi+rcx]           ; old tail
        mov     rdi,rsp
        mov     rsi,r15
        call    .string
        jc      .bad
        jmp     .splice
.missing:
        lea     rbp,[r12+r13]
        test    r8,r8
        cmovnz  rbp,r8
        mov     rbx,rbp
        mov     rdi,rsp
        cmp     rbx,r12
        je      .section
        cmp     byte [rbx-1],10
        je      .section
        cmp     byte [rbx-1],13
        je      .section
        mov     ax,0x0a0d
        stosw
.section:
        test    r8,r8
        jnz     .key
        mov     al,'['
        stosb
        mov     rsi,[rsp+400]
        call    .string
        jc      .bad
        mov     al,']'
        stosb
        mov     ax,0x0a0d
        stosw
.key:
        mov     rsi,[rsp+408]
        call    .string
        jc      .bad
        mov     al,'='
        stosb
        mov     rsi,r15
        call    .string
        jc      .bad
        mov     ax,0x0a0d
        stosw
.splice:
        sub     rdi,rsp
        mov     r15,rdi
        lea     r8,[r12+r13]
        mov     rcx,r8
        sub     rcx,rbp                  ; remaining bytes following old value
        lea     r9,[rbx+r15]
        lea     r10,[r9+rcx]
        sub     r10,r12
        cmp     r10,r14
        ja      .bad
        test    ecx,ecx
        jz      .write
        mov     rsi,rbp
        mov     rdi,r9
        cmp     rdi,rsi
        jbe     .shift
        lea     rdi,[rdi+rcx-1]
        lea     rsi,[rsi+rcx-1]
        std
.shift:
        rep movsb
        cld
.write:
        mov     rsi,rsp
        mov     rdi,rbx
        mov     rcx,r15
        rep movsb
        mov     eax,r10d
        jmp     .out
.bad:
        mov     eax,-1
.out:
        add     rsp,432
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret
.string:
        ; The three components occupy at most 3 x 127 bytes, plus delimiters.
        mov     ecx,128
.char:
        lodsb
        test    al,al
        jz      .ok
        cmp     al,13
        je      .invalid
        cmp     al,10
        je      .invalid
        stosb
        loop    .char
.invalid:
        stc
        ret
.ok:
        clc
        ret

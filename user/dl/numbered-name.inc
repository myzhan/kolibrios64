; EAX = collision number, RSI = validated UTF-8 leaf, RDI = destination,
; ECX = available path bytes excluding NUL. Fit both bytes and UTF-16
; units before writing any prefix. Keep the tail, including the extension.
numbered_name:
        sub     rsp,16
        mov     r11,rdi
        mov     r10d,ecx
        push    rsi
        lea     rdi,[rsp+8]
        call    format_decimal
        pop     rsi
        mov     byte [rdi-1],'_'
        sub     rdi,rsp
        mov     ecx,r10d
        mov     r10d,255
        sub     r10d,edi
        mov     r9d,edi
        mov     rdi,r11
        sub     ecx,r9d
        jbe     .empty
        mov     r8,rsi
        xor     edx,edx
.count:
        mov     al,[r8]
        test    al,al
        jz      .check
        inc     r8
        cmp     al,128
        jb      .unit
        cmp     al,192
        jb      .count
        cmp     al,240
        jb      .unit
        inc     edx
.unit:
        inc     edx
        jmp     .count
.check:
        cmp     rsi,r8
        je      .empty
        cmp     edx,r10d
        ja      .skip
        mov     rax,r8
        sub     rax,rsi
        cmp     eax,ecx
        ja      .skip
        mov     r8,rsi
        mov     rsi,rsp
        mov     edx,ecx
        mov     ecx,r9d
        rep movsb
        mov     ecx,edx
        mov     rsi,r8
        add     rsp,16
        clc
        ret
.skip:
        dec     edx
        cmp     byte [rsi],240
        jb      .advance
        dec     edx
.advance:
        inc     rsi
        mov     al,[rsi]
        and     al,0xc0
        cmp     al,0x80
        je      .advance
        jmp     .check
.empty:
        add     rsp,16
        stc
        ret

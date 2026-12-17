; RSI points to an already validated UTF-8 leaf. Reserve two UTF-16 units
; for "N_" and fit ECX remaining path bytes, keeping the extension intact.
; Return a nonempty suffix in RSI or set carry if no character fits.
numbered_name:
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
        cmp     edx,253
        ja      .skip
        mov     rax,r8
        sub     rax,rsi
        cmp     eax,ecx
        ja      .skip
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
        stc
        ret

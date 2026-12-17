; Insert ECX validated bytes from paste_buffer into RDI (R9D payload limit).
; Keep the original field and selection untouched on overflow.
line_insert_bytes:
        mov     r10d,ecx
        mov     r11,rdi
        mov     eax,[input_len]
        mov     edx,[cursor]
        cmp     byte [select_all],0
        je      .capacity
        xor     eax,eax
        xor     edx,edx
.capacity:
        lea     ecx,[rax+r10]
        cmp     ecx,r9d
        ja      .bad
        mov     [input_len],ecx
        lea     rsi,[rdi+rax]
        lea     rdi,[rsi+r10]
        mov     ecx,eax
        sub     ecx,edx
        inc     ecx
        std
        rep movsb
        cld
        inc     rdi
        sub     rdi,r10
        lea     rsi,[paste_buffer]
        mov     ecx,r10d
        rep movsb
        mov     rdi,r11
        mov     ecx,[input_len]
        mov     byte [rdi+rcx],0
        mov     byte [select_all],0
        lea     eax,[rdx+r10]
        mov     [cursor],eax
        mov     eax,1
        ret
.bad:
        mov     eax,-1
        ret

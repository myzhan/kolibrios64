; KolibriOS ASCL two-word generator. ECX = nonzero modulus; EAX = remainder.
ascl_random:
        mov     ax, [seed1]
        mov     bx, [seed2]
        mov     si, ax
        mov     di, bx
        mov     dl, ah
        mov     ah, al
        mov     al, bh
        mov     bh, bl
        xor     bl, bl
        rcr     dl, 1
        rcr     ax, 1
        rcr     bx, 1
        add     bx, di
        adc     ax, si
        add     bx, 0x62e9
        adc     ax, 0x3619
        mov     [seed1], bx
        mov     [seed2], ax
        movzx   eax, ax
        xor     edx, edx
        div     ecx
        mov     eax, edx
        ret

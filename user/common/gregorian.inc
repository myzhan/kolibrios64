; EDI year, ESI month (1 through 12), returns days in EAX.
gregorian_month_days:
        lea     r11, [gregorian_months]
        movzx   eax, byte [r11 + rsi - 1]
        cmp     esi, 2
        jne     .done
        test    edi, 3
        jnz     .done
        mov     eax, edi
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        test    edx, edx
        jnz     .leap
        test    eax, 3
        jz      .leap
        mov     eax, 28
        ret
.leap:
        mov     eax, 29
.done:
        ret

gregorian_months db 31,28,31,30,31,30,31,31,30,31,30,31

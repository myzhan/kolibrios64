; Parse the two fields after "--clipboard ". RSI points to the first
; digit. On success return the item index in RSI and the revision in R8.
clipboard_argument:
        call    clipboard_number
        jc      .unavailable
        cmp     byte [rsi], ' '
        jne     .unavailable
        mov     r14, rax
        inc     rsi
        call    clipboard_number
        jc      .unavailable
        cmp     byte [rsi], 0
        jne     .unavailable
        mov     r8, rax
        mov     rsi, r14
        clc
        ret
.unavailable:
        stc
        ret

; Read one unsigned decimal field, leaving RSI on its separator.
clipboard_number:
        xor     eax, eax
        mov     rdi, rsi
.next:
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .end
        imul    rax, 10
        jo      .invalid
        add     rax, rdx
        jo      .invalid
        inc     rsi
        jmp     .next
.end:
        cmp     rsi, rdi
        je      .invalid
        clc
        ret
.invalid:
        stc
        ret

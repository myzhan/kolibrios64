include 'fullscreen-indexed.inc'

; EBX/ECX = start, EAX/EDX = end. Walk the longer axis first, including
; both endpoints and advancing the shorter axis only on a negative error.
line:
        lea     rdi, [bitmap]
        imul    esi, ecx, WIDTH
        add     esi, ebx
if defined HUE_INDICES
        lea     rdi, [rdi + rsi*2]
else
        add     rdi, rsi
end if
        mov     r8, 1
        mov     r9, WIDTH
        sub     eax, ebx
        jns     .positive_x
        neg     eax
        neg     r8
.positive_x:
        sub     edx, ecx
        jns     .positive_y
        neg     edx
        neg     r9
.positive_y:
        cmp     eax, edx
        jae     .major
        xchg    eax, edx
        xchg    r8, r9
.major:
if defined HUE_INDICES
        add     r8, r8
        add     r9, r9
end if
        mov     esi, eax
        shr     esi, 1
        lea     ecx, [eax + 1]
.plot:
if defined HUE_INDICES
        mov     word [rdi], r11w
else
        mov     byte [rdi], 1
end if
        add     rdi, r8
        sub     esi, edx
        jns     .next
        add     esi, eax
        add     rdi, r9
.next:
        dec     ecx
        jnz     .plot
        ret

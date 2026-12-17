include 'fullscreen-indexed.inc'

; EBX/ECX = start, EAX/EDX = end. Walk the longer axis first, including
; both endpoints and advancing the shorter axis only on a negative error.
line:
        mov     esi, [frame_w]
        imul    esi, ecx
        add     esi, ebx
        mov     rdi, [frame]
if defined FULLSCREEN_BGRX
        lea     rdi, [rdi + rsi*4]
else
if defined HUE_INDICES
        lea     rdi, [rdi + rsi*2]
else
        add     rdi, rsi
end if
end if
        mov     r8, 1
        mov     r9d, [frame_w]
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
if defined FULLSCREEN_BGRX
        shl     r8, 2
        shl     r9, 2
else if defined HUE_INDICES
        add     r8, r8
        add     r9, r9
end if
        mov     esi, eax
        shr     esi, 1
        lea     ecx, [eax + 1]
.plot:
if defined FULLSCREEN_BGRX
        mov     [rdi], r11d
else if defined HUE_INDICES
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

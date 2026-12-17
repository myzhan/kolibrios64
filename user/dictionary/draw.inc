; RSI = source, ECX = maximum columns, DL = delimiter, R8 = destination.
; Return RSI at the delimiter or the first undisplayed byte.
draw_span:
        lea     rdi,[scratch]
.copy:
        mov     al,[rsi]
        cmp     al,dl
        je      .end
        stosb
        inc     rsi
        loop    .copy
.end:
        mov     byte [rdi],0
        push    rsi
        lea     rsi,[scratch]
        xor     ebx,ebx
        call    draw_text6
        pop     rsi
        ret

draw_window:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 5,5,350,15,0
        canvas_box 6,6,348,13,0xffffff
        mov     eax,[input_len]
        test    eax,eax
        jz      .caret
        cmp     byte [select_all],0
        je      .caret
        imul    eax,6
        canvas_box 8,7,eax,11,0x6f9480
        jmp     .input
.caret:
        imul    eax,[cursor],6
        add     eax,8
        canvas_box eax,7,1,11,0
.input:
        lea     rsi,[field]
        lea     r8,[frame+8*STRIDE+8*4]
        xor     ebx,ebx
        call    draw_text6
        mov     dword [first_y],37
        mov     rsi,[message]
        test    rsi,rsi
        jz      .exact
        lea     r8,[frame+25*STRIDE+7*4]
        jmp     .notice
.exact:
        mov     rsi,[exact]
        test    rsi,rsi
        jz      NextPerev
        lea     r8,[frame+25*STRIDE+7*4]
        mov     ecx,81
        mov     dl,13
        call    draw_span
        cmp     byte [rsi],13
        je      NextPerev
        ; Long translations in the original word list can exceed 80 cells.
        mov     dword [first_y],45
        lea     r8,[frame+33*STRIDE+7*4]
        mov     ecx,81
        mov     dl,13
        call    draw_span
        jmp     NextPerev
.notice:
        call    draw_text6
        jmp     present_canvas

NextPerev:
        mov     r12d,[top]
        lea     r13d,[r12+Lines]
        imul    eax,[first_y],STRIDE
        lea     r14,[frame+7*4]
        add     r14,rax
        lea     r15,[matches]
.row:
        cmp     r12d,[count]
        jae     .done
        mov     rsi,[r15+r12*8]
        mov     r8,r14
        mov     ecx,19
        mov     dl,' '
        call    draw_span
        mov     rdi,rsi
        call    skip_spaces
        mov     rsi,rdi
        lea     r8,[r14+120*4]
        mov     ecx,61
        mov     dl,13
        call    draw_span
        add     r14,8*STRIDE
        inc     r12d
        cmp     r12d,r13d
        jb      .row
.done:
        cmp     dword [count],Lines
        jbe     present_canvas
        lea     rsi,[more]
        lea     r8,[frame+8*STRIDE+368*4]
        xor     ebx,ebx
        call    draw_text6
        jmp     present_canvas
more db 'PgUp / PgDn',0

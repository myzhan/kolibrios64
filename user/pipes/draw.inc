paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,BACK
        canvas_box 100,4,72,16,BUTTON
        canvas_box 180,4,72,16,BUTTON
        canvas_box 260,4,72,16,BUTTON
        canvas_text 20,5,GOLD,toolbar
        canvas_text 18,371,GOLD,scorebar
        canvas_text 338,381,0x7f7f55,copy_text
        mov     eax, [seconds]
        mov     ecx, 2
        mov     r12d, 60
        mov     r13d, 371
        mov     r14d, PINK
        call    number
        mov     eax, [score]
        mov     ecx, 5
        mov     r12d, 140
        call    number
        mov     eax, [level]
        mov     ecx, 2
        mov     r12d, 244
        call    number
        lea     r15, [board]
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.tile:
        movzx   eax, byte [r15]
        inc     r15
        cmp     al, 26                  ; second passage through a cross
        jne     .image
        mov     eax, 16
.image:
        shl     eax, 12
        lea     rsi, [tiles]
        add     rsi, rax
        imul    eax, r12d, 33*STRIDE
        lea     rdi, [frame+26*STRIDE+15*4]
        add     rdi, rax
        imul    eax, r13d, 33*4
        add     rdi, rax
        mov     edx, 32
.scanline:
        mov     ecx, 32
        rep     movsd
        add     rdi, STRIDE-128
        dec     edx
        jnz     .scanline
        inc     r13d
        cmp     r13d, 14
        jb      .tile
        inc     r12d
        cmp     r12d, 10
        jb      .row
        mov     eax, [state]
        cmp     eax, COUNTDOWN
        je      present_canvas
        cmp     eax, FLOW
        je      present_canvas
        canvas_box 146,166,200,40,0
        canvas_box 148,168,196,36,GOLD
        cmp     dword [state], READY
        je      .idle
        cmp     dword [state], WON
        je      .won
        canvas_text 170,172,BUTTON,lost_msg
        canvas_text 178,189,BUTTON,your_score
        mov     eax, [score]
        mov     ecx, 5
        mov     r12d, 268
        mov     r13d, 189
        mov     r14d, BUTTON
        call    number
        jmp     present_canvas
.won:
        canvas_text 124,170,BUTTON,win_msg
        canvas_text 124,187,BUTTON,win_next
        jmp     present_canvas
.idle:
        canvas_text 159,178,BUTTON,start_msg
        jmp     present_canvas

; Original number boxes have two or five zero-padded decimal places.
number:
        lea     rsi, [digits]
        mov     byte [rsi+rcx], 0
        mov     edi, 10
.digit:
        xor     edx, edx
        div     edi
        add     dl, '0'
        mov     [rsi+rcx-1], dl
        loop    .digit
        mov     rcx, rsi
        mov     edx, r14d
        mov     esi, r13d
        mov     edi, r12d
        jmp     draw_text

toolbar db 'New Game:    Easy     Normal    Hard',0
scorebar db 'Time:    Score:       Level:',0
copy_text db '2006, Mario Birkner',0
lost_msg db 'G a m e   O v e r !',0
start_msg db 'Start a new game first',0
win_msg db '          G r e a t !           ',0
win_next db "       Let's keep going!        ",0
your_score db 'Your Score:',0

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 1,y_size-47,x_size-11,17,0x6688dd
        canvas_box 67,y_size-45,23,13,0xaaaaaa
        xor     ebx,ebx
        lea     rsi,[button_no]
        lea     r8,[frame+(y_size-42)*STRIDE+5*4]
        call    draw_text6
        mov     eax,[button_press]
        mov     ecx,3
        mov     edi,10
        lea     rsi,[number]
.digit:
        xor     edx,edx
        div     edi
        add     dl,'0'
        mov     [rsi+rcx-1],dl
        loop    .digit
        lea     r8,[frame+(y_size-42)*STRIDE+70*4]
        call    draw_text6
        canvas_box 0,0,CLIENT_W,MENU_HEIGHT,[colors+SC_WORK]
        canvas_box 0,MENU_HEIGHT-1,CLIENT_W,1,[colors+SC_WORK_DARK]
        mov     r12d,2
        lea     r13,[headers]
        mov     r14d,1
.header:
        mov     ebx,[colors+SC_WORK_TEXT]
        cmp     r14d,[opened]
        jne     .label
        canvas_box r12d,0,MAIN_WIDTH,MENU_HEIGHT,[colors+SC_WORK_BUTTON]
        mov     ebx,[colors+SC_WORK_BUTTON_TEXT]
.label:
        lea     r8,[frame+4*STRIDE+10*4]
        lea     r8,[r8+r12*4]
        mov     rsi,r13
        call    draw_text6
        add     r13,5
        add     r12d,MAIN_WIDTH
        inc     r14d
        cmp     r14d,4
        jbe     .header
        cmp     dword [opened],0
        je      .present
        call    current_menu
        canvas_box r12d,MENU_HEIGHT,POP_WIDTH,1,[colors+SC_WORK_DARK]
        mov     r14d,MENU_HEIGHT+1
.row:
        movzx   r15d,byte [r13]
        test    r15d,r15d
        jz      .bottom
        canvas_box r12d,r14d,POP_WIDTH,r15d,[colors+SC_WORK_DARK]
        lea     edi,[r12+1]
        cmp     r15d,DIVIDER
        je      .separator
        mov     ebx,[colors+SC_WORK_TEXT]
        mov     ecx,[colors+SC_WORK]
        cmp     r13,[focused]
        jne     .fill
        mov     ecx,[colors+SC_WORK_BUTTON]
        mov     ebx,[colors+SC_WORK_BUTTON_TEXT]
.fill:
        canvas_box edi,r14d,POP_WIDTH-2,ROW_HEIGHT,ecx
        lea     rsi,[r13+2]
        imul    eax,r14d,STRIDE
        lea     r8,[frame+4*STRIDE+8*4]
        add     r8,rax
        lea     r8,[r8+r12*4]
        call    draw_text6
        jmp     .advance
.separator:
        canvas_box edi,r14d,POP_WIDTH-2,1,[colors+SC_WORK_LIGHT]
.advance:
        add     r14d,r15d
        add     r13,ENTRY_SIZE
        jmp     .row
.bottom:
        canvas_box r12d,r14d,POP_WIDTH,1,[colors+SC_WORK_DARK]
.present:
        jmp     present_canvas

draw_header:
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .title
        mov     [today],eax
.title:
        mov     eax,[month]
        lea     rdx,[words]
        mov     rcx,[rdx+rax*8-8]
        mov     edi,GRID_X
        mov     esi,18
        mov     edx,COLOR_TITLE
        call    draw_text
        mov     eax,[year]
        cmp     byte [typing],0
        je      .year
        mov     eax,[draft_year]
.year:
        lea     rdi,[decimal_text]
        call    format_decimal
        canvas_text 112,18,COLOR_TITLE,decimal_text
        canvas_text 104,18,COLOR_MUTED,down_text
        canvas_button 152,12,26,26,COLOR_PANEL
        canvas_button 180,12,26,26,COLOR_PANEL
        canvas_text 161,18,COLOR_TEXT,left_text
        canvas_text 189,18,COLOR_TEXT,right_text
        cmp     byte [focus],1
        jne     .check_year
        canvas_box 24,36,82,2,COLOR_TITLE
        jmp     .clock
.check_year:
        cmp     byte [focus],2
        jne     .clock
        canvas_box 112,36,32,2,COLOR_TITLE
.clock:
        call    draw_clock
        cmp     dword [today],0
        jne     .done
        cal_text 442,18,COLOR_MUTED,35
.done:
        ret

draw_dropdown:
        mov     r12d,1
.item:
        imul    r13d,r12d,18
        add     r13d,22
        mov     ecx,COLOR_PANEL
        cmp     r12b,[dropdown]
        jne     .draw
        mov     ecx,COLOR_SELECTED
.draw:
        canvas_box GRID_X,r13d,108,18,ecx
        mov     edi,GRID_X+8
        lea     esi,[r13+1]
        mov     edx,COLOR_TEXT
        lea     rcx,[words]
        mov     rcx,[rcx+r12*8-8]
        call    draw_text
        inc     r12d
        cmp     r12d,12
        jbe     .item
        ret

down_text db 'v',0
left_text db '<',0
right_text db '>',0

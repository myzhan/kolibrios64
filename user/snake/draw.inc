place_window:
        mov     ecx,6
        cmp     dword [cell],20
        jbe     .font
        mov     ecx,8
.font:
        mov     [font_width],ecx
        mov     eax,[cell]
        shr     eax,1
        mov     edx,eax
        shr     edx,1
        add     eax,edx
        mov     [edge],eax
        add     eax,[cell]
        mov     [grid_x],eax
        imul    edx,[cell],GRID_W
        lea     edx,[rdx+rax*2]
        mov     [win_w],edx
        mov     eax,[edge]
        add     eax,25
        mov     [grid_y],eax
        imul    ecx,[cell],GRID_H
        lea     ecx,[rcx+rax*2+5]
        mov     [win_h],ecx
        mov     esi,ecx
        shl     esi,16
        or      esi,edx
        mov     eax,1024
        sub     eax,edx
        shr     eax,1
        mov     edx,716
        sub     edx,ecx
        imul    edx,3
        shr     edx,2
        shl     edx,16
        or      edx,eax
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        ret
update_caption:
        lea     rdi,[name_buf]
        lea     rsi,[caption]
        mov     ecx,5
        rep movsb
        cmp     byte [mode],0
        je      .level
        test    byte [lives_style],1
        jz      .level
        call    .divider
        mov     eax,[lives]
        add     al,'0'
        stosb
        lea     rsi,[live_label]
        mov     ecx,8
        rep movsb
.level:
        cmp     byte [level_titles],0
        je      .set
        call    .divider
        mov     rsi,[stage]
        mov     eax,[rsi+64]
        lea     rsi,[stage_data]
        add     rsi,rax
        mov     ecx,58
        call    copy_bounded_text
        add     rdi,rax
.set:
        lea     rsi,[name_buf]
        mov     rdx,rdi
        sub     rdx,rsi
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        ret
.divider:
        mov     al,' '
        stosb
        mov     al,[separator]
        stosb
        mov     al,' '
        stosb
        ret

draw_game:
        xor     edi,edi
        xor     esi,esi
        mov     edx,[win_w]
        mov     r8d,[win_h]
        mov     ecx,[palette+C_BACK*4]
        call    fill_box
        call    draw_grid
        movzx   eax,byte [screen]
        cmp     eax,MENU
        je      .menu
        cmp     eax,PLAY
        je      .play
        cmp     eax,PAUSE_SCREEN
        je      .pause
        cmp     eax,SPLASH
        je      .splash
        cmp     eax,RECORD_SCREEN
        je      .record
        lea     rsi,[picture_game_over]
        mov     edi,1
        mov     edx,1
        mov     ecx,26
        mov     r8d,13
        mov     r9d,[palette+C_OVER*4]
        call    bitmap
        jmp     .scores
.record:
        lea     rsi,[picture_you_win]
        mov     edi,1
        mov     edx,1
        mov     ecx,26
        mov     r8d,12
        mov     r9d,[palette+C_WIN*4]
        call    bitmap
        lea     rcx,[record_label]
        call    top_label
        lea     rcx,[champion]
        call    bottom_label
        jmp     present_game
.pause:
        lea     rsi,[picture_pause]
        mov     edi,2
        mov     edx,4
        mov     ecx,24
        mov     r8d,6
        mov     r9d,[palette+C_PAUSE*4]
        call    bitmap
        lea     rcx,[menu_label]
        call    top_label
        lea     rcx,[resume_label]
        call    bottom_label
        jmp     present_game
.splash:
        mov     edi,[grid_x]
        mov     esi,[grid_y]
        imul    edx,[cell],GRID_W
        imul    r8d,[cell],GRID_H
        mov     ecx,[palette+C_SPLASH*4]
        call    fill_box
        lea     rsi,[picture_level]
        mov     edi,2
        mov     edx,1
        mov     ecx,24
        mov     r8d,5
        mov     r9d,[palette+C_SPLASH_LABEL*4]
        call    bitmap
        mov     eax,[stage_no]
        xor     edx,edx
        mov     ecx,10
        div     ecx
        push    rdx
        mov     edi,9
        call    level_digit
        pop     rax
        mov     edi,15
        call    level_digit
        jmp     present_game
.menu:
        lea     rsi,[picture_first_menu_snake]
        mov     edi,2
        mov     edx,1
        mov     ecx,24
        mov     r8d,5
        mov     r9d,[palette+C_LOGO*4]
        call    bitmap
        lea     rsi,[picture_first_menu_version]
        mov     edi,3
        mov     edx,8
        mov     ecx,11
        mov     r8d,5
        mov     r9d,[palette+C_VERSION*4]
        call    bitmap
        lea     rcx,[exit_label]
        call    top_label
        lea     rcx,[start_label]
        call    bottom_label
        lea     rbx,[play_button]
        mov     edi,16
        mov     esi,8
        mov     edx,4
        call    menu_button
        lea     rbx,[exit_button]
        mov     edi,21
        mov     esi,8
        mov     edx,4
        call    menu_button
        lea     rbx,[classic_button]
        cmp     byte [mode],0
        je      .mode
        lea     rbx,[levels_button]
.mode:
        mov     edi,16
        mov     esi,10
        mov     edx,9
        call    menu_button
        lea     rbx,[inc_button]
        mov     edi,16
        mov     esi,12
        mov     edx,4
        call    menu_button
        lea     rbx,[dec_button]
        mov     edi,21
        mov     esi,12
        mov     edx,4
        call    menu_button
        jmp     present_game
.play:
        xor     r12d,r12d
        lea     r13,[board]
.cells:
        movzx   eax,byte [r13+r12]
        test    eax,eax
        jz      .next
        mov     ecx,[palette+C_STONE*4]
        cmp     eax,1
        je      .block
        mov     ecx,[palette+C_BODY*4]
.block:
        mov     eax,r12d
        call    draw_square
.next:
        inc     r12d
        cmp     r12d,CELLS
        jb      .cells
        mov     eax,[length]
        lea     rdi,[body]
        movzx   eax,word [rdi+rax*2-2]
        mov     r12d,eax
        mov     ecx,[palette+C_HEAD*4]
        call    draw_square
        mov     eax,[food]
        mov     ecx,[palette+C_FOOD*4]
        call    draw_square
        cmp     byte [mode],0
        je      .labels
        test    byte [lives_style],2
        jz      .labels
        mov     eax,r12d
        xor     edx,edx
        mov     ecx,GRID_W
        div     ecx
        imul    eax,[cell]
        imul    edx,[cell]
        mov     edi,[grid_x]
        add     edi,edx
        mov     esi,[grid_y]
        add     esi,eax
        mov     eax,[cell]
        shr     eax,1
        lea     edi,[rdi+rax-3]
        lea     esi,[rsi+rax-4]
        mov     eax,[lives]
        add     al,'0'
        mov     byte [value_buf],al
        mov     byte [value_buf+1],0
        lea     rcx,[value_buf]
        mov     edx,[palette+C_LIVES*4]
        call    game_text
.labels:
        lea     rcx,[pause_label]
        call    top_label
.scores:
        ; Coordinates from Draw_level_strings: offsets in font columns.
        imul    r14d,[cell],GRID_H
        add     r14d,[grid_y]
        add     r14d,10
        mov     r15d,[font_width]
        imul    ebx,[cell],GRID_W
        add     ebx,[grid_x]
        mov     eax,[score]
        lea     rdi,[value_buf]
        call    format_decimal
        imul    edi,r15d,3
        add     edi,[grid_x]
        mov     esi,r14d
        lea     rcx,[score_label]
        mov     edx,[palette+C_SCORE_LABEL*4]
        call    game_text
        imul    edi,r15d,11
        add     edi,[grid_x]
        mov     esi,r14d
        lea     rcx,[value_buf]
        mov     edx,[palette+C_SCORE*4]
        call    game_text
        movzx   eax,byte [mode]
        lea     rdi,[best]
        mov     eax,[rdi+rax*4]
        lea     rdi,[value_buf]
        call    format_decimal
        imul    edi,r15d,-21
        add     edi,ebx
        mov     esi,r14d
        lea     rcx,[best_label]
        mov     edx,[palette+C_BEST_LABEL*4]
        call    game_text
        imul    edi,r15d,-10
        add     edi,ebx
        mov     esi,r14d
        lea     rcx,[value_buf]
        mov     edx,[palette+C_BEST*4]
        call    game_text
        add     r14d,19
        imul    edi,r15d,-21
        add     edi,ebx
        mov     esi,r14d
        lea     rcx,[champ_label]
        mov     edx,[palette+C_CHAMP_LABEL*4]
        call    game_text
        imul    edi,r15d,-10
        add     edi,ebx
        mov     esi,r14d
        movzx   eax,byte [mode]
        shl     eax,4
        lea     rcx,[champions]
        add     rcx,rax
        mov     edx,[palette+C_CHAMP*4]
        call    game_text
        cmp     byte [mode],0
        je      present_game
        imul    edi,r15d,3
        add     edi,[grid_x]
        mov     esi,r14d
        lea     rcx,[level_label]
        mov     edx,[palette+C_LEVEL_LABEL*4]
        call    game_text
        mov     eax,[stage_no]
        lea     rdi,[value_buf]
        call    format_decimal
        imul    edi,r15d,11
        add     edi,[grid_x]
        mov     esi,r14d
        lea     rcx,[value_buf]
        mov     edx,[palette+C_LEVEL*4]
        call    game_text
present_game:
        ; Pack the dynamic-sized client from its fixed drawing stride.
        lea     rsi,[frame]
        mov     rdi,rsi
        mov     r8d,[win_h]
.row:
        mov     r9,rsi
        mov     ecx,[win_w]
        rep movsd
        lea     rsi,[r9+STRIDE]
        dec     r8d
        jnz     .row
        lea     rdi,[frame]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,[win_w]
        mov     r8d,[win_h]
        mov     eax,SYS_BLIT
        syscall
        ret

level_digit:
        imul    eax,5
        lea     rsi,[digits_font]
        add     rsi,rax
        mov     edx,8
        mov     ecx,4
        mov     r8d,5
        mov     r9d,[palette+C_SPLASH_NUMBER*4]
        jmp     bitmap
; Draw a row-major, MSB-first original sprite onto whole grid cells.
bitmap:
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,24
        mov     [rsp],edi
        mov     [rsp+4],edx
        mov     [rsp+8],ecx
        mov     [rsp+12],r8d
        mov     [rsp+16],r9d
        lea     ebp,[rcx+7]
        shr     ebp,3
        mov     r15,rsi
        xor     r14d,r14d
.row:
        xor     r13d,r13d
.col:
        mov     eax,r13d
        shr     eax,3
        movzx   edx,byte [r15+rax]
        mov     ecx,r13d
        and     ecx,7
        xor     ecx,7
        bt      edx,ecx
        jnc     .skip
        mov     eax,[rsp+4]
        add     eax,r14d
        imul    eax,GRID_W
        add     eax,[rsp]
        add     eax,r13d
        mov     ecx,[rsp+16]
        call    draw_square
.skip:
        inc     r13d
        cmp     r13d,[rsp+8]
        jb      .col
        add     r15,rbp
        inc     r14d
        cmp     r14d,[rsp+12]
        jb      .row
        add     rsp,24
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        ret
draw_square:
        push    rcx
        xor     edx,edx
        mov     ecx,GRID_W
        div     ecx
        imul    edx,[cell]
        imul    eax,[cell]
        mov     edi,[grid_x]
        lea     edi,[rdi+rdx+1]
        mov     esi,[grid_y]
        lea     esi,[rsi+rax+1]
        mov     edx,[cell]
        dec     edx
        mov     r8d,edx
        pop     rcx
        jmp     fill_box

menu_button:
        imul    edi,[cell]
        imul    esi,[cell]
        imul    edx,[cell]
        add     edi,[grid_x]
        add     esi,[grid_y]
        inc     edi
        inc     esi
        sub     edx,2
        mov     r8d,[cell]
        sub     r8d,2
        mov     eax,edx
        shr     eax,1
        add     eax,edi
        push    rax
        mov     eax,r8d
        shr     eax,1
        lea     eax,[rsi+rax-4]
        push    rax
        mov     ecx,[palette+C_BUTTON*4]
        call    fill_box
        mov     rcx,rbx
        pop     rsi
        pop     rdi
        mov     edx,[palette+C_BUTTON_TEXT*4]
        jmp     centered_at
top_label:
        mov     esi,[grid_y]
        sub     esi,13
        jmp     centered_label
bottom_label:
        imul    esi,[cell],GRID_H
        add     esi,[grid_y]
        add     esi,13
centered_label:
        mov     edi,[win_w]
        shr     edi,1
        mov     edx,[palette+C_NAV*4]
centered_at:
        mov     r8,rcx
        xor     eax,eax
.length:
        cmp     byte [r8+rax],0
        je      .place
        inc     eax
        jmp     .length
.place:
        imul    eax,[font_width]
        shr     eax,1
        sub     edi,eax
        jmp     game_text
; Both original system font sizes use least-significant-bit-first rows.
game_text:
        push    r12
        push    r13
        mov     r12,rcx
        mov     r13d,edx
        mov     r11d,[win_w]
        sub     r11d,edi
        cmp     dword [font_width],8
        jne     .origin
        sub     esi,3
.origin:
        imul    esi,CLIENT_W
        add     esi,edi
        lea     r9,[frame]
        lea     r9,[r9+rsi*4]
.glyph:
        movzx   eax,byte [r12]
        test    eax,eax
        jz      .end
        cmp     r11d,[font_width]
        jl      .end
        cmp     dword [font_width],8
        je      .large
        imul    eax,9
        lea     rsi,[small_font]
        mov     r8d,9
        jmp     .start
.large:
        cmp     eax,32
        jb      .fallback
        cmp     eax,126
        jbe     .printable
.fallback:
        mov     eax,'?'
.printable:
        sub     eax,32
        shl     eax,4
        lea     rsi,[video_font]
        mov     r8d,16
.start:
        add     rsi,rax
        xor     r10d,r10d
.row:
        movzx   eax,byte [rsi+r10]
        imul    edx,r10d,STRIDE
        lea     rdi,[r9+rdx]
        mov     ecx,[font_width]
.pixel:
        shr     eax,1
        jnc     .next
        mov     [rdi],r13d
.next:
        add     rdi,4
        loop    .pixel
        inc     r10d
        cmp     r10d,r8d
        jb      .row
        mov     eax,[font_width]
        sub     r11d,eax
        lea     r9,[r9+rax*4]
        inc     r12
        jmp     .glyph
.end:
        pop     r13
        pop     r12
        ret

draw_grid:
        mov     r15d,[decorations]
        cmp     r15d,1
        jb      .done
        cmp     r15d,11
        ja      .done
        cmp     r15d,4
        je      .points
        cmp     r15d,7
        je      .points
        cmp     r15d,8
        jae     .corners
        xor     r12d,r12d
.vertical:
        cmp     r15d,5
        jb      .vline
        test    r12d,r12d
        jz      .vline
        cmp     r12d,GRID_W
        jne     .vnext
.vline:
        mov     edi,r12d
        imul    edi,[cell]
        add     edi,[grid_x]
        mov     esi,[grid_y]
        mov     edx,1
        imul    r8d,[cell],GRID_H
        inc     r8d
        cmp     r15d,2
        jne     .vfill
        sub     esi,[edge]
        add     r8d,[edge]
        add     r8d,[edge]
.vfill:
        mov     ecx,[palette+C_GRID*4]
        call    fill_box
.vnext:
        inc     r12d
        cmp     r12d,GRID_W
        jbe     .vertical
        xor     r12d,r12d
.horizontal:
        cmp     r15d,5
        jb      .hline
        test    r12d,r12d
        jz      .hline
        cmp     r12d,GRID_H
        jne     .hnext
.hline:
        mov     esi,r12d
        imul    esi,[cell]
        add     esi,[grid_y]
        mov     edi,[grid_x]
        imul    edx,[cell],GRID_W
        inc     edx
        mov     r8d,1
        cmp     r15d,2
        jne     .hfill
        sub     edi,[edge]
        add     edx,[edge]
        add     edx,[edge]
.hfill:
        mov     ecx,[palette+C_GRID*4]
        call    fill_box
.hnext:
        inc     r12d
        cmp     r12d,GRID_H
        jbe     .horizontal
        cmp     r15d,3
        je      .corners
        cmp     r15d,6
        je      .corners
.done:
        ret
.points:
        xor     r12d,r12d
.py:
        xor     r13d,r13d
.px:
        cmp     r15d,4
        je      .point
        test    r13d,r13d
        jz      .point
        cmp     r13d,GRID_W
        je      .point
        test    r12d,r12d
        jz      .point
        cmp     r12d,GRID_H
        jne     .pn
.point:
        mov     edi,r13d
        imul    edi,[cell]
        add     edi,[grid_x]
        mov     esi,r12d
        imul    esi,[cell]
        add     esi,[grid_y]
        imul    esi,CLIENT_W
        add     edi,esi
        lea     rsi,[frame]
        mov     ecx,[palette+C_GRID*4]
        mov     [rsi+rdi*4],ecx
.pn:
        inc     r13d
        cmp     r13d,GRID_W
        jbe     .px
        inc     r12d
        cmp     r12d,GRID_H
        jbe     .py
        ret
.corners:
        xor     r12d,r12d
.corner:
        mov     r13d,[grid_x]
        mov     r14d,[grid_y]
        test    r12b,1
        jz      .cy
        imul    eax,[cell],GRID_W
        add     r13d,eax
.cy:
        test    r12b,2
        jz      .edges
        imul    eax,[cell],GRID_H
        add     r14d,eax
.edges:
        mov     edi,r13d
        mov     esi,r14d
        mov     edx,[edge]
        mov     r8d,1
        cmp     r15d,8
        jne     .extend
        mov     edx,2
        mov     r8d,2
        jmp     .ch
.extend:
        test    r12b,1
        setz    al
        cmp     r15d,9
        jne     .hx
        xor     al,1
.hx:
        test    al,al
        jz      .bothx
        sub     edi,edx
.bothx:
        cmp     r15d,11
        jne     .ch
        mov     edi,r13d
        sub     edi,edx
        shl     edx,1
.ch:
        mov     ecx,[palette+C_GRID*4]
        call    fill_box
        cmp     r15d,8
        je      .cn
        mov     edi,r13d
        mov     esi,r14d
        mov     r8d,[edge]
        mov     edx,1
        test    r12b,2
        setz    al
        cmp     r15d,9
        jne     .vy
        xor     al,1
.vy:
        test    al,al
        jz      .bothy
        sub     esi,r8d
.bothy:
        cmp     r15d,11
        jne     .cv
        mov     esi,r14d
        sub     esi,r8d
        shl     r8d,1
.cv:
        mov     ecx,[palette+C_GRID*4]
        call    fill_box
.cn:
        inc     r12d
        cmp     r12d,4
        jb      .corner
        ret
exit_label db "PRESS 'ESC' TO EXIT",0
start_label db "PRESS 'ENTER' TO START",0
pause_label db "PAUSE - 'SPACE'",0
resume_label db "RESUME - 'SPACE'",0
menu_label db "MENU - 'ESC'",0
play_button db 'PLAY',0
exit_button db 'EXIT',0
classic_button db 'CLASSIC mode',0
levels_button db 'LEVELS mode',0
inc_button db '+INC+',0
dec_button db '-DEC-',0
score_label db 'SCORE : ',0
best_label db 'HI-SCORE : ',0
champ_label db 'CHAMPION : ',0
level_label db 'LEVEL : ',0
live_label db ' live(s)'
record_label db 'You are the champion! Enter your name :',0
small_font file '../../kernel/desktop/assets/classic-font.raw':0,256*9

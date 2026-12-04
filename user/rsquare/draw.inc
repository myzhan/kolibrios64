paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0x008000
        lea     r14, [board]
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.cell:
        movzx   eax, byte [r14]
        inc     r14
        test    eax, eax
        jz      .next
        xor     ecx, ecx
        cmp     eax, 1
        je      .box
        mov     ecx, 0xff0000
        cmp     dword [locked], 0
        mov     edx, 0xa00000
        cmovne  ecx, edx
.box:
        lea     edi, [r13*8+8]
        lea     esi, [r12*8+4]
        mov     edx, 8
        mov     r8d, 8
        call    fill_box
.next:
        inc     r13d
        cmp     r13d, SIDE
        jb      .cell
        inc     r12d
        cmp     r12d, SIDE
        jb      .row
        mov     eax, [cross_pos]
        xor     edx, edx
        mov     ecx, SIDE
        div     ecx
        imul    eax, STRIDE*8
        lea     rdi, [frame+4*STRIDE+8*4]
        add     rdi, rax
        shl     edx, 5
        add     rdi, rdx
        lea     rsi, [rdi+7*4]
        mov     ecx, 8
.cross:
        mov     dword [rdi], 0xffffff
        mov     dword [rsi], 0xffffff
        add     rdi, STRIDE+4
        add     rsi, STRIDE-4
        loop    .cross
        mov     eax, [mode]
        cmp     eax, PLAY
        je      present_canvas
        cmp     eax, HELP
        je      .help
        canvas_box 13,348,384,20,0xf5deb3
        mov     eax, [mode]
        lea     rdx, [messages]
        mov     rsi, [rdx+rax*8]
        lea     r8, [frame+354*STRIDE+48*4]
        mov     ebx, 0x0000ff
        call    draw_text6
        jmp     .okay
.help:
        canvas_box 13,76,384,292,0xf5deb3
        lea     rsi, [description]
        lea     r12, [frame+86*STRIDE+20*4]
.line:
        mov     r8, r12
        mov     ebx, 0x0000ff
        call    draw_text6
        add     r12, 18*STRIDE
        cmp     byte [rsi], 0
        jne     .line
.okay:
        canvas_box 352,350,35,15,0xc0c000
        lea     r8, [frame+354*STRIDE+363*4]
        lea     rsi, [ok_text]
        mov     ebx, 0xff
        call    draw_text6
        jmp     present_canvas

messages dq next_msg,lost_msg,won_msg,pause_msg
next_msg db 'Well done! You are on the next level',0
lost_msg db 'Your red cells are vanished! Game over.',0
won_msg db "You've completed the game. Congratulations!",0
pause_msg db 'Game paused...',0
ok_text db 'OK',0
description:
        db "   The main goal of the game for your red square is to stay",0
        db "alive going through the evolving black cells. If you manage to",0
        db "catch the white cross, you will pass the level.",0
        db "   To catch the white cross, it must be covered by red cell",0
        db "during 2 generations.",0
        db "   If your red square is corrupted, you haven't lost yet. You",0
        db "may have a luck, and if your red cells is developing and the",0
        db "quantity of black cells is bigger than that of black cells,",0
        db "you'll pass the level.",0
        db "---",0
        db "John Horton Conway has created a great game. Almost every",0
        db "programmer begins his professional work from it. But the real",0
        db "possibilities of this game have not discovered yet.",0
        db "---",0
        db "Original game under Win32 by Vladimir Privalov, 2002",0
        db "Programmed in assembly by Willow, 2005",0
        db 0

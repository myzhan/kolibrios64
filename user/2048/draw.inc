paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xfaf8ef
        canvas_box BOARD_X,BOARD_Y,BOARD_SIDE,BOARD_SIDE,0xbbada0
        canvas_box 42,4,98,21,0xbbada0
        canvas_box 150,4,98,21,0xbbada0
        canvas_box 258,4,98,21,0xbbada0
        lea     rsi, [restart_label]
        mov     edi, 91
        call    top_label
        mov     eax, [best]
        lea     rdi, [digits]
        call    format_decimal
        lea     rsi, [digits]
        mov     edi, 199
        call    top_label
        mov     eax, [score]
        lea     rdi, [digits]
        call    format_decimal
        lea     rsi, [digits]
        mov     edi, 307
        call    top_label
        xor     r12d, r12d
.empty:
        mov     eax, r12d
        call    coordinates
        mov     edx, CELL
        mov     r8d, CELL
        mov     ecx, 0xcdc0b4
        call    fill_box
        inc     r12d
        cmp     r12d, 16
        jb      .empty
        xor     r12d, r12d
.tile:
        lea     rdx, [tiles]
        cmp     dword [slide], 0
        je      .static
        lea     rdx, [previous]
.static:
        mov     ebp, [rdx+r12*4]
        test    ebp, ebp
        jz      .next
        mov     eax, r12d
        call    coordinates
        mov     r14d, edi
        mov     r15d, esi
        mov     r13d, CELL
        cmp     dword [slide], 0
        je      .spawn
        lea     rax, [destinations]
        movzx   eax, byte [rax+r12]
        call    coordinates
        mov     eax, r14d
        call    advance_coordinate
        mov     r14d, eax
        mov     edi, esi
        mov     eax, r15d
        call    advance_coordinate
        mov     r15d, eax
        jmp     .draw
.spawn:
        cmp     [new_index], r12d
        je      .grow
        cmp     [first_spawn], r12d
        jne     .draw
.grow:
        mov     r13d, [spawn_size]
        mov     eax, CELL
        sub     eax, r13d
        shr     eax, 1
        add     r14d, eax
        add     r15d, eax
.draw:
        mov     edi, r14d
        mov     esi, r15d
        mov     edx, r13d
        mov     r8d, r13d
        bsf     eax, ebp
        cmp     eax, 11
        mov     ecx, 12
        cmova   eax, ecx
        lea     rcx, [colors]
        mov     ecx, [rcx+rax*4]
        call    fill_box
        mov     eax, ebp
        lea     rdi, [digits]
        call    format_decimal
        lea     rsi, [digits]
        sub     rdi, rsi
        dec     edi
        mov     ecx, 2
        imul    edx, edi, 12
        cmp     edx, r13d
        jbe     .scale
        dec     ecx
        shr     edx, 1
        cmp     edx, r13d
        ja      .next
.scale:
        mov     eax, r13d
        sub     eax, edx
        shr     eax, 1
        add     eax, r14d
        imul    edx, ecx, 9
        mov     edi, r13d
        sub     edi, edx
        shr     edi, 1
        add     edi, r15d
        imul    edi, CLIENT_W
        add     edi, eax
        lea     r8, [frame]
        lea     r8, [r8+rdi*4]
        mov     ebx, 0xf9f6f2
        cmp     ebp, 4
        mov     eax, 0x776e65
        cmovbe  ebx, eax
        cmp     ecx, 2
        je      .large
        call    draw_text6
        jmp     .next
.large:
        call    draw_large_digits
.next:
        inc     r12d
        cmp     r12d, 16
        jb      .tile
        cmp     byte [over], 0
        je      .status
        canvas_box 121,109,158,158,0xbbada0
        lea     rsi, [over_a]
        lea     r8, [frame+4*(131*CLIENT_W+134)]
        mov     ebx, 0xffffff
        call    draw_text6
        lea     rsi, [over_b]
        lea     r8, [frame+4*(149*CLIENT_W+161)]
        call    draw_text6
        lea     rsi, [over_c]
        lea     r8, [frame+4*(167*CLIENT_W+173)]
        call    draw_text6
.status:
        cmp     byte [save_failed], 0
        je      present_canvas
        canvas_text 65,352,0x776e65,save_error
        jmp     present_canvas

; EAX source index to client upper-left EDI/ESI.
coordinates:
        mov     edi, eax
        and     edi, 3
        imul    edi, STEP
        add     edi, BOARD_X+10
        shr     eax, 2
        imul    esi, eax, STEP
        add     esi, BOARD_Y+10
        ret

; Input EAX = start, EDI = target. Stop precisely at the target.
advance_coordinate:
        mov     edx, edi
        sub     edx, eax
        mov     ecx, [slide]
        test    edx, edx
        js      .minus
        cmp     edx, ecx
        cmovg   edx, ecx
        add     eax, edx
        ret
.minus:
        neg     ecx
        cmp     edx, ecx
        cmovl   edx, ecx
        add     eax, edx
        ret

top_label:
        xor     eax, eax
.len:
        cmp     byte [rsi+rax], 0
        je      .draw
        inc     eax
        jmp     .len
.draw:
        imul    eax, 3
        sub     edi, eax
        lea     r8, [frame+4*(10*CLIENT_W)]
        lea     r8, [r8+rdi*4]
        push    rsi
        push    r8
        add     r8, STRIDE+4
        xor     ebx, ebx
        call    draw_text6
        pop     r8
        pop     rsi
        mov     ebx, 0xfaf8ef
        jmp     draw_text6

; The original board paints each 6x9 digit at double size into its canvas.
draw_large_digits:
        lodsb
        test    al, al
        jz      .done
        movzx   eax, al
        imul    eax, 9
        lea     rdx, [font6]
        add     rdx, rax
        mov     rdi, r8
        mov     ecx, 9
.row:
        movzx   eax, byte [rdx]
        inc     rdx
        xor     r9d, r9d
.bit:
        bt      eax, r9d
        jnc     .next
        mov     [rdi+r9*8], ebx
        mov     [rdi+r9*8+4], ebx
        mov     [rdi+r9*8+STRIDE], ebx
        mov     [rdi+r9*8+STRIDE+4], ebx
.next:
        inc     r9d
        cmp     r9d, 6
        jb      .bit
        add     rdi, 2*STRIDE
        loop    .row
        add     r8, 48
        jmp     draw_large_digits
.done:
        ret
colors dd 0,0xeee4da,0xede0c8,0xf2b179,0xf59563,0xf67c5f,0xf65e3b,0xedcf72,0xedcc61,0xedc850,0xedc53f,0xedc22e,0x3c3a32
restart_label db 'Restart',0
over_a db 'It looks like there is',0
over_b db 'no more moves',0
over_c db 'available',0
save_error db 'Could not save /SYS/GAMES/2048.DAT',0

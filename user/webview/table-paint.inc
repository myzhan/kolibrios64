; Clip each side against the viewport without adding an artificial border
; where the top or bottom of the table has scrolled out of view.
paint_table_boxes:
        mov     r15,[table_boxes]
        mov     r14d,[table_box_count]
.loop:
        test    r14d,r14d
        jz      .done
        mov     r8d,[r15+tb_top]
        sub     r8d,[scroll_y]
        add     r8d,TOP_Y
        cmp     r8d,BOTTOM_Y
        jge     .next
        mov     r9d,[r15+tb_bottom]
        sub     r9d,[scroll_y]
        add     r9d,TOP_Y
        cmp     r9d,TOP_Y
        jle     .next
        mov     ebx,[r15+tb_left]
        cmp     ebx,CLIENT_W
        jae     .next
        mov     r10d,[r15+tb_right]
        mov     edx,CLIENT_W
        cmp     r10d,edx
        cmova   r10d,edx
        cmp     r10d,ebx
        jbe     .next
        mov     r11d,[r15+tb_border]
        test    r11d,r11d
        jnz     .start
        cmp     dword [r15+tb_color],-1
        je      .image
.start:
        mov     esi,TOP_Y
        cmp     esi,r8d
        cmovl   esi,r8d
.row:
        cmp     esi,r9d
        jge     .image
        cmp     esi,BOTTOM_Y
        jge     .image
        imul    edi,esi,CLIENT_W
        add     edi,ebx
        lea     rcx,[frame]
        lea     rdi,[rcx+rdi*4]
        mov     ecx,r10d
        sub     ecx,ebx
        mov     eax,[r15+tb_ink]
        movzx   r11d,byte [r15+tb_border]
        mov     edx,esi
        sub     edx,r8d
        cmp     edx,r11d
        jb      .fill
        mov     eax,[r15+tb_ink+8]
        movzx   r11d,byte [r15+tb_border+2]
        mov     edx,r9d
        sub     edx,esi
        cmp     edx,r11d
        jbe     .fill
        mov     eax,[r15+tb_ink+12]
        movzx   r11d,byte [r15+tb_border+3]
        cmp     ecx,r11d
        jbe     .fill
        mov     ecx,r11d
        rep     stosd
        mov     edx,[r15+tb_right]
        movzx   ecx,byte [r15+tb_border+1]
        sub     edx,ecx
        cmp     edx,r10d
        cmova   edx,r10d
        mov     ecx,edx
        sub     ecx,ebx
        sub     ecx,r11d
        jle     .right
        mov     eax,[r15+tb_color]
        cmp     eax,-1
        je      .transparent
        rep     stosd
        jmp     .right
.transparent:
        lea     rdi,[rdi+rcx*4]
.right:
        mov     ecx,r10d
        sub     ecx,edx
        mov     eax,[r15+tb_ink+4]
.fill:
        rep     stosd
        inc     esi
        jmp     .row
.image:
        call    background_paint
.next:
        add     r15,TB_BYTES
        dec     r14d
        jmp     .loop
.done:
        ret

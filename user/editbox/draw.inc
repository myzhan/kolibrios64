paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xaabbcc
        lea     rbx,[editboxes]
.box:
        ; Scroll just enough to keep the caret visible. After a deletion
        ; fill the unused right edge from the left of the text.
        mov     eax,[rbx+ed_size]
        sub     eax,[rbx+ed_visible]
        xor     edx,edx
        test    eax,eax
        cmovs   eax,edx
        cmp     eax,[rbx+ed_offset]
        cmova   eax,[rbx+ed_offset]
        cmp     eax,[rbx+ed_pos]
        cmova   eax,[rbx+ed_pos]
        mov     edx,[rbx+ed_pos]
        sub     edx,[rbx+ed_visible]
        cmp     eax,edx
        cmovl   eax,edx
        mov     [rbx+ed_offset],eax
        mov     r12d,[rbx+ed_left]
        mov     r13d,[rbx+ed_top]
        mov     edx,[rbx+ed_width]
        inc     edx
        mov     ecx,[rbx+ed_blur_border_color]
        cmp     rbx,[active]
        cmove   ecx,[rbx+ed_focus_border_color]
        mov     edi,r12d
        mov     esi,r13d
        mov     r8d,ed_height+1
        call    fill_box
        inc     r12d
        inc     r13d
        mov     edx,[rbx+ed_width]
        dec     edx
        mov     edi,r12d
        mov     esi,r13d
        mov     ecx,[rbx+ed_color]
        mov     r8d,ed_height-1
        call    fill_box
        mov     r14d,[rbx+ed_offset]
        mov     r15d,[rbx+ed_visible]
        add     r15d,r14d
        cmp     r15d,[rbx+ed_size]
        cmova   r15d,[rbx+ed_size]
        call    selection
        mov     ebp,r8d
        mov     r10d,edx
.loop:
        cmp     r14d,r15d
        jae     .cursor
        cmp     rbx,[active]
        jne     .glyph
        cmp     r14d,ebp
        jb      .glyph
        cmp     r14d,r10d
        jae     .glyph
        canvas_box r12d,r13d,6,ed_height-1,[rbx+shift_color]
.glyph:
        mov     rax,[rbx+ed_text]
        movzx   eax,byte [rax+r14]
        imul    eax,9
        lea     rsi,[font6]
        add     rsi,rax
        imul    eax,r13d,STRIDE
        lea     rdi,[frame+3*STRIDE+4]
        add     rdi,rax
        lea     rdi,[rdi+r12*4]
        mov     edx,[rbx+ed_text_color]
        mov     ecx,9
.line:
        lodsb
        xor     r8d,r8d
.pixel:
        shr     al,1
        jnc     .skip
        mov     [rdi+r8*4],edx
.skip:
        inc     r8d
        cmp     r8d,5
        jb      .pixel
        add     rdi,STRIDE
        loop    .line
        inc     r14d
        add     r12d,6
        jmp     .loop
.cursor:
        cmp     rbx,[active]
        jne     .next
        mov     edi,[rbx+ed_pos]
        sub     edi,[rbx+ed_offset]
        imul    edi,6
        add     edi,[rbx+ed_left]
        inc     edi
        lea     esi,[r13+1]
        mov     edx,1
        mov     r8d,ed_height-3
        mov     ecx,[rbx+ed_text_color]
        call    fill_box
.next:
        add     rbx,ed_stride
        lea     rax,[editboxes_end]
        cmp     rbx,rax
        jb      .box
        jmp     present_canvas

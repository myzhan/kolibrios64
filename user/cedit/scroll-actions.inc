; ScrollDocument consumes native client samples and publishes thumb
; offsets and arrow states. The button timer runs only during capture.
assert t_detached = 59 & t_widest = 60
assert EDIT_TOP = 83 & EDIT_BOTTOM-1 = 544 & CLIENT_W-16 = 640
assert scroll_h = scroll_axis+32 & scroll_v = scroll_axis+36
assert scroll_hbtn = scroll_axis+40 & scroll_vbtn = scroll_axis+44
scroll_document:
        mov     rdi,[active]
        lea     rdx,[scroll_axis]
        mov     r9d,[mods]
        document_call cedit_scroll
        ret
scroll_press:
        mov     ecx,[tab_xy]
        mov     r8,[tab_tick]
        mov     esi,3
        jmp     scroll_document

; Native canvas adapter for Scroll._draw. The track geometry matches
; Scroll.MouseDown, including the shared boundary with the end buttons.
paint_scrollbars:
        canvas_box 0,544,640,16,0xd8d8d8
        canvas_box 640,83,16,461,0xd8d8d8
        mov     edi,0
        mov     esi,544
        mov     edx,[scroll_hbtn]
        cmp     edx,-1
        sete    al
        call    .button
        mov     edi,624
        mov     esi,544
        cmp     dword [scroll_hbtn],1
        sete    al
        call    .button
        mov     edi,640
        mov     esi,83
        cmp     dword [scroll_vbtn],-1
        sete    al
        call    .button
        mov     edi,640
        mov     esi,528
        cmp     dword [scroll_vbtn],1
        sete    al
        call    .button

        mov     r12d,[scroll_h]
        add     r12d,15
        mov     edi,r12d
        mov     esi,544
        mov     edx,25
        mov     r8d,16
        mov     ecx,0x909090
        call    fill_box
        mov     r13d,[scroll_v]
        add     r13d,98
        mov     edi,640
        mov     esi,r13d
        mov     edx,16
        mov     r8d,25
        mov     ecx,0x909090
        call    fill_box
        mov     ebx,9
.grip:
        lea     edi,[r12+rbx]
        mov     esi,548
        mov     edx,1
        mov     r8d,8
        mov     ecx,0x303030
        call    fill_box
        mov     edi,644
        lea     esi,[r13+rbx]
        mov     edx,8
        mov     r8d,1
        mov     ecx,0x303030
        call    fill_box
        add     ebx,3
        cmp     ebx,15
        jbe     .grip
        mov     ebx,0
.arrows:
        mov     edi,648
        sub     edi,ebx
        lea     esi,[rbx+89]
        call    .horizontal
        mov     edi,648
        sub     edi,ebx
        mov     esi,538
        sub     esi,ebx
        call    .horizontal
        lea     edi,[rbx+6]
        mov     esi,552
        sub     esi,ebx
        call    .vertical
        mov     edi,634
        sub     edi,ebx
        mov     esi,552
        sub     esi,ebx
        call    .vertical
        inc     ebx
        cmp     ebx,4
        jb      .arrows
        ret
.horizontal:
        lea     edx,[rbx*2+1]
        mov     r8d,1
        mov     ecx,0x282828
        jmp     fill_box
.vertical:
        mov     edx,1
        lea     r8d,[rbx*2+1]
        mov     ecx,0x282828
        jmp     fill_box
.button:
        mov     ecx,0xbebebe
        test    al,al
        jz      .box
        mov     ecx,0x919bc8
.box:
        mov     edx,16
        mov     r8d,16
        jmp     fill_box

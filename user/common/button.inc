; Cache the global style once per frame. Callers supply a writable button_style.
read_button_style:
        mov     edi,SYSTEM_GET_BUTTON_STYLE
        mov     eax,SYS_SYSTEM
        syscall
        mov     [button_style],eax
        ret

; As in canvas_box, dimensions are pixel counts, not inclusive deltas.
macro canvas_button x,y,w,h,ink
        mov     ecx,ink
        mov     edi,x
        mov     esi,y
        imul    esi,STRIDE
        lea     r9,[frame]
        add     r9,rsi
        lea     rdi,[r9+rdi*4]
        mov     edx,w
        mov     r8d,h
        call    draw_button
end macro

; Port of gui/button.inc. Minimum size 4x5, rectangle inside the canvas.
draw_button:
        push    rbx
        push    rbp
        mov     r9,rdi
        mov     ebp,ecx
        and     ebp,0xffffff
        mov     r11d,ebp
        xor     r10d,r10d
        cmp     dword [button_style],1
        jne     .edges
        lea     ecx,[r8-3]
        cmp     ecx,64
        ja      .edges
        mov     eax,ebp
        shl     eax,8
        mov     ebx,3
.channel:
        rol     eax,8
        shl     al,1
        jnc     .limit
        neg     al
        jnz     .limit
        mov     al,64
.limit:
        cmp     al,64
        jbe     .divide
        mov     al,64
.divide:
        div     cl
        shl     ax,8
        dec     ebx
        jnz     .channel
        shr     eax,8
        mov     r10d,eax
        dec     ecx
        shr     ecx,1
        imul    eax,ecx
        add     r11d,eax
.edges:
        mov     eax,r11d
        shr     eax,1
        and     eax,0x7f7f7f
        call    .line
        or      eax,0x808080
        call    .line
        mov     eax,r11d
        lea     ebx,[r8-4]
.body:
        call    .line
        sub     eax,r10d
        dec     ebx
        jnz     .body
        shr     eax,2
        and     eax,0x3f3f3f
        mov     ebx,eax
        lea     eax,[rbx+rbx*2]
        call    .line
        sub     eax,ebx
        call    .line
        shr     ebp,1
        and     ebp,0x7f7f7f
        mov     eax,ebp
        or      eax,0x808080
        mov     ebx,ebp
        shr     ebx,1
        and     ebx,0x7f7f7f
        add     ebx,ebp
        lea     rdi,[r9+STRIDE]
        sub     r8d,2
        mov     ecx,r8d
.side:
        mov     [rdi],ebp
        mov     [rdi+rdx*4-4],ebp
        cmp     dword [button_style],0
        jne     .next
        cmp     ecx,1
        je      .next
        mov     [rdi+4],eax
        cmp     ecx,r8d
        je      .next
        mov     [rdi+rdx*4-8],ebx
.next:
        add     rdi,STRIDE
        loop    .side
        pop     rbp
        pop     rbx
        ret
.line:
        add     rdi,4
        lea     ecx,[rdx-2]
        rep     stosd
        lea     rdi,[rdi+STRIDE+4]
        mov     ecx,edx
        shl     ecx,2
        sub     rdi,rcx
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xf0f0f0
        mov     r12d, [n_tokens]
        mov     r13, [tokens]
        ; Baselines are ordered. Skip lines above the viewport without a
        ; linear walk on long documents. Allow tall glyphs at its top.
        xor     ebx, ebx
        mov     ecx, r12d
        mov     edi, [scroll]
        sub     edi, 256
.search:
        cmp     ebx, ecx
        jae     .found
        lea     eax, [rbx+rcx]
        shr     eax, 1
        mov     edx, eax
        shl     edx, 4
        cmp     [r13+rdx+12], edi
        jl      .below
        mov     ecx, eax
        jmp     .search
.below:
        lea     ebx, [rax+1]
        jmp     .search
.found:
        sub     r12d, ebx
        shl     ebx, 4
        add     r13, rbx
.glyph:
        test    r12d, r12d
        jz      .controls
        mov     eax, [r13+12]
        sub     eax, [scroll]
        add     eax, DOC_TOP
        cmp     eax, CLIENT_H+256
        jg      .controls
        mov     [glyph_y], eax
        movzx   eax, word [r13+10]
        mov     [glyph_x], eax
        movzx   eax, byte [r13]
        cmp     eax, 32
        jb      .next
        call    metrics
        movzx   eax, byte [r13+1]
        mov     [glyph_flags], eax
        movzx   eax, byte [r13+2]
        lea     rdx, [colors]
        mov     eax, [rdx+rax*4]
        cmp     byte [colorless], 0
        mov     ecx, 0x303030
        cmovne  eax, ecx
        mov     [ink], eax
        call    bgi_glyph
.next:
        add     r13, TOKEN_SIZE
        dec     r12d
        jmp     .glyph
.controls:
        cmp     dword [doc_height], CLIENT_H-DOC_TOP-5
        jbe     .bar
        canvas_box DOC_RIGHT+3,19,15,CLIENT_H-19,0xe1e1df
        mov     eax, [scroll]
        imul    rax, CLIENT_H-20
        xor     edx, edx
        mov     ecx, [doc_height]
        div     rcx
        lea     esi, [rax+19]
        mov     eax, (CLIENT_H-DOC_TOP-5)*(CLIENT_H-20)
        xor     edx, edx
        div     ecx
        mov     r8d, 5
        cmp     eax, r8d
        cmova   r8d, eax
        mov     eax, CLIENT_H
        sub     eax, r8d
        cmp     esi, eax
        cmova   esi, eax
        mov     edi, DOC_RIGHT+4
        mov     edx, 13
        mov     ecx, 0xa8abae
        call    fill_box
.bar:
        canvas_box 0,0,CLIENT_W,18,0xe9e9e2
        canvas_box 0,18,CLIENT_W,1,0x8b8b89
        lea     rbx, [bar_labels]
        xor     r12d, r12d
.label:
        imul    eax, r12d, 41
        add     eax, 7
        lea     r8, [frame+6*STRIDE]
        lea     r8, [r8+rax*4]
        mov     rsi, [rbx+r12*8]
        push    rbx
        xor     ebx, ebx
        call    draw_text6
        pop     rbx
        inc     r12d
        cmp     r12d, 3
        jb      .label
        mov     rcx, [message]
        test    rcx, rcx
        jz      .overlay
        mov     edi, 15
        mov     esi, DOC_TOP+8
        mov     edx, 0x303030
        call    draw_text
.overlay:
        cmp     byte [editing], 0
        je      .menu
        canvas_box 10,28,578,44,0xdededd
        canvas_text 16,30,0x222222,prompt
        canvas_box 16,49,565,19,0xffffff
        mov     eax, [path_len]
        xor     ecx, ecx
        sub     eax, 68
        cmovs   eax, ecx
        lea     rcx, [input_path]
        add     rcx, rax
        mov     edi, 20
        mov     esi, 50
        mov     edx, 0x222222
        call    draw_text
        jmp     present_canvas
.menu:
        movzx   eax, byte [menu]
        test    eax, eax
        jz      present_canvas
        dec     eax
        lea     rdx, [menu_counts]
        movzx   r14d, byte [rdx+rax]
        lea     rdx, [menu_labels]
        mov     r13, [rdx+rax*8]
        imul    r15d, eax, 41
        xor     r12d, r12d
.item:
        mov     edi, r15d
        imul    esi, r12d, 16
        add     esi, 19
        mov     edx, 82
        mov     r8d, 16
        mov     ecx, 0xeeeeee
        call    fill_box
        imul    eax, r12d, 16
        add     eax, 22
        imul    eax, CLIENT_W
        add     eax, r15d
        lea     r8, [frame+4*4]
        lea     r8, [r8+rax*4]
        mov     rsi, [r13+r12*8]
        xor     ebx, ebx
        call    draw_text6
        inc     r12d
        cmp     r12d, r14d
        jb      .item
        jmp     present_canvas

bgi_glyph:
        movzx   ecx, byte [r13]
        sub     ecx, BGI_FIRST
        cmp     ecx, BGI_COUNT
        mov     eax, '?'-BGI_FIRST
        cmovae  ecx, eax
        lea     rdx, [bgi_offsets]
        movzx   eax, word [rdx+rcx*2]
        lea     rsi, [bgi_strokes]
        add     rax, rsi
        mov     [stroke_ptr], rax
        inc     ecx
        lea     rax, [bgi_end]
        cmp     ecx, BGI_COUNT
        je      .bound
        movzx   eax, word [rdx+rcx*2]
        add     rax, rsi
.bound:
        mov     [stroke_end], rax
        mov     eax, [glyph_x]
        mov     [previous_x], eax
        mov     eax, [glyph_y]
        mov     [previous_y], eax
.stroke:
        mov     rsi, [stroke_ptr]
        cmp     rsi, [stroke_end]
        jae     .underline
        movzx   ebx, word [rsi]
        add     qword [stroke_ptr], 2
        test    ebx, 0x8080
        jz      .underline
        mov     eax, ebx
        shl     eax, 25
        sar     eax, 25
        mov     edx, ebx
        shl     edx, 17
        sar     edx, 25
        test    byte [glyph_flags], 2
        jz      .scale
        mov     ecx, edx
        sar     ecx, 2
        add     eax, ecx
.scale:
        imul    eax, [glyph_scale]
        imul    edx, [glyph_scale]
        add     eax, 128
        add     edx, 128
        sar     eax, 8
        sar     edx, 8
        add     eax, [glyph_x]
        neg     edx
        add     edx, [glyph_y]
        and     ebx, 0x8080
        cmp     ebx, 0x8080
        jne     .pen
        push    rax
        push    rdx
        mov     edi, [previous_x]
        mov     esi, [previous_y]
        call    stroke_line
        pop     rdx
        pop     rax
.pen:
        mov     [previous_x], eax
        mov     [previous_y], edx
        jmp     .stroke
.underline:
        test    byte [glyph_flags], 4
        jz      .done
        call    metrics
        mov     edi, [glyph_x]
        add     eax, edi
        mov     esi, [glyph_y]
        inc     esi
        mov     edx, esi
        jmp     stroke_line
.done:
        ret

; Bresenham inclusive segment EDI,ESI -> EAX,EDX, clipped to the document.
stroke_line:
        mov     r8d, eax
        mov     r9d, edx
        sub     eax, edi
        mov     r10d, 1
        jns     .dx
        neg     eax
        neg     r10d
.dx:
        sub     edx, esi
        mov     r11d, 1
        jns     .dy
        neg     edx
        neg     r11d
.dy:
        neg     edx
        lea     ecx, [rax+rdx]
.pixel:
        cmp     edi, DOC_RIGHT
        jae     .next
        cmp     esi, DOC_TOP
        jl      .next
        cmp     esi, CLIENT_H
        jae     .next
        imul    ebx, esi, CLIENT_W
        add     ebx, edi
        push    rax
        push    rdx
        lea     rax, [frame]
        mov     edx, [ink]
        mov     [rax+rbx*4], edx
        test    byte [glyph_flags], 1
        jz      .written
        mov     [rax+rbx*4+4], edx
.written:
        pop     rdx
        pop     rax
.next:
        cmp     edi, r8d
        jne     .step
        cmp     esi, r9d
        je      .done
.step:
        lea     ebx, [rcx+rcx]
        cmp     ebx, edx
        jl      .only_y
        add     ecx, edx
        add     edi, r10d
.only_y:
        cmp     ebx, eax
        jg      .pixel
        add     ecx, eax
        add     esi, r11d
        jmp     .pixel
.done:
        ret

bar_labels dq m_file,m_view,m_help
menu_labels dq file_labels,view_labels,help_labels
file_labels dq m_open,m_exit
view_labels dq m_plus,m_minus,m_more,m_less,m_align,m_color
help_labels dq m_home
m_file db 'File',0
m_view db 'View',0
m_help db 'Help',0
m_open db 'Open',0
m_exit db 'Exit',0
m_plus db 'Zoom +',0
m_minus db 'Zoom -',0
m_more db ' > >',0
m_less db ' << ',0
m_align db 'Align',0
m_color db 'Color',0
m_home db 'Home',0
prompt db 'Open RTF file',0

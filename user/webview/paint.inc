paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        canvas_box 0,43,CLIENT_W,1,0xa7a7a7
        canvas_box 0,44,CLIENT_W,1,0x888888
        mov     edi, 12
        mov     esi, 12
        mov     eax, 30
        call    draw_icon
        mov     edi, 46
        mov     esi, 12
        mov     eax, 31
        call    draw_icon
        mov     edi, 82
        mov     esi, 12
        mov     eax, 66
        mov     ecx, [phase]
        sub     ecx, RESOLVE
        cmp     ecx, RECEIVING-RESOLVE
        ja      .refresh
        inc     eax
.refresh:
        call    draw_icon
        canvas_box 119,10,CLIENT_W-208,25,0x94aece
        canvas_box 120,11,CLIENT_W-210,23,0xffffff
        mov     eax, [cursor]
        mov     ecx, [first_col]
        cmp     eax, ecx
        cmovb   ecx, eax
        lea     edx, [rcx+65]
        cmp     edx, eax
        jae     .address
        lea     ecx, [rax-65]
.address:
        mov     [first_col], ecx
        lea     rsi, [address]
        add     rsi, rcx
        lea     rdi, [address_view]
        mov     ecx, 66
        call    copy_bounded_text
        canvas_text 123,14,0,address_view
        cmp     byte [editing], 1
        jne     .buttons
        mov     edi, [cursor]
        sub     edi, [first_col]
        lea     edi, [rdi*8+123]
        mov     esi, 13
        mov     edx, 1
        mov     r8d, 18
        mov     ecx, 0x266dd3
        call    fill_box
.buttons:
        mov     edi, CLIENT_W-73
        mov     esi, 12
        mov     eax, 33
        call    draw_icon
        canvas_box CLIENT_W-34,16,17,2,0x444444
        canvas_box CLIENT_W-34,21,17,2,0x444444
        canvas_box CLIENT_W-34,26,17,2,0x444444
        xor     r12d, r12d
.tab:
        cmp     r12d, [tab_total]
        jae     .new
        imul    edi, r12d, 158
        mov     esi, 45
        mov     edx, 157
        mov     r8d, 20
        mov     ecx, 0xcacaca
        cmp     r12d, [tab_index]
        jne     .tab_box
        mov     ecx, 0xffffff
.tab_box:
        call    fill_box
        imul    eax, r12d, TAB_BYTES
        lea     rsi, [tab_store+tab_title]
        add     rsi, rax
        lea     rdi, [menu_title]
        mov     ecx, 15
        call    copy_bounded_text
        imul    edi, r12d, 158
        add     edi, 7
        mov     esi, 47
        xor     edx, edx
        lea     rcx, [menu_title]
        call    draw_text
        imul    edi, r12d, 158
        add     edi, 139
        mov     esi, 47
        mov     edx, 0x555555
        lea     rcx, [tab_x]
        call    draw_text
        inc     r12d
        jmp     .tab
.new:
        imul    edi, r12d, 158
        add     edi, 8
        mov     esi, 47
        xor     edx, edx
        lea     rcx, [plus]
        call    draw_text
        mov     edi, 0
        mov     esi, TOP_Y
        mov     edx, RIGHT_X
        mov     r8d, VIEW_HEIGHT
        mov     ecx, [paper_color]
        call    fill_box
        call    paint_images
        mov     r15, [records]
        mov     r14d, [total_glyphs]
.glyph:
        test    r14d, r14d
        jz      .scroll
        mov     esi, [r15+4]
        sub     esi, [scroll_y]
        add     esi, TOP_Y
        cmp     esi, BOTTOM_Y
        jge     .advance
        cmp     esi, TOP_Y-32
        jle     .advance
        call    draw_record
.advance:
        add     r15, RECORD_SIZE
        dec     r14d
        jmp     .glyph
.scroll:
        canvas_box RIGHT_X,TOP_Y,16,VIEW_HEIGHT,0xeeeeee
        mov     eax, VIEW_HEIGHT
        mov     esi, TOP_Y
        mov     ecx, [page_height]
        cmp     ecx, eax
        jbe     .thumb
        imul    eax, VIEW_HEIGHT
        xor     edx, edx
        div     ecx
        cmp     eax, 15
        mov     edx, 15
        cmovb   eax, edx
        push    rax
        mov     edx, VIEW_HEIGHT
        sub     edx, eax
        mov     eax, [scroll_y]
        imul    eax, edx
        xor     edx, edx
        sub     ecx, VIEW_HEIGHT
        div     ecx
        add     esi, eax
        pop     rax
.thumb:
        mov     r8d, eax
        mov     edi, RIGHT_X+2
        mov     edx, 12
        mov     ecx, 0xb5b5b5
        call    fill_box
        canvas_box 0,BOTTOM_Y,CLIENT_W,1,0x888888
        mov     rcx, [message]
        cmp     byte [editing], 2
        jne     .link
        lea     rcx, [find_text]
        jmp     .status
.link:
        mov     eax, [focus_link]
        test    eax, eax
        jz      .status
        dec     eax
        lea     rdi, [links]
        mov     esi, [rdi+rax*8]
        add     rsi, [raw]
        mov     ecx, [rdi+rax*8+4]
        cmp     ecx, 70
        mov     eax, 70
        cmova   ecx, eax
        lea     rdi, [address_view]
        rep movsb
        mov     byte [rdi], 0
        lea     rcx, [address_view]
.status:
        test    rcx, rcx
        jz      .encoding
        mov     edi, 6
        mov     esi, BOTTOM_Y+1
        mov     edx, 0x404040
        call    draw_text
.encoding:
        canvas_text CLIENT_W-51,BOTTOM_Y+1,0x404040,encoding_text
        cmp     byte [popup], 0
        je      .present
        canvas_box CLIENT_W-181,36,174,96,0x555555
        canvas_box CLIENT_W-180,37,172,94,0xf2f2f2
        canvas_text CLIENT_W-172,41,0,menu_open
        canvas_text CLIENT_W-172,63,0,menu_home
        canvas_text CLIENT_W-172,85,0,menu_find
        canvas_text CLIENT_W-172,107,0,menu_new
.present:
        jmp     present_canvas

; R15 = record, ESI = client-space y. Clip each raster row at page bounds.
draw_record:
        mov     r12d, esi
        movzx   eax, word [r15+2]
        cmp     eax, 0xf000
        jb      .font
        cmp     eax, 0xf04b
        jae     .font
        sub     eax, 0xf000
        movzx   edi, word [r15]
        jmp     draw_icon_clipped
.font:
        mov     r13d, 1
        mov     ebp, 8
        mov     ebx, 16
        test    byte [r15+16], STYLE_BIG
        jnz     .big
        test    byte [r15+16], STYLE_MEDIUM
        jz      .large_font
        mov     ebp, 6
        mov     ebx, 9
        mov     r13d, 2
        cmp     eax, 127
        ja      .large_font
        imul    eax, 9
        lea     rsi, [small_font]
        add     rsi, rax
        jmp     .rows
.big:
        mov     r13d, 2
.large_font:
        cmp     eax, 160
        jne     .bullet
        mov     eax, 32
.bullet:
        cmp     eax, 0x2022
        jne     .dash
        mov     eax, 0x2022
        lea     rsi, [bullet_font]
        jmp     .rows
.dash:
        cmp     eax, 0x2013
        je      .hyphen
        cmp     eax, 0x2014
        jne     .unicode
.hyphen:
        mov     eax, '-'
.unicode:
        cmp     eax, (large_font_end-large_font)/16
        jb      .valid
        mov     eax, '?'
.valid:
        shl     eax, 4
        lea     rsi, [large_font]
        add     rsi, rax
.rows:
        mov     [paint_bitmap], rsi
        imul    ebx, r13d
        imul    ebp, r13d
        xor     r11d, r11d
.row:
        lea     edx, [r12+r11]
        cmp     edx, TOP_Y
        jl      .next
        cmp     edx, BOTTOM_Y
        jge     .done
        imul    edx, CLIENT_W
        movzx   edi, word [r15]
        add     edi, edx
        lea     rsi, [frame]
        lea     rdi, [rsi+rdi*4]
        mov     eax, r11d
        cmp     r13d, 2
        jne     .index
        shr     eax, 1
.index:
        mov     rsi, [paint_bitmap]
        movzx   r10d, byte [rsi+rax]
        test    byte [r15+16], STYLE_BOLD
        jz      .italic
        lea     eax, [r10+r10]
        or      r10d, eax
.italic:
        test    byte [r15+16], STYLE_ITALIC
        jz      .underline
        mov     eax, ebx
        sub     eax, r11d
        shr     eax, 3
        mov     ecx, eax
        shl     r10d, cl
.underline:
        lea     eax, [rbx-2]
        cmp     eax, r11d
        jne     .colors
        test    byte [r15+16], STYLE_UNDERLINE
        jz      .colors
        mov     r10d, -1
.colors:
        mov     r9d, [r15+8]
        mov     r8d, [r15+12]
        movzx   edx, word [r15+18]
        test    edx, edx
        jz      .pixels
        cmp     edx, [focus_link]
        jne     .pixels
        mov     r8d, 0xffefaa
.pixels:
        xor     ecx, ecx
.pixel:
        mov     edx, ecx
        cmp     r13d, 2
        jne     .bit
        shr     edx, 1
.bit:
        bt      r10d, edx
        jc      .ink
        cmp     r8d, -1
        je      .skip
        mov     [rdi+rcx*4], r8d
        jmp     .skip
.ink:
        mov     [rdi+rcx*4], r9d
.skip:
        inc     ecx
        cmp     ecx, ebp
        jb      .pixel
.next:
        inc     r11d
        cmp     r11d, ebx
        jb      .row
.done:
        ret

draw_icon:
        xor     r10d, r10d
        mov     r11d, CLIENT_H
        jmp     icon_pixels
draw_icon_clipped:
        mov     r10d, TOP_Y
        mov     r11d, BOTTOM_Y
icon_pixels:
        cmp     byte [has_icons], 0
        je      .done
        imul    eax, 18*18*4
        mov     r8, [icons]
        add     r8, rax
        mov     r9d, 18
.row:
        cmp     esi, r10d
        jl      .skip
        cmp     esi, r11d
        jge     .done
        imul    eax, esi, CLIENT_W
        add     eax, edi
        lea     rcx, [frame]
        lea     rcx, [rcx+rax*4]
        xor     edx, edx
.pixel:
        mov     eax, [r8+rdx*4]
        and     eax, 0xffffff
        cmp     eax, 0xffffff
        je      .clear
        mov     [rcx+rdx*4], eax
.clear:
        inc     edx
        cmp     edx,18
        jb      .pixel
.skip:
        add     r8, 18*4
        inc     esi
        dec     r9d
        jnz     .row
.done:
        ret
small_font file '../../kernel/desktop/assets/classic-font.raw':0,256*9
large_font file '../charsets/fonts/Unicode-8x16.raw'
large_font_end:
bullet_font db 0,0,0,0,0,0x18,0x3c,0x3c,0x18,0,0,0,0,0,0,0
tab_x db 'x',0
plus db '+',0
encoding_text db 'UTF-8',0
menu_open db 'Open file    Ctrl+O',0
menu_home db 'Home',0
menu_find db 'Find         Ctrl+F',0
menu_new db 'New tab      Ctrl+T',0

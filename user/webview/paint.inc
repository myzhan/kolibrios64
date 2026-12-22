include 'progress.inc'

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
        ; The editor stores byte indices. Count displayed cells backwards
        ; from the caret to keep scrolling aligned to whole UTF-8 glyphs.
        lea     rdi,[address]
        mov     ecx,[cursor]
        mov     edx,65
        xor     r8d,r8d
        call    field_window
        mov     [address_column],edx
        mov     [first_col],ecx
        lea     rsi,[rdi+rcx]
        mov     ecx,66
        call    copy_address_cells
        canvas_text 123,14,0,address_view
        cmp     byte [editing],1
        jne     .buttons
        cmp     byte [select_all],0
        je      .caret
        call    paint_box_selection
        jmp     .buttons
.caret:
        mov     edi, [address_column]
        lea     edi, [rdi*8+123]
        mov     esi, 13
        mov     edx, 1
        mov     r8d, 18
        mov     ecx, 0x266dd3
        call    fill_box
.buttons:
        call    paint_load_progress
        mov     edi, CLIENT_W-73
        mov     esi, 12
        mov     eax, 33
        call    draw_icon
        canvas_box CLIENT_W-34,16,17,2,0x444444
        canvas_box CLIENT_W-34,21,17,2,0x444444
        canvas_box CLIENT_W-34,26,17,2,0x444444
        call    measure_tabs
        xor     r12d, r12d
.tab:
        cmp     r12d, [tab_total]
        jae     .new
        mov     edi,[tab_width]
        imul    edi,r12d
        mov     esi,TAB_Y
        mov     edx,[tab_width]
        dec     edx
        mov     r8d, 20
        mov     ecx, 0xcacaca
        cmp     r12d, [tab_index]
        jne     .tab_box
        mov     ecx, 0xffffff
.tab_box:
        call    fill_box
        imul    eax, r12d, TAB_BYTES
        mov     rcx, [tab_store]
        add     rcx, tab_title
        add     rcx,rax
        mov     rsi,rcx
        mov     ecx,[tab_width]
        sub     ecx,TAB_CLOSE_SIZE
        shr     ecx,3
        sub     ecx,2
        mov     r13d,ecx
        call    copy_address_cells
        sub     r13d,r9d               ; consumed cells, including wide glyphs
        shl     r13d,3
        mov     eax,[tab_width]
        sub     eax,TAB_CLOSE_SIZE
        sub     eax,r13d
        shr     eax,1
        lea     rcx,[address_view]
        mov     edi,[tab_width]
        imul    edi,r12d
        add     edi,eax
        mov     esi, 47
        xor     edx, edx
        call    draw_text
        mov     edi,[tab_width]
        imul    edi,r12d
        add     edi,[tab_width]
        sub     edi,TAB_CLOSE_SIZE+2
        mov     esi, 47
        mov     edx, 0x555555
        lea     rcx, [tab_x]
        call    draw_text
        inc     r12d
        jmp     .tab
.new:
        cmp     r12d,TAB_MAX
        jae     .body
        mov     edi,[tab_width]
        imul    edi,r12d
        add     edi, 6
        mov     esi, 47
        xor     edx, edx
        lea     rcx, [plus]
        call    draw_text
.body:
        mov     edi, 0
        mov     esi, TOP_Y
        mov     edx, RIGHT_X
        mov     r8d, VIEW_HEIGHT
        mov     ecx, [paper_color]
        call    fill_box
        lea     r15,[bg_page]
        mov     dword [r15+tb_right],RIGHT_X
        mov     eax,[page_height]
        mov     ecx,VIEW_HEIGHT
        cmp     eax,ecx
        cmovb   eax,ecx
        mov     [r15+tb_bottom],eax
        call    background_paint
        call    position_scroll
        call    paint_table_boxes
        call    paint_images
        call    paint_forms
        mov     r15, [records]
        mov     r14d, [total_glyphs]
.glyph:
        test    r14d, r14d
        jz      .scroll
        cmp     word [r15],CLIPPED_X
        je      .advance
        movzx   esi,byte [r15+17]
        and     esi,0x7e
        shr     esi,1
        add     esi,[r15+4]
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
        call    scrollbar_geometry
        mov     edi, RIGHT_X+2
        mov     edx, 12
        mov     ecx, 0xb5b5b5
        call    fill_box
        canvas_box 0,BOTTOM_Y,CLIENT_W,1,0x888888
        mov     rcx, [message]
        cmp     byte [editing], 2
        jne     .link
        call    paint_find_bar
        jmp     .popup
.link:
        mov     eax,[hover_link]
        test    eax,eax
        jnz     .reference
        mov     eax, [focus_link]
.reference:
        test    eax, eax
        jz      .status
        call    read_link_reference
        jc      .link_gone
        mov     ecx,70
        call    copy_address_cells
        lea     rcx, [address_view]
        jmp     .status
.link_gone:
        mov     rcx,[message]
.status:
        test    rcx, rcx
        jz      .encoding
        mov     edi, 6
        mov     esi, BOTTOM_Y+1
        mov     edx, 0x404040
        call    draw_text
.encoding:
        cmp     byte [proxy_address],0
        je      .charset
        cmp     byte [editing],2
        je      .charset
        cmp     dword [hover_link],0
        jne     .charset
        cmp     dword [focus_link],0
        jne     .charset
        lea     rsi,[doc_url]
        call    link_http_scheme
        cmp     eax,2
        jne     .charset
        canvas_text ENCODING_X-88,BOTTOM_Y+1,0x894300,proxy_label
.charset:
        movzx   eax,byte [document_encoding]
        test    eax,eax
        jz      .popup
        lea     rcx,[encoding_labels]
        mov     rcx,[rcx+rax*8]
        mov     edi,ENCODING_X+12
        mov     esi,BOTTOM_Y+1
        mov     edx,0x404040
        call    draw_text
.popup:
        cmp     byte [popup],4
        je      paint_selection_menu
        cmp     byte [popup],3
        je      paint_link_menu
        cmp     byte [popup],2
        je      paint_encoding_menu
        cmp     byte [popup], 0
        je      .present
        canvas_box CLIENT_W-181,36,174,294,0x555555
        canvas_box CLIENT_W-180,37,172,292,0xf2f2f2
        canvas_text CLIENT_W-172,41,0,menu_open
        canvas_text CLIENT_W-172,63,0,menu_home
        canvas_text CLIENT_W-172,85,0,menu_find
        canvas_text CLIENT_W-172,107,0,menu_new
        canvas_text CLIENT_W-172,129,0,menu_source
        canvas_text CLIENT_W-172,151,0,menu_edit_source
        canvas_text CLIENT_W-172,173,0,menu_history
        canvas_text CLIENT_W-172,195,0,menu_settings
        canvas_text CLIENT_W-172,217,0,menu_clear_cache
        canvas_text CLIENT_W-172,239,0,menu_downloads
        canvas_text CLIENT_W-172,261,0,menu_smaller
        canvas_text CLIENT_W-172,283,0,menu_larger
        canvas_text CLIENT_W-172,305,0,menu_netsurf
.present:
        jmp     present_canvas

; R15 = record, ESI = client-space y. Clip each raster row at page bounds.
draw_record:
        mov     r12d, esi
        movzx   eax, word [r15+2]
        cmp     eax,HTML_RULE_GLYPH
        je      draw_rule
        cmp     eax, 0xf000
        jb      .font
        cmp     eax, 0xf04b
        jae     .font
        sub     eax, 0xf000
        movzx   edi, word [r15]
        jmp     draw_icon_clipped
.font:
        movzx   r8d,byte [r15+16]
        call    page_font_size
        mov     r13d,1
        cmp     r8d,12
        jb      .base
        mov     r13d,2
        shr     r8d,1
.base:
        mov     ebp,r8d
        mov     ebx,16
        lea     edi,[rax-CJK16_FIRST]
        cmp     edi,CJK16_COUNT
        jae     .narrow
        mov     edi,eax
        call    text_cjk_glyph
        mov     rsi,rax
        test    rsi,rsi
        jnz     .wide
        lea     rsi,[missing_wide_glyph]
.wide:
        cmp     ebp,6
        jne     .expand
        mov     ebx,9
.expand:
        add     ebp,ebp
        lea     rdi,[wide_rows]
        call    webview_wide_bitmap
        lea     rsi,[wide_rows]
        jmp     .rows
.narrow:
        cmp     ebp,6
        jne     .large_font
        mov     ebx,9
        cmp     eax,127
        jbe     .classic
        lea     rdi,[cp866_table]
        mov     ecx,128
        repne scasw
        jne     .large_font
        mov     eax,255
        sub     eax,ecx
.classic:
        imul    eax,9
        lea     rsi,[small_font]
        add     rsi,rax
        jmp     .rows
.large_font:
        cmp     eax,160
        jne     .unicode
        mov     eax,32
.unicode:
        cmp     eax,(text_unicode_font_end-text_unicode_font)/16
        jb      .valid
        call    webview_extra_glyph
        jnc     .fit
        mov     eax,'?'
.valid:
        shl     eax, 4
        lea     rsi, [text_unicode_font]
        add     rsi, rax
.fit:
        cmp     ebp,6
        jne     .rows
        ; Characters outside CP866 need all 16 source rows. Merge pairs
        ; vertically and compress the outer columns to fit the classic cell.
        lea     rdi,[compact_rows]
        xor     ecx,ecx
.compress:
        imul    eax,ecx,7
        shr     eax,3
        add     eax,ecx
        movzx   edx,byte [rsi+rax]
        cmp     eax,15
        je      .columns
        or      dl,[rsi+rax+1]
.columns:
        mov     eax,edx
        shr     eax,1
        and     eax,63
        test    dl,1
        jz      .right
        or      eax,1
.right:
        test    dl,128
        jz      .write
        or      eax,32
.write:
        stosb
        inc     ecx
        cmp     ecx,9
        jb      .compress
        lea     rsi,[compact_rows]
.rows:
        mov     [paint_bitmap], rsi
        imul    ebx, r13d
        imul    ebp, r13d
        movzx   eax,word [r15]
        mov     edx,RIGHT_X
        sub     edx,eax
        jbe     .done
        cmp     ebp,edx
        cmova   ebp,edx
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
        lea     rdx,[wide_rows]
        cmp     rsi,rdx
        jne     .byte_row
        movzx   r10d,word [rsi+rax*2]
        jmp     .style
.byte_row:
        movzx   r10d, byte [rsi+rax]
.style:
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
        test    byte [r15+16],STYLE_STRIKE
        jz      .bottom
        mov     eax,ebx
        shr     eax,1
        cmp     eax,r11d
        jne     .bottom
        mov     r10d,-1
.bottom:
        lea     eax, [rbx-2]
        cmp     eax, r11d
        jne     .colors
        test    byte [r15+16], STYLE_UNDERLINE
        jz      .colors
        mov     r10d, -1
.colors:
        mov     r9d, [r15+8]
        mov     r8d, [r15+12]
        cmp     r15,[select_begin]
        jb      .find
        cmp     r15,[select_end]
        jae     .find
        mov     r9d,0xffffff
        mov     r8d,0x266dd3
        jmp     .pixels
.find:
        test    byte [r15+17],1
        je      .link
        xor     r9d,r9d
        mov     r8d,0xffef88
        cmp     r15,[find_current]
        jb      .pixels
        cmp     r15,[find_end]
        jae     .pixels
        mov     r8d,0xffac44
        jmp     .pixels
.link:
        movzx   edx, word [r15+18]
        test    edx, edx
        jz      .pixels
        cmp     edx,[hover_link]
        jne     .keyboard
        mov     r9d,[body_link_active]
.keyboard:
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

draw_rule:
        add     esi,8
        cmp     esi,TOP_Y
        jl      .out
        cmp     esi,BOTTOM_Y
        jge     .out
        movzx   edi,word [r15]
        mov     edx,[r15+12]
        mov     r8d,1
        mov     ecx,[r15+8]
        jmp     fill_box
.out:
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
tab_x db 'x',0
plus db '+',0
menu_open db 'Open file    Ctrl+O',0
menu_home db 'Home',0
menu_find db 'Find         Ctrl+F',0
menu_new db 'New tab      Ctrl+T',0
menu_source db 'View source  Ctrl+U',0
menu_edit_source db 'Edit source      F2',0
menu_settings db 'Settings     Ctrl+E',0
menu_clear_cache db 'Clear cache Ctrl+F5',0
menu_downloads db 'Downloads    Ctrl+J',0
menu_smaller db 'Smaller font Ctrl+-',0
menu_netsurf db 'Open in NetSurf',0
menu_larger db 'Larger font  Ctrl++',0
cache_notice db 'WebView cache cleared.'
.end:
menu_history db 'History      Ctrl+H',0
source_title db 'Page source',0

; Return RSI for a missing Unicode font glyph, or carry if unavailable.
webview_extra_glyph:
        cmp     eax,0xffff
        ja      .unknown
        ; The fixed-width page font uses a blank cell for Unicode spaces.
        lea     edx,[rax-0x2000]
        cmp     edx,10
        ja      .symbol
        lea     rsi,[text_unicode_font+32*16]
        clc
        ret
.symbol:
        lea     rsi,[extra_page_glyphs]
        lea     rdx,[extra_page_glyphs.end]
.next:
        cmp     rsi,rdx
        jae     .cp866
        cmp     ax,[rsi]
        je      .found
        add     rsi,18
        jmp     .next
.found:
        add     rsi,2
        clc
        ret
.cp866:
        ; CP866 supplies box drawing and other symbols outside the Unicode font.
        lea     rdi,[cp866_table]
        mov     ecx,128
        repne scasw
        jne     .unknown
        mov     eax,127
        sub     eax,ecx
        shl     eax,4
        lea     rsi,[cp866_page_font]
        add     rsi,rax
        clc
        ret
.unknown:
        stc
        ret

macro page_glyph scalar, rows&
        dw scalar
        db rows
end macro

; Supplement punctuation and mathematical symbols missing from the distribution font.
extra_page_glyphs:
        page_glyph 0x2190, 0,0,0,0,8,4,2,0x7f,2,4,8,0,0,0,0,0
        page_glyph 0x2191, 0,0,0,8,0x1c,0x2a,0x49,8,8,8,8,8,8,0,0,0
        page_glyph 0x2192, 0,0,0,0,8,16,32,0x7f,32,16,8,0,0,0,0,0
        page_glyph 0x2193, 0,0,0,8,8,8,8,8,8,0x49,0x2a,0x1c,8,0,0,0
        page_glyph 0x2212, 0,0,0,0,0,0,0,0x3e,0,0,0,0,0,0,0,0
        page_glyph 0x2217, 0,0,0,0,0,8,0x2a,0x1c,0x2a,8,0,0,0,0,0,0
        page_glyph 0x2013, 0,0,0,0,0,0,0,0x3e,0,0,0,0,0,0,0,0
        page_glyph 0x2014, 0,0,0,0,0,0,0,0x7f,0,0,0,0,0,0,0,0
        page_glyph 0x2018, 0,0,0x10,8,8,0x18,0x18,0,0,0,0,0,0,0,0,0
        page_glyph 0x2019, 0,0,0x18,0x18,0x10,0x10,8,0,0,0,0,0,0,0,0,0
        page_glyph 0x201a, 0,0,0,0,0,0,0,0,0,0,0x18,0x18,0x10,8,0,0
        page_glyph 0x201c, 0,0,0x24,0x12,0x12,0x36,0x36,0,0,0,0,0,0,0,0,0
        page_glyph 0x201d, 0,0,0x36,0x36,0x24,0x24,0x12,0,0,0,0,0,0,0,0,0
        page_glyph 0x201e, 0,0,0,0,0,0,0,0,0,0,0x36,0x36,0x24,0x12,0,0
        page_glyph 0x2020, 0,0,8,8,8,0x3e,8,8,8,8,8,8,8,0,0,0
        page_glyph 0x2021, 0,0,8,8,8,0x3e,8,8,8,0x3e,8,8,8,0,0,0
        page_glyph 0x2022, 0,0,0,0,0,0x18,0x3c,0x3c,0x18,0,0,0,0,0,0,0
        page_glyph 0x2026, 0,0,0,0,0,0,0,0,0,0,0,0x2a,0x2a,0,0,0
        page_glyph 0x2030, 0,0,0x43,0x23,0x20,0x10,8,8,4,0x62,0x92,0x91,0x60,0,0,0
        page_glyph 0x2039, 0,0,0,0,0,0x10,8,4,8,0x10,0,0,0,0,0,0
        page_glyph 0x203a, 0,0,0,0,0,4,8,0x10,8,4,0,0,0,0,0,0
        page_glyph 0x20ac, 0,0,0,0x38,0x44,4,0x1f,4,0x0f,4,0x44,0x38,0,0,0,0
        page_glyph 0x2122, 0,0,0xff,0x52,0x52,0x52,0x52,0,0,0,0,0,0,0,0,0
.end:

cp866_page_font:
        file '../charsets/fonts/cp866-8x16.raw':128 * 16, 128 * 16
        repeat 128 * 16
                load row byte from cp866_page_font + % - 1
                row = ((row and 0x55) shl 1) or ((row shr 1) and 0x55)
                row = ((row and 0x33) shl 2) or ((row shr 2) and 0x33)
                row = ((row and 0x0f) shl 4) or ((row shr 4) and 0x0f)
                store byte row at cp866_page_font + % - 1
        end repeat
include 'position-scroll.inc'

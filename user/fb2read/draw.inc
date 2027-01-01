paint:
        mov     dword [hit_count], 0
        mov     eax, [day_colors+0]
        mov     ecx, [day_colors+4]
        mov     edx, [day_colors+8]
        mov     ebx, [day_colors+12]
        cmp     dword [night], 0
        je      .theme
        xor     eax, eax
        mov     ecx, 0xafafaf
        mov     edx, 0x7f7f7f
        mov     ebx, 0x00a0d0
.theme:
        mov     [paper], eax
        mov     [main_ink], ecx
        mov     [tone], edx
        mov     [url_ink], ebx
        mov     ecx, eax
        mov     edi, 0
        mov     esi, 0
        mov     edx, CLIENT_W
        mov     r8d, CLIENT_H
        call    fill_box
        canvas_box 0,0,CLIENT_W,38,0xe9e9e2
        canvas_box 0,BOTTOM_Y,CLIENT_W,CLIENT_H-BOTTOM_Y,0xe9e9e2
        xor     r12d, r12d
.toolbar:
        lea     rdi, [tool_x]
        movzx   r13d, byte [rdi+r12]
        mov     edi, r13d
        mov     esi, 6
        mov     edx, 26
        mov     r8d, 26
        mov     ecx, 0x7f8282
        call    fill_box
        mov     edi, r13d
        mov     esi, 6
        mov     edx, 25
        mov     r8d, 25
        mov     ecx, 0xffffff
        call    fill_box
        lea     edi, [r13+1]
        mov     esi, 7
        mov     edx, 24
        mov     r8d, 24
        mov     ecx, 0xdedede
        call    fill_box
        xor     r14d, r14d
        cmp     r12d, 3
        je      .enabled
        cmp     r12d, 5
        je      .enabled
        lea     rdi, [enabled_counters]
        mov     rdi, [rdi+r12*8]
        cmp     dword [rdi], 0
        sete    r14b
.enabled:
        imul    esi, r12d, 18*18*4
        lea     rdi, [icons]
        add     rsi, rdi
        lea     rdi, [frame+10*STRIDE+4*4]
        lea     rdi, [rdi+r13*4]
        mov     r8d, 18
.icon_row:
        mov     ecx, 18
.pixel:
        lodsd
        test    eax, 0xff000000
        jz      .skip
        and     eax, 0xffffff
        cmp     eax, 0xffffff
        je      .skip
        test    r14d, r14d
        jz      .store
        mov     edx, eax
        shr     edx, 16
        movzx   ebx, ah
        add     edx, ebx
        movzx   eax, al
        add     eax, edx
        xor     edx, edx
        mov     ebx, 3
        div     ebx
        imul    eax, 0x010101
.store:
        mov     [rdi], eax
.skip:
        add     rdi, 4
        loop    .pixel
        add     rdi, STRIDE-18*4
        dec     r8d
        jnz     .icon_row
        inc     r12d
        cmp     r12d, 6
        jb      .toolbar
        mov     rax, [text_ptr]
        mov     [render_text], rax
        mov     rax, [style_ptr]
        mov     [render_style], rax
        mov     dword [current_style], -1
        cmp     dword [page], PAGE_SETTINGS
        je      .settings
        cmp     dword [page], PAGE_SEARCH
        je      .search
        cmp     dword [page], PAGE_DESCR
        je      .description
        cmp     dword [page], PAGE_TOC
        je      .toc
        mov     rcx, [msg]
        test    rcx, rcx
        jz      .document
        mov     edi, LEFT_X
        mov     esi, TOP_Y
        mov     edx, [main_ink]
        call    draw_text
        jmp     present_canvas
.document:
        mov     ebp, [first_line]
        mov     r15d, TOP_Y
.line:
        cmp     ebp, [line_count]
        jae     .bar
        mov     eax, [font_height]
        add     eax, r15d
        cmp     eax, BOTTOM_Y
        ja      .bar
        mov     rdx, [lines_ptr]
        mov     r12d, [rdx+rbp*4]
        inc     ebp
        mov     r13d, [length]
        cmp     ebp, [line_count]
        jae     .last
        mov     r13d, [rdx+rbp*4]
.last:
        mov     r14d, LEFT_X
        mov     rsi, [style_ptr]
        test    byte [rsi+r12], TITLE
        jz      .indent
        ; Centre headings with the same variable-width metrics as the renderer.
        mov     ecx, r12d
        xor     edx, edx
        mov     rdi, [text_ptr]
        lea     r8, [widths]
.measure:
        cmp     ecx, r13d
        jae     .center
        movzx   eax, byte [rdi+rcx]
        cmp     al, 10
        je      .center
        movzx   eax, byte [r8+rax]
        add     edx, eax
        mov     al, [rsi+rcx]
        and     eax, BOLD
        add     edx, eax
        inc     ecx
        jmp     .measure
.center:
        mov     eax, RIGHT_X-LEFT_X
        sub     eax, edx
        js      .body
        shr     eax, 1
        add     r14d, eax
        jmp     .body
.indent:
        test    r12d, r12d
        jz      .paragraph
        mov     rsi, [text_ptr]
        cmp     byte [rsi+r12-1], 10
        jne     .body
.paragraph:
        add     r14d, 30
.body:
        call    record_line
        call    render_line
        add     r15d, [line_h]
        jmp     .line
.bar:
        canvas_box 619,38,21,BOTTOM_Y-38,0xdedede
        mov     ecx, [line_count]
        cmp     ecx, [visible]
        jbe     .status
        mov     eax, [first_line]
        imul    eax, BOTTOM_Y-38
        xor     edx, edx
        div     ecx
        lea     esi, [rax+38]
        mov     eax, [visible]
        imul    eax, BOTTOM_Y-38
        xor     edx, edx
        div     ecx
        mov     r8d, 5
        cmp     eax, r8d
        cmova   r8d, eax
        mov     eax, BOTTOM_Y
        sub     eax, r8d
        cmp     esi, eax
        cmova   esi, eax
        mov     edi, 621
        mov     edx, 17
        mov     ecx, 0x999999
        call    fill_box
.status:
        cmp     dword [query_active], 0
        je      present_canvas
        lea     rcx, [search_keys]
        lea     rax, [not_found]
        cmp     dword [query_active], 2
        cmove   rcx, rax
        mov     edi, 2
        mov     esi, BOTTOM_Y+2
        xor     edx, edx
        call    draw_text
        jmp     present_canvas
.toc:
        mov     edx, [toc_index]
        call    list_top
        mov     ebp, edx
        mov     r15d, TOP_Y
.entry:
        cmp     ebp, [section_count]
        jae     present_canvas
        mov     eax, r15d
        add     eax, [line_h]
        cmp     eax, BOTTOM_Y
        ja      present_canvas
        cmp     ebp, [toc_index]
        jne     .label
        mov     edi, LEFT_X-3
        mov     esi, r15d
        mov     edx, RIGHT_X-LEFT_X+6
        mov     r8d, [line_h]
        mov     ecx, 0xc1c1a0
        cmp     dword [night], 0
        mov     eax, 0x343434
        cmovne  ecx, eax
        call    fill_box
.label:
        lea     rdi, [section_start]
        mov     r12d, [rdi+rbp*4]
        mov     r13d, [length]
        mov     r14d, LEFT_X
        call    render_line
        inc     ebp
        add     r15d, [line_h]
        jmp     .entry
.description:
        lea     rdi, [description]
        mov     [render_text], rdi
        mov     qword [render_style], 0
        xor     r12d, r12d
        mov     r13d, [description_len]
        mov     r15d, TOP_Y
.meta:
        cmp     r12d, r13d
        jae     present_canvas
        mov     eax, r15d
        add     eax, [line_h]
        cmp     eax, BOTTOM_Y
        ja      present_canvas
        mov     r14d, LEFT_X
        call    render_line
        add     r15d, [line_h]
        jmp     .meta
.settings:
        canvas_box 14,TOP_Y,280,24,0xdedede
        canvas_text 20,TOP_Y+4,0,theme_text
        canvas_box 14,TOP_Y+28,280,24,0xdedede
        canvas_text 20,TOP_Y+32,0,font_text
        mov     eax, [font_size]
        lea     rdi, [len_buf]
        call    format_decimal
        canvas_text 219,TOP_Y+32,0,len_buf
        jmp     present_canvas
.search:
        canvas_box 14,TOP_Y,540,46,0xdedede
        canvas_text 20,TOP_Y+2,0,find_prompt
        canvas_box 20,TOP_Y+22,520,19,0xffffff
        canvas_text 22,TOP_Y+23,0,search_display
        jmp     present_canvas

; R12..R13 character offsets, R14/R15 client X/Y. Return the first undrawn
; offset, consuming a paragraph separator but retaining a wrapped character.
render_line:
.next:
        cmp     r12d, r13d
        jae     .done
        mov     rsi, [render_text]
        movzx   ebx, byte [rsi+r12]
        cmp     bl, 10
        je      .newline
        cmp     r14d, RIGHT_X
        jae     .done
        xor     eax, eax
        mov     rsi, [render_style]
        test    rsi, rsi
        jz      .style
        movzx   eax, byte [rsi+r12]
.style:
        cmp     eax, [current_style]
        je      .color
        call    set_ink
.color:
        lea     rsi, [widths]
        movzx   edx, byte [rsi+rbx]
        mov     ecx, [current_style]
        and     ecx, BOLD
        add     edx, ecx
        push    rdx
        cmp     dword [query_active], 1
        jne     .glyph
        cmp     dword [page], PAGE_BOOK
        jne     .glyph
        mov     eax, r12d
        sub     eax, [match_pos]
        cmp     eax, [search_len]
        jae     .glyph
        mov     esi, r15d
        mov     edi, r14d
        mov     ecx, 0xe5b65a
        mov     r8d, [font_height]
        call    fill_box
.glyph:
        imul    edi, r15d, STRIDE
        lea     rsi, [frame]
        add     rdi, rsi
        lea     rdi, [rdi+r14*4]
        mov     eax, ebx
        call    draw_glyph
        pop     rdx
        test    dword [current_style], STRIKE
        jz      .advance
        push    rdx
        mov     esi, [font_height]
        shr     esi, 1
        add     esi, r15d
        mov     edi, r14d
        mov     r8d, 1
        mov     ecx, [ink]
        call    fill_box
        pop     rdx
.advance:
        add     r14d, edx
        inc     r12d
        jmp     .next
.newline:
        inc     r12d
.done:
        ret

enabled_counters dq back_count,forward_count,section_count,0,description_len
theme_text db 'Day / Night',0
font_text db 'Smaller (-)      Larger (+)',0
find_prompt db 'Find text',0
search_keys db 'F2 - first | F3 - next | F4 - prev. | F10 - exit',0
not_found db 'Text not found',0

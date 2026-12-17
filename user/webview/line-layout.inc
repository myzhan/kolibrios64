include 'float-layout.inc'
include 'inline-images.inc'

reset_line_height:
        call    float_line_start
        mov     byte [line_control_count],0
        mov     dword [line_lead],0
        mov     dword [line_image_count],0
        mov     byte [line_has_box],0
        mov     dword [line_height],19
        cmp     byte [font_compact],0
        je      .done
        mov     dword [line_height],14
.done:
        ret

; A collapsed space belongs to the run that supplied it. In particular,
; a following link, larger face or new line-height must not restyle it.
; need_space=1 is a synthetic separator without an originating text run.
emit_pending_space:
        movzx   eax,byte [need_space]
        mov     byte [need_space],0
        mov     ecx,[layout_x]
        cmp     ecx,[line_left]
        je      .done
        cmp     eax,2
        jne     .synthetic
        push    qword [style]
        push    qword [style+8]
        mov     rax,qword [pending_space_style]
        mov     qword [style],rax
        mov     rax,qword [pending_space_style+8]
        mov     qword [style+8],rax
        mov     eax,32
        call    emit_character
        pop     qword [style+8]
        pop     qword [style]
.done:
        ret
.synthetic:
        mov     eax,32
        jmp     emit_character

emit_tab_spaces:
        mov     ecx, [layout_x]
        sub     ecx, [line_left]
        mov     r8d,[style]
        call    page_font_size
        mov     eax,ecx
        xor     edx,edx
        div     r8d
        mov     ecx,eax
        and     ecx, 3
        neg     ecx
        add     ecx, 4
.tab:
        push    rcx
        mov     eax, 32
        call    emit_character
        pop     rcx
        loop    .tab
        ret

; Convert the inherited style byte to signed extra pixels. The bitmap
; face has five pixels of built-in spacing and its CSS em is ink + 2.
; EAX = encoded height, R9D = natural height. Preserve the wrap cursor.
glyph_lead:
        test    eax,eax
        jz      .done
        cmp     eax,200
        jbe     .pixels
        push    rdx
        push    rcx
        sub     eax,200
        lea     ecx,[r9-3]
        imul    eax,ecx
        xor     edx,edx
        mov     ecx,10
        div     ecx
        pop     rcx
        pop     rdx
.pixels:
        sub     eax,r9d
        cmp     eax,-3
        jge     .done
        mov     eax,-3
.done:
        ret

newline:
        mov     eax,[total_glyphs]
        cmp     eax,[line_start]
        jne     .align
        cmp     byte [line_has_box],0
        jne     .align
        cmp     byte [line_control_count],0
        jne     .align
        cmp     byte [style+3],0
        je      .align
        push    r8
        push    r9
        mov     r8d,[style]
        call    page_font_size
        movzx   eax,byte [style+3]
        call    glyph_lead
        add     eax,r9d
        mov     [line_height],eax
        pop     r9
        pop     r8
.align:
        push    rcx
        mov     eax,[layout_x]
        mov     ecx,[total_glyphs]
        call    align_line
        pop     rcx
        mov     eax, [line_height]
        add     [layout_y], eax
        mov     eax, [total_glyphs]
        mov     [line_start], eax
        mov     [word_start], eax
        call    reset_line_height
        mov     byte [need_space], 0
        ret
block_break:
        mov     eax, [layout_x]
        cmp     eax, [line_left]
        jne     newline
        ; A hanging marker can be the only content before a block.
        mov     eax,[total_glyphs]
        cmp     eax,[line_start]
        jne     newline
        ret

; EAX is the right edge of a completed line segment, ECX its exclusive
; glyph index. During a word wrap only the preceding glyphs are finalized.
align_line:
        call    align_baseline
        cmp     dword [layout_align],0
        je      .left
        neg     eax
        add     eax,[line_right]
        jle     .left
        cmp     dword [layout_align],1
        jne     .move
        shr     eax,1
        jmp     .move
.left:
        xor     eax,eax
.move:
        call    align_line_images
        call    align_line_controls
        test    eax,eax
        jz      .out
        cmp     ecx,[line_start]
        jbe     .out
        push    rdx
        push    rbx
        push    rcx
        mov     edx,[line_start]
        sub     ecx,edx
        imul    edx,RECORD_SIZE
        mov     rbx,[records]
        add     rbx,rdx
.glyph:
        cmp     word [rbx],CLIPPED_X
        je      .skip_clipped
        add     [rbx],ax
.skip_clipped:
        add     rbx,RECORD_SIZE
        loop    .glyph
        pop     rcx
        pop     rbx
        pop     rdx
.out:
        ret

; Move the current word to the next line when it fits on a fresh line.
emit_character:
        mov     r10d, eax
        mov     ecx, [total_glyphs]
        cmp     ecx, RECORD_MAX
        jae     .limit
        mov     r8d,[style]
        call    page_font_size
        lea     eax,[r10-CJK16_FIRST]
        cmp     eax,CJK16_COUNT
        jae     .icon
        ; One record per scalar. A wide character may break on either side.
        add     r8d,r8d
        mov     [word_start],ecx
        jmp     .width
.icon:
        cmp     r10d, 0xf000
        jb      .width
        cmp     r10d, 0xf04b
        jae     .width
        mov     r8d, 18
        mov     r9d, 22
.width:
        mov     edi, [layout_x]
        lea     eax, [rdi+r8]
        cmp     eax, [line_right]
        jbe     .place
        mov     eax,[style]
        and     eax,STYLE_NOWRAP or STYLE_SCROLL_X
        cmp     eax,STYLE_NOWRAP
        jne     .wrap
        cmp     edi,[line_left]
        jne     .clip
        mov     eax,r8d
        call    float_room
        mov     edi,[layout_x]
        lea     eax,[rdi+r8]
        cmp     eax,[line_right]
        jbe     .place
.clip:
        ; Retain clipped text for find and copy. Saturating the pen avoids
        ; 16-bit X wraparound even for a page-long unbroken source line.
        mov     edi,CLIPPED_X
        mov     eax,[line_right]
        mov     [layout_x],eax
        xor     r8d,r8d
        jmp     .place
.wrap:
        mov     esi, [word_start]
        cmp     esi, [line_start]
        ja      .wrap_word
        cmp     byte [line_has_box],0
        jne     .wrap_word
        cmp     byte [line_control_count],0
        jne     .wrap_word
        cmp     dword [float_count],0
        je      .break
.wrap_word:
        cmp     esi, ecx
        jae     .break
        imul    eax, esi, RECORD_SIZE
        mov     rbx, [records]
        add     rbx, rax
        movzx   r11d,word [rbx]
        ; Width of the word including the new glyph. A float can make
        ; this line too short even when the whole container has room.
        lea     eax,[rdi+r8]
        sub     eax,r11d
        mov     edx,[right_margin]
        sub     edx,[margin]
        cmp     eax,edx
        ja      .break
        cmp     esi,[line_start]
        jne     .finish_prefix
        cmp     r11d,[line_left]
        je      .fit_word
.finish_prefix:
        push    rax
        push    rcx
        mov     eax,r11d
        mov     ecx,esi
        call    align_line
        pop     rcx
        mov     eax,[line_height]
        add     [layout_y],eax
        mov     [line_start],esi
        call    reset_line_height
        pop     rax
.fit_word:
        call    float_room
        mov     edx,[layout_y]
        sub     r11d,[line_left]
.shift:
        sub     [rbx], r11w
        mov     [rbx+4], edx
        add     rbx, RECORD_SIZE
        inc     esi
        cmp     esi, ecx
        jb      .shift
        sub     edi, r11d
        mov     [layout_x], edi
        jmp     .place
.break:
        call    block_break
        mov     eax,r8d
        call    float_room
        mov     edi, [layout_x]
        cmp     r10d, ' '
        je      .done
.place:
        imul    eax, ecx, RECORD_SIZE
        mov     rbx, [records]
        add     rbx, rax
        mov     [rbx], di
        mov     [rbx+2], r10w
        mov     eax, [layout_y]
        mov     [rbx+4], eax
        mov     eax, [foreground]
        mov     [rbx+8], eax
        ; The high byte of RGB is free until the line is committed.
        ; Keep each pending word's own height through a wrap.
        mov     al,byte [style+3]
        mov     [rbx+11],al
        mov     eax, [background]
        mov     [rbx+12], eax
        mov     eax, [style]
        mov     [rbx+16], ax
        mov     eax, [link_id]
        mov     [rbx+18], ax
        add     [layout_x], r8d
        inc     ecx
        mov     [total_glyphs], ecx
        cmp     edi,CLIPPED_X
        je      .next_word
        cmp     r10d, ' '
        je      .next_word
        cmp     r10d,'-'
        je      .next_word
        lea     eax,[r10-CJK16_FIRST]
        cmp     eax,CJK16_COUNT
        jae     .done
.next_word:
        mov     [word_start], ecx
.done:
        ret
.limit:
        mov     byte [overflowed], 1
        ret

; Only measure the records that stay on this line. A pending wrapped word
; still carries its original style and will be measured on the next line.
; Source face heights are 9/14/17/27 with a 5px line gap. Leave room above
; for full-size superscripts, and below for ink beyond the line gap.
align_baseline:
        cmp     ecx,[line_start]
        jbe     .empty
        push    rax
        push    rbx
        push    rcx
        push    rdx
        push    r8
        push    r9
        push    r10
        push    r11
        mov     edx,[line_start]
        sub     ecx,edx
        imul    edx,RECORD_SIZE
        mov     rbx,[records]
        add     rbx,rdx
        push    rbx
        push    rcx
        xor     r10d,r10d
        mov     r11d,-3
.measure:
        call    glyph_cell_size
        movzx   eax,byte [rbx+11]
        mov     byte [rbx+11],0
        call    glyph_lead
        cmp     r11d,eax
        cmovl   r11d,eax
        test    word [rbx+16],STYLE_SUPER
        jz      .height
        lea     eax,[r9-5]
        shr     eax,1
        add     r9d,eax
.height:
        cmp     r10d,r9d
        cmovb   r10d,r9d
        add     rbx,RECORD_SIZE
        loop    .measure
        pop     rcx
        pop     rbx
        ; Images and form controls already reserve space. Only the
        ; remaining leading is shared above and below the line.
        mov     eax,[line_height]
        cmp     eax,r10d
        jb      .text_height
        cmp     byte [line_has_box],0
        jne     .atom
        cmp     byte [line_control_count],0
        je      .natural
.atom:
        add     r11d,r10d
        sub     r11d,eax
        jns     .natural
        xor     r11d,r11d
.natural:
        mov     r10d,eax
.text_height:
        mov     [line_lead],r11d
        mov     eax,r11d
        shr     eax,31
        add     eax,r11d
        sar     eax,1
        mov     r11d,eax
        ; A picture can be much taller than the 6-bit per-glyph offset.
        ; Shift the shared text origin down, keeping one logical Y for
        ; search and copying and enough headroom for every script face.
        push    rsi
        xor     esi,esi
        cmp     r10d,45
        jbe     .place
        lea     esi,[r10-45]
.place:
        push    rdi
        mov     edi,r11d
        xor     r11d,r11d
.next_glyph:
        add     [rbx+4],edi
        jns     .positioned
        mov     dword [rbx+4],0
.positioned:
        call    glyph_cell_size
        mov     edx,r10d
        sub     edx,r9d
        cmp     word [rbx+2],HTML_RULE_GLYPH
        je      .skip
        cmp     r8d,18
        je      .icon
        add     [rbx+4],esi
        sub     edx,esi
        test    word [rbx+16],STYLE_SUPER
        jz      .subscript
        lea     eax,[r9-5]
        shr     eax,1
        sub     edx,eax
        jmp     .save
.subscript:
        test    word [rbx+16],STYLE_SUB
        jz      .save
        ; For 6/8/12/16px advances, shifts are 3/4/5/9px. Only ink
        ; outside the existing line gap increases the following line's Y.
        cmp     r8d,6
        jne     .larger
        add     edx,3
        jmp     .save
.larger:
        mov     eax,1
        cmp     r8d,16
        je      .double
        add     edx,4
        cmp     r8d,8
        je      .extra
        inc     edx
        jmp     .extra
.double:
        add     edx,9
        mov     eax,9
.extra:
        cmp     r11d,eax
        cmovb   r11d,eax
        jmp     .save
.icon:
        shr     edx,1
        jmp     .save
.skip:
        xor     edx,edx
.save:
        add     edx,edx
        test    word [rbx+16],STYLE_SUB
        jz      .offset
        or      edx,128
.offset:
        ; Wait until wrapping and height measurement consumed the real X.
        test    word [rbx+16],STYLE_INDENT_HIDDEN
        jz      .visible
        mov     word [rbx],CLIPPED_X
.visible:
        mov     [rbx+17],dl
        add     rbx,RECORD_SIZE
        dec     ecx
        jnz     .next_glyph
        pop     rdi
        pop     rsi
        add     r10d,[line_lead]
        add     r10d,r11d
        mov     [line_height],r10d
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rdx
        pop     rcx
        pop     rbx
        pop     rax
.empty:
        ret

; Controls reserve their own height. Move their hit boxes with the text
; when the remaining CSS leading is split above and below the line.
align_line_controls:
        cmp     byte [line_control_count],0
        je      .done
        push    rcx
        push    rdx
        push    rdi
        push    rsi
        movzx   ecx,byte [line_control_count]
        lea     rdi,[line_control_y]
        mov     edx,[line_lead]
        sar     edx,1
.next:
        mov     rsi,[rdi+rcx*8-8]
        add     [rsi],edx
        loop    .next
        pop     rsi
        pop     rdi
        pop     rdx
        pop     rcx
.done:
        ret

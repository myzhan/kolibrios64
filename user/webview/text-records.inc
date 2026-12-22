include 'bmp.inc'

; Locate the nearest text cell on this line. Between lines use the
; boundary after the last preceding glyph. Tables need not be Y-sorted.
selection_locate:
        sub     esi,TOP_Y
        add     esi,[scroll_y]
        mov     rbx,[records]
        mov     rax,rbx
        mov     ecx,[total_glyphs]
        mov     r11d,-1
.next:
        test    ecx,ecx
        jz      .done
        cmp     word [rbx],CLIPPED_X
        je      .skip
        movzx   edx,word [rbx+2]
        cmp     edx,HTML_RULE_GLYPH
        je      .skip
        sub     edx,0xf000
        cmp     edx,75
        jb      .skip
        mov     edx,esi
        call    glyph_relative_y
        js      .skip
        call    glyph_hit_size
        cmp     edx,r9d
        jb      .line
        cmp     r11d,-1
        jne     .skip
        lea     rax,[rbx+RECORD_SIZE]
        jmp     .skip
.line:
        movzx   edx,word [rbx]
        sub     edx,edi
        jg      .before
        neg     edx
        mov     r10d,r8d
        shr     r10d,1
        cmp     edx,r10d
        jb      .left
        sub     edx,r8d
        js      .right
        inc     edx
        cmp     edx,r11d
        jae     .skip
        lea     rax,[rbx+RECORD_SIZE]
        jmp     .best
.before:
        cmp     edx,r11d
        jae     .skip
        mov     rax,rbx
.best:
        mov     r11d,edx
.skip:
        add     rbx,RECORD_SIZE
        dec     ecx
        jmp     .next
.left:
        mov     rax,rbx
        ret
.right:
        lea     rax,[rbx+RECORD_SIZE]
.done:
        ret

include 'page-font.inc'
; EDX document coordinate -> signed distance from the painted top.
glyph_relative_y:
        movzx   r8d,byte [rbx+17]
        and     r8d,0x7e
        shr     r8d,1
        sub     edx,r8d
        sub     edx,[rbx+4]
        ret

; A lowered glyph's extra line spacing can overlap the next line.
; Limit lowered text to the painted bitmap when testing the pointer.
glyph_hit_size:
        call    glyph_cell_size
        test    byte [rbx+17],128
        jz      .done
        cmp     r8d,6
        jne     .normal
        mov     r9d,9
        jmp     .done
.normal:
        cmp     r8d,8
        jne     .medium
        mov     r9d,16
        jmp     .done
.medium:
        cmp     r8d,12
        jne     .done
        mov     r9d,18
.done:
        cmp     word [rbx+2],CJK16_FIRST
        jb      .out
        cmp     word [rbx+2],CJK16_FIRST+CJK16_COUNT
        jae     .out
        add     r8d,r8d
.out:
        ret

; RSI..RCX layout records, RDI output. Skip rules and internal icons.
selection_encode:
        mov     r8d,-1
.next:
        cmp     rsi,rcx
        jae     .done
        movzx   edx,word [rsi+2]
        cmp     edx,HTML_RULE_GLYPH
        je      .skip
        lea     eax,[rdx-0xf000]
        cmp     eax,75
        jb      .skip
        cmp     r8d,-1
        je      .line
        cmp     r8d,[rsi+4]
        je      .line
        mov     al,10
        stosb
.line:
        mov     r8d,[rsi+4]
        cmp     edx,160
        jne     .encode
        mov     edx,32
.encode:
        mov     eax,edx
        call    append_bmp_utf8
.skip:
        add     rsi,RECORD_SIZE
        jmp     .next
.done:
        ret

find_update:
        mov     dword [find_at],0
        ; Use the same BMP decoder as HTML without disturbing the parser.
        push    qword [html_cursor]
        push    qword [html_end]
        lea     rsi,[find_text]
        mov     eax,[find_len]
        add     rax,rsi
        mov     [html_end],rax
        lea     r8,[find_query]
        xor     r9d,r9d
.char:
        movzx   eax,byte [rsi]
        inc     rsi
        test    eax,eax
        jz      .end
        cmp     eax,128
        jb      .store
        call    read_scalar
.store:
        mov     [r8+r9*2],ax
        inc     r9d
        jmp     .char
.end:
        pop     qword [html_end]
        pop     qword [html_cursor]
        mov     [find_size],r9d
        call    find_rebuild
        jmp     find_scroll

include 'find-run.inc'

find_rebuild:
        mov     qword [find_current],0
        mov     qword [find_end],0
        mov     rdi,[records]
        mov     esi,[total_glyphs]
        lea     rdx,[find_query]
        mov     ecx,[find_size]
        lea     r8,[find_hits]
        mov     r9d,FIND_LIMIT
        call    find_run
        mov     [find_count],eax
        test    eax,eax
        jnz     find_select
        mov     dword [find_at],0
        ret

find_select:
        mov     eax,[find_at]
        cmp     eax,[find_count]
        jb      .current
        xor     eax,eax
        mov     [find_at],eax
.current:
        lea     rdx,[find_hits]
        imul    ecx,[rdx+rax*8],RECORD_SIZE
        imul    edx,[rdx+rax*8+4],RECORD_SIZE
        add     rcx,[records]
        add     rdx,[records]
        mov     [find_current],rcx
        mov     [find_end],rdx
        ret

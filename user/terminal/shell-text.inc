clear_history:
        lea     rdi,[history]
        mov     ecx,HISTORY_ROWS*TEXT_PITCH
        xor     eax,eax
        rep stosb
        lea     rdi,[wrapped_rows]
        mov     ecx,HISTORY_ROWS
        rep stosb
        mov     [tail_row],rax
        mov     [write_row],rax
        mov     [column],eax
        mov     [scroll_rows],eax
        mov     [utf8_needed],al
        mov     [utf8_count],al
        mov     [shell_escape],al
        mov     [literal_output],al
        call    shell_reset_color
        mov     byte [redraw],1
        ret

append_string:
        lodsb
        test    al,al
        jz      .done
        call    append_byte
        jmp     append_string
.done:
        ret

; EAX = history index. Reassemble the visible UTF-8 string for the
; common renderer. Keep R8 on the original per-column style array.
; Each cell holds one packed UTF-8 scalar, a wide tail or zero (end).
shell_text_row:
        imul    eax,TEXT_PITCH
        lea     rsi,[history]
        add     rsi,rax
        lea     rdi,[text_row]
        mov     ecx,TEXT_COLS
.cell:
        lodsd
        test    eax,eax
        jz      .end
        cmp     eax,WIDE_TAIL
        je      .next
.bytes:
        stosb
        shr     eax,8
        jnz     .bytes
.next:
        loop    .cell
.end:
        mov     byte [rdi],0
        lea     rcx,[text_row]
        ret

; Console reads may split UTF-8 scalars across chunks. The source
; iterator in RSI is preserved throughout the append path.
append_byte:
        mov     byte [redraw],1
        cmp     byte [utf8_needed],0
        je      .lead
        mov     dl,al
        and     dl,0xc0
        cmp     dl,0x80
        jne     .interrupted
        movzx   ecx,byte [utf8_count]
        lea     rdi,[utf8_bytes]
        mov     [rdi+rcx],al
        inc     ecx
        mov     [utf8_count],cl
        cmp     cl,[utf8_needed]
        jb      .done
        mov     byte [utf8_needed],0
        push    rsi
        mov     rsi,rdi
        call    utf8_validate
        pop     rsi
        test    eax,eax
        jnz     .replacement
        ; For valid UTF-8, E3 80 80 through E9 BF BF encode exactly
        ; U+3000..U+9FFF. All other scalars keep the 8-pixel advance.
        assert CJK16_FIRST = 0x3000
        assert CJK16_COUNT = 0x7000
        movzx   eax,byte [utf8_bytes]
        sub     eax,0xe3
        cmp     eax,7
        mov     r9d,1
        adc     r9d,0
        jmp     .store
.interrupted:
        mov     byte [utf8_needed],0
        push    rax
        call    .replacement
        pop     rax
.lead:
        cmp     byte [shell_escape],0
        jne     shell_escape_byte
        cmp     al,0x80
        jb      .control
        mov     dl,2
        cmp     al,0xc2
        jb      .replacement
        cmp     al,0xe0
        jb      .begin
        inc     edx
        cmp     al,0xf0
        jb      .begin
        inc     edx
        cmp     al,0xf4
        ja      .replacement
.begin:
        mov     [utf8_needed],dl
        mov     byte [utf8_count],1
        movzx   eax,al
        mov     dword [utf8_bytes],eax
.done:
        ret
.control:
        cmp     byte [literal_output],0
        je      .normal
        cmp     al,27
        je      shell_start_escape
        cmp     al,32
        jb      .replacement
.normal:
        cmp     al,27
        je      shell_start_escape
        cmp     al,12
        je      .clear
        cmp     al,10
        je      .newline
        cmp     al,13
        je      .return
        cmp     al,8
        je      .erase
        cmp     al,9
        jne     .printable
        mov     al,' '
.printable:
        cmp     al,32
        jb      .done
        cmp     al,127
        jne     .ascii
.replacement:
        mov     al,'?'
.ascii:
        movzx   eax,al
        mov     dword [utf8_bytes],eax
        mov     r9d,1
.store:
        ; A wide glyph never straddles two rows. Save the actual old
        ; cursor column so backspace can undo a one-column-short wrap.
        mov     edx,[column]
        lea     eax,[rdx+r9]
        cmp     eax,TEXT_COLS
        jbe     .slot
        call    .next_row
.slot:
        call    .address
        imul    edx,ecx,TEXT_COLS
        add     edx,[column]
        lea     r10,[history_styles]
        mov     eax,[shell_fg]
        cmp     eax,8
        jae     .foreground
        or      al,[shell_bold]
.foreground:
        lea     r8,[console_colors]
        test    eax,eax
        js      .rgb_fg
        mov     eax,[r8+rax*4]
.rgb_fg:
        and     eax,0xffffff
        mov     ecx,[shell_bg]
        test    ecx,ecx
        js      .rgb_bg
        mov     ecx,[r8+rcx*4]
.rgb_bg:
        and     ecx,0xffffff
        cmp     byte [shell_inverse],0
        je      .style
        xchg    eax,ecx
.style:
        shl     rcx,32
        or      rcx,rax
        lea     r10,[r10+rdx*8]
        mov     r8d,[column]
        lea     rdi,[rdi+r8*4]
        ; Addressing either cell of a wide glyph is legal. Blank the
        ; orphaned half without moving the suffix or its colour indices.
        cmp     dword [rdi],WIDE_TAIL
        jne     .right
        mov     dword [rdi-4],' '
        mov     [r10-8],rcx
.right:
        add     r8d,r9d
        cmp     r8d,TEXT_COLS
        jae     .write
        cmp     dword [rdi+r9*4],WIDE_TAIL
        jne     .write
        mov     dword [rdi+r9*4],' '
        mov     [r10+r9*8],rcx
.write:
        mov     eax,dword [utf8_bytes]
        mov     [rdi],eax
        mov     [r10],rcx
        mov     [column],r8d
        cmp     r9d,2
        jne     .done
        mov     dword [rdi+4],WIDE_TAIL
        mov     [r10+8],rcx
        ret
.erase:
        mov     edx,[column]
        test    edx,edx
        jz      .done
        call    .address
        dec     edx
        cmp     dword [rdi+rdx*4],WIDE_TAIL
        jne     .first
        dec     edx
.first:
        mov     [column],edx
        lea     eax,[rdx+1]
        cmp     eax,TEXT_COLS
        jae     .truncate
        cmp     dword [rdi+rax*4],WIDE_TAIL
        jne     .suffix
        inc     eax
        cmp     eax,TEXT_COLS
        jae     .truncate
.suffix:
        cmp     dword [rdi+rax*4],0
        jne     .erase_inside
.truncate:
        mov     dword [rdi+rdx*4],0
        sub     eax,edx
        cmp     eax,2
        jne     .check_wrap
        mov     dword [rdi+rdx*4+4],0
.check_wrap:
        test    edx,edx
        jnz     .done
        lea     rdi,[wrapped_rows]
        movzx   edx,byte [rdi+rcx]
        test    edx,edx
        jz      .done
        mov     rax,[write_row]
        cmp     rax,[tail_row]
        jne     .done
        mov     [column],edx
        dec     qword [write_row]
        dec     qword [tail_row]
        cmp     dword [scroll_rows],0
        je      .done
        dec     dword [scroll_rows]
        ret
.erase_inside:
        mov     al,' '
        call    .ascii
        dec     dword [column]
        ret
.newline:
        xor     edx,edx
.next_row:
        inc     qword [write_row]
        mov     rax,[write_row]
        cmp     rax,[tail_row]
        jbe     .return
        inc     qword [tail_row]
        cmp     dword [scroll_rows],0
        je      .reset
        cmp     dword [scroll_rows],HISTORY_ROWS-DISPLAY_ROWS
        jae     .reset
        inc     dword [scroll_rows]
.reset:
        call    .clear_row
.return:
        mov     dword [column],0
        ret
.clear:
        push    rsi
        call    clear_history
        pop     rsi
        ret
; DL = previous display width on automatic wrap, zero on newline.
.clear_row:
        call    .address
        lea     rax,[wrapped_rows]
        mov     [rax+rcx],dl
        xor     eax,eax
        mov     ecx,TEXT_COLS
        rep stosd
        ret
.address:
        mov     rcx,[write_row]
        and     ecx,HISTORY_ROWS-1
        imul    edi,ecx,TEXT_PITCH
        lea     rax,[history]
        add     rdi,rax
        ret

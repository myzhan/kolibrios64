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
        mov     [row_bytes],eax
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

; Console reads may divide a UTF-8 scalar across several output chunks.
; Keep the original source iterator and the byte indices of each row.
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
        movzx   r9d,byte [utf8_count]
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
        mov     [utf8_bytes],al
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
        mov     [utf8_bytes],al
        mov     r9d,1
.store:
        cmp     dword [column],TEXT_COLS
        jb      .slot
        mov     dl,1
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
        mov     [r10+rdx*8],eax
        mov     [r10+rdx*8+4],ecx
        mov     eax,[row_bytes]
        ; A cursor move can put us in the middle of a UTF-8 row. Move
        ; only the suffix after the overwritten scalar, including its NUL.
        cmp     byte [rdi+rax],0
        je      .append
        mov     ecx,eax
.skip_scalar:
        inc     ecx
        mov     dl,[rdi+rcx]
        and     dl,0xc0
        cmp     dl,0x80
        je      .skip_scalar
        lea     r8d,[rax+r9]
        cmp     r8d,ecx
        je      .write
        jb      .shrink
        mov     edx,ecx
.find_end:
        cmp     byte [rdi+rdx],0
        je      .expand
        inc     edx
        inc     r8d
        jmp     .find_end
.expand:
        mov     r11b,[rdi+rdx]
        mov     [rdi+r8],r11b
        dec     r8d
        dec     edx
        cmp     edx,ecx
        jae     .expand
        jmp     .write
.shrink:
        mov     dl,[rdi+rcx]
        mov     [rdi+r8],dl
        inc     ecx
        inc     r8d
        test    dl,dl
        jnz     .shrink
        jmp     .write
.append:
        lea     ecx,[rax+r9]
        mov     byte [rdi+rcx],0
.write:
        lea     r8,[utf8_bytes]
        xor     ecx,ecx
.copy:
        mov     dl,[r8+rcx]
        mov     [rdi+rax],dl
        inc     eax
        inc     ecx
        cmp     ecx,r9d
        jb      .copy
        mov     [row_bytes],eax
        inc     dword [column]
        ret
.erase:
        cmp     dword [column],0
        je      .done
        call    .address
        mov     eax,[row_bytes]
        mov     r8b,[rdi+rax]
.previous:
        dec     eax
        mov     dl,[rdi+rax]
        and     dl,0xc0
        cmp     dl,0x80
        je      .previous
        mov     [row_bytes],eax
        dec     dword [column]
        test    r8b,r8b
        jnz     .erase_inside
        mov     byte [rdi+rax],0
        cmp     dword [column],0
        jnz     .done
        lea     rdi,[wrapped_rows]
        cmp     byte [rdi+rcx],0
        je      .done
        mov     rax,[write_row]
        cmp     rax,[tail_row]
        jne     .done
        dec     qword [write_row]
        dec     qword [tail_row]
        cmp     dword [scroll_rows],0
        je      .restore
        dec     dword [scroll_rows]
.restore:
        mov     dword [column],TEXT_COLS
        call    .address
        xor     eax,eax
.length:
        cmp     byte [rdi+rax],0
        je      .restored
        inc     eax
        jmp     .length
.restored:
        mov     [row_bytes],eax
        ret
.erase_inside:
        mov     al,' '
        call    .ascii
        dec     dword [column]
        dec     dword [row_bytes]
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
        call    .address
        mov     byte [rdi],0
        lea     rdi,[wrapped_rows]
        mov     [rdi+rcx],dl
.return:
        mov     dword [column],0
        mov     dword [row_bytes],0
        ret
.clear:
        push    rsi
        call    clear_history
        pop     rsi
        ret
.address:
        mov     rcx,[write_row]
        and     ecx,HISTORY_ROWS-1
        imul    edi,ecx,TEXT_PITCH
        lea     rax,[history]
        add     rdi,rax
        ret

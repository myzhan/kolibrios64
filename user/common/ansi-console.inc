; The native console stores character and colour separately so that remote
; cursor movement and colour changes redraw the same cells after exposure.
write_text:
        lodsb
        test    al,al
        jz      .done
        push    rsi
        call    put_char
        pop     rsi
        jmp     write_text
.done:
        ret
clear_screen:
        mov     byte [attr],7
        mov     dword [cursor_x],0
        mov     dword [cursor_y],0
        mov     byte [esc_state],0
        lea     rdi,[cells]
        mov     ecx,COLS*ROWS
        mov     ax,0x0720
        rep     stosw
        mov     byte [dirty],1
        ret
cell_address:
        imul    edi,[cursor_y],COLS
        add     edi,[cursor_x]
        lea     rdx,[cells]
        lea     rdi,[rdx+rdi*2]
        ret
erase_char:
        cmp     dword [cursor_x],0
        jne     .left
        cmp     dword [cursor_y],0
        je      .done
        dec     dword [cursor_y]
        mov     dword [cursor_x],COLS
.left:
        dec     dword [cursor_x]
        call    cell_address
        mov     byte [rdi],' '
        mov     byte [dirty],1
.done:
        ret
put_char:
        cmp     al,10
        je      .newline
        cmp     al,13
        je      .cr
        cmp     al,8
        je      erase_char
        cmp     al,9
        je      .tab
        cmp     al,32
        jb      .done
        call    cell_address
        mov     ah,[attr]
        stosw
        mov     byte [dirty],1
        inc     dword [cursor_x]
        cmp     dword [cursor_x],COLS
        jb      .done
.newline:
        mov     dword [cursor_x],0
        inc     dword [cursor_y]
        cmp     dword [cursor_y],ROWS
        jb      .changed
        dec     dword [cursor_y]
        lea     rdi,[cells]
        lea     rsi,[rdi+COLS*2]
        mov     ecx,(ROWS-1)*COLS
        rep movsw
        mov     al,' '
        mov     ah,[attr]
        mov     ecx,COLS
        rep stosw
.changed:
        mov     byte [dirty],1
.done:
        ret
.cr:
        mov     dword [cursor_x],0
        jmp     .changed
.tab:
        mov     eax,[cursor_x]
        or      eax,7
        inc     eax
        cmp     eax,COLS
        jae     .newline
        mov     [cursor_x],eax
        jmp     .changed

terminal_byte:
        cmp     byte [esc_state],0
        jne     .escape
        cmp     al,27
        jne     put_char
        mov     byte [esc_state],1
        ret
.escape:
        cmp     byte [esc_state],1
        jne     .csi
        mov     byte [esc_state],0
        cmp     al,'['
        jne     .done
        mov     byte [esc_state],2
        mov     byte [arg_count],0
        lea     rdi,[csi_args]
        xor     eax,eax
        mov     ecx,8
        rep stosd
        ret
.csi:
        movzx   edx,byte [arg_count]
        lea     rdi,[csi_args]
        cmp     al,';'
        je      .next
        cmp     al,'0'
        jb      .skip
        cmp     al,'9'
        ja      .command
        sub     al,'0'
        movzx   eax,al
        imul    ecx,[rdi+rdx*4],10
        add     ecx,eax
        cmp     ecx,9999
        ja      .done
        mov     [rdi+rdx*4],ecx
.done:
        ret
.next:
        cmp     dl,7
        jae     .done
        inc     byte [arg_count]
        ret
.skip:
        ret
.command:
        cmp     al,0x40
        jb      .done
        mov     byte [esc_state],0
        mov     byte [dirty],1
        cmp     al,'m'
        je      .sgr
        mov     ecx,[rdi]
        cmp     al,'J'
        je      .erase_page
        cmp     al,'K'
        je      .erase_line
        test    ecx,ecx
        mov     edx,1
        cmovz   ecx,edx
        cmp     al,'H'
        je      .at
        cmp     al,'f'
        je      .at
        cmp     al,'A'
        je      .up
        cmp     al,'B'
        je      .down
        cmp     al,'D'
        je      .left
        cmp     al,'C'
        jne     .done
        add     ecx,[cursor_x]
        jmp     .x
.left:
        neg     ecx
        add     ecx,[cursor_x]
.x:
        xor     eax,eax
        test    ecx,ecx
        cmovs   ecx,eax
        mov     eax,COLS-1
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [cursor_x],ecx
        ret
.up:
        neg     ecx
.down:
        add     ecx,[cursor_y]
        xor     eax,eax
        test    ecx,ecx
        cmovs   ecx,eax
        mov     eax,ROWS-1
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [cursor_y],ecx
        ret
.at:
        dec     ecx
        mov     eax,ROWS-1
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [cursor_y],ecx
        mov     ecx,[rdi+4]
        dec     ecx
        jmp     .x
.erase_page:
        call    cell_address
        lea     rsi,[cells]
        lea     rdx,[cells+COLS*ROWS*2]
        jmp     .erase
.erase_line:
        call    cell_address
        mov     eax,[cursor_x]
        add     eax,eax
        mov     rsi,rdi
        sub     rsi,rax
        lea     rdx,[rsi+COLS*2]
.erase:
        test    ecx,ecx
        jz      .fill
        cmp     ecx,1
        jne     .whole
        lea     rdx,[rdi+2]
        jmp     .first
.whole:
        cmp     ecx,2
        jne     .done
.first:
        mov     rdi,rsi
.fill:
        sub     rdx,rdi
        mov     ecx,edx
        shr     ecx,1
        mov     al,' '
        mov     ah,[attr]
        rep stosw
        ret
.sgr:
        inc     edx
.color:
        mov     eax,[rdi]
        add     rdi,4
        test    eax,eax
        jnz     .bold
        mov     byte [attr],7
        jmp     .more
.bold:
        cmp     eax,1
        jne     .fg
        or      byte [attr],8
        jmp     .more
.fg:
        cmp     eax,39
        jne     .bg_default
        and     byte [attr],0xf0
        or      byte [attr],7
        jmp     .more
.bg_default:
        cmp     eax,49
        jne     .fg_range
        and     byte [attr],0x0f
        jmp     .more
.fg_range:
        sub     eax,30
        cmp     eax,7
        ja      .bg
        and     byte [attr],0xf8
        or      [attr],al
        jmp     .more
.bg:
        sub     eax,10
        cmp     eax,7
        ja      .more
        shl     eax,4
        and     byte [attr],0x0f
        or      [attr],al
.more:
        dec     edx
        jnz     .color
        ret

paint_console_cells:
        lea     r12,[cells]
        lea     r13,[frame]
        lea     r14,[console_colors]
        mov     ebx,COLS*ROWS
        mov     r15d,COLS
.cell:
        movzx   eax,byte [r12]
        movzx   ecx,byte [r12+1]
        mov     edx,ecx
        and     ecx,15
        shr     edx,4
        mov     r8d,[r14+rcx*4]
        mov     r9d,[r14+rdx*4]
        shl     eax,4
        lea     rsi,[console_font]
        add     rsi,rax
        mov     rdi,r13
        mov     r10d,16
.row:
        lodsb
        mov     ecx,8
.bit:
        mov     edx,r9d
        shl     al,1
        cmovc   edx,r8d
        mov     [rdi],edx
        add     rdi,4
        dec     ecx
        jnz     .bit
        add     rdi,STRIDE-32
        dec     r10d
        jnz     .row
        add     r12,2
        add     r13,32
        dec     r15d
        jnz     .next
        add     r13,STRIDE*15
        mov     r15d,COLS
.next:
        dec     ebx
        jnz     .cell
        mov     eax,[cursor_y]
        imul    eax,16*CLIENT_W
        mov     edx,[cursor_x]
        lea     eax,[rax+rdx*8+15*CLIENT_W]
        lea     rdi,[frame]
        lea     rdi,[rdi+rax*4]
        mov     ecx,8
        mov     eax,0xaaaaaa
        rep stosd
        mov     byte [dirty],0
        ret

console_font file '../charsets/fonts/cp866-8x16.raw'
console_colors dd 0,0xaa0000,0x00aa00,0xaa5500,0x0000aa,0xaa00aa,0x00aaaa,0xaaaaaa
               dd 0x555555,0xff5555,0x55ff55,0xffff55,0x5555ff,0xff55ff,0x55ffff,0xffffff
if defined TEXT_CELL_ATTRIBUTES
               dd COLOR_TEXT,0x10171f
end if

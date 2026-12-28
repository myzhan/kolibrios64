; The visible viewport follows the newest line even when a client moves
; its cursor back over older text. Scrollback never changes client coordinates.
shell_screen_y:
        mov     rax,[tail_row]
        sub     rax,DISPLAY_ROWS-1
        jnc     .base
        xor     eax,eax
.base:
        mov     rdx,[write_row]
        sub     rdx,rax
        ret

; Publish only after parsing the entire chunk. Bits 0..8 are DOS colour
; attributes and literal mode, 16..23 height, 24..31 X, 32..47 Y.
shell_report:
        cmp     byte [finished],0
        jne     .done
        call    shell_screen_y
        mov     esi,edx
        shl     rsi,8
        mov     eax,[column]
        or      rsi,rax
        shl     rsi,8
        movzx   eax,byte [cursor_height]
        or      rsi,rax
        shl     rsi,16
        mov     ecx,[shell_fg]
        mov     edx,[shell_bg]
        cmp     ecx,16
        jb      .fg
        mov     ecx,7
.fg:
        or      cl,[shell_bold]
        cmp     edx,16
        jb      .bg
        xor     edx,edx
.bg:
        cmp     byte [shell_inverse],0
        je      .index
        xchg    ecx,edx
.index:
        lea     r8,[shell_bgr]
        movzx   eax,byte [r8+rdx]
        shl     eax,4
        or      al,[r8+rcx]
        mov     ah,[literal_output]
        or      rsi,rax
        mov     edi,CONSOLE_REPORT
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,1
        sete    al
        cmp     [key_mode],al
        je      .done
        mov     [key_mode],al
        mov     byte [redraw],1
.done:
        ret

shell_bgr db 0,4,2,6,1,5,3,7,8,12,10,14,9,13,11,15

shell_paint_cursor:
        cmp     byte [key_mode],0
        je      .done
        cmp     dword [scroll_rows],0
        jne     .done
        movzx   r8d,byte [cursor_height]
        test    r8d,r8d
        jz      .done
        call    shell_screen_y
        imul    esi,edx,16
        add     esi,26
        sub     esi,r8d
        mov     edi,[column]
        lea     edi,[rdi*8+12]
        mov     edx,8
        mov     ecx,0xe9edf2
        jmp     fill_box
.done:
        ret

; CSI coordinates are one-based. CSI operation;value z carries native
; attributes, cursor height or the requested behaviour on program exit.
shell_cursor_command:
        mov     r10b,al
        mov     ecx,[shell_sgr]
        cmp     al,'z'
        je      .native
        cmp     al,'K'
        je      .erase_line
        cmp     al,'J'
        jne     .move
        cmp     ecx,2
        je      append_byte.clear
        ret
.native:
        mov     eax,[shell_sgr+4]
        cmp     ecx,1
        je      .attributes
        cmp     ecx,2
        je      .height
        cmp     ecx,4
        je      .edit
        cmp     ecx,3
        jne     .done
        cmp     eax,2
        ja      .done
        mov     [exit_mode],al
        ret
.edit:
        ; CSI 4;1 z enables Home, End, arrows and Delete for one prompt.
        ; This is independent of --exec= and the foreground key-event ABI.
        ; Value 2 also clears the current input on Esc.
        cmp     eax,2
        ja      .done
        mov     [line_edit],al
        ret
.height:
        cmp     eax,16
        jae     .done
        mov     [cursor_height],al
        ret
.attributes:
        lea     r8,[shell_bgr]
        mov     ecx,eax
        and     ecx,15
        movzx   ecx,byte [r8+rcx]
        mov     [shell_fg],ecx
        mov     ecx,eax
        shr     ecx,4
        and     ecx,15
        movzx   ecx,byte [r8+rcx]
        mov     [shell_bg],ecx
        and     ah,1
        mov     [literal_output],ah
        mov     byte [shell_bold],0
        mov     byte [shell_inverse],0
        ret
.move:
        call    shell_screen_y
        mov     r9d,edx
        mov     r8d,[column]
        test    ecx,ecx
        jnz     .count
        inc     ecx
.count:
        cmp     r10b,'H'
        je      .at
        cmp     r10b,'f'
        je      .at
        cmp     r10b,'A'
        je      .up
        cmp     r10b,'B'
        je      .down
        cmp     r10b,'D'
        je      .left
        cmp     r10b,'C'
        jne     .done
        jmp     .right
.left:
        neg     ecx
.right:
        add     r8d,ecx
        xor     ecx,ecx
        test    r8d,r8d
        cmovs   r8d,ecx
        mov     ecx,TEXT_COLS-1
        cmp     r8d,ecx
        cmova   r8d,ecx
        jmp     .locate
.up:
        neg     ecx
.down:
        add     r9d,ecx
        xor     ecx,ecx
        test    r9d,r9d
        cmovs   r9d,ecx
        mov     ecx,DISPLAY_ROWS-1
        cmp     r9d,ecx
        cmova   r9d,ecx
        jmp     .locate
.at:
        dec     ecx
        cmp     ecx,DISPLAY_ROWS
        cmovb   r9d,ecx
        mov     ecx,[shell_sgr+4]
        test    ecx,ecx
        jz      .zero_x
        dec     ecx
.zero_x:
        cmp     ecx,TEXT_COLS
        cmovb   r8d,ecx
.locate:
        add     rax,r9
        mov     [write_row],rax
        cmp     rax,[tail_row]
        jbe     .seek
        mov     [tail_row],rax
.seek:
        call    append_byte.address
        mov     [column],r8d
        imul    r10d,ecx,TEXT_COLS
        lea     r11,[history_styles]
        lea     r11,[r11+r10*8]
        xor     eax,eax
        xor     edx,edx
.scalar:
        cmp     edx,r8d
        je      .saved
        cmp     byte [rdi+rax],0
        je      .pad
.continuation:
        inc     eax
        mov     cl,[rdi+rax]
        and     cl,0xc0
        cmp     cl,0x80
        je      .continuation
        inc     edx
        jmp     .scalar
.pad:
        mov     word [rdi+rax],32
        mov     dword [r11+rdx*8],0xe9edf2
        mov     dword [r11+rdx*8+4],0x10171f
        inc     edx
        inc     eax
        jmp     .scalar
.saved:
        mov     [row_bytes],eax
.done:
        ret

; CSI Ps K erases through the right edge (0), from the left edge (1),
; or across the whole row (2). Use the normal scalar replacement path
; so spaces inherit the current background and UTF-8 suffixes stay intact.
.erase_line:
        cmp     byte [shell_sgr_index],0
        jne     .done
        cmp     ecx,2
        ja      .done
        push    rbx
        push    rbp
        mov     eax,[column]
        push    rax
        mov     ebp,[row_bytes]
        mov     ebx,TEXT_COLS
        test    ecx,ecx
        jz      .fill
        mov     ebp,eax                ; prefix becomes single-byte spaces
        mov     dword [column],0
        mov     dword [row_bytes],0
        cmp     ecx,1
        jne     .fill
        inc     eax
        cmp     eax,ebx
        cmovb   ebx,eax
.fill:
        cmp     [column],ebx
        jae     .restore
        mov     al,' '
        call    append_byte.ascii
        jmp     .fill
.restore:
        pop     rax
        mov     [column],eax
        mov     [row_bytes],ebp
        pop     rbp
        pop     rbx
        ret

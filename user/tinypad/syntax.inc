; TinyPad tp-files.asm / tp-editor.asm draw_editor_text.get_next_part.
; Keep the native dark editor defaults unless [colors] overrides them.
; Color values use libini's decimal red,green,blue format.
syntax_init:
        lea     rsi,[syntax_defaults]
        lea     rdi,[syntax_colors]
        mov     ecx,SYNTAX_COUNT
        rep     movsd
        lea     rsi,[syntax_symbols]
        lea     rdi,[syntax_map]
        xor     eax,eax
.next:
        lodsb
        test    al,al
        jz      .done
        mov     byte [rdi+rax],1
        jmp     .next
.done:
        ret

; R13D = length of already loaded TINYPAD.INI
syntax_load:
        xor     ebx,ebx
.next:
        lea     rdi,[options_ini]
        mov     ecx,r13d
        lea     rsi,[syntax_section]
        lea     rdx,[syntax_keys]
        mov     rdx,[rdx+rbx*8]
        call    ini_value
        jc      .skip
        call    syntax_rgb
        jc      .skip
        lea     rdi,[syntax_colors]
        mov     [rdi+rbx*4],eax
.skip:
        inc     ebx
        cmp     ebx,SYNTAX_COUNT
        jb      .next
        ret

; RSI/ECX = bounded INI value. Reject truncated, excess or invalid channels.
syntax_rgb:
        xor     eax,eax
        mov     r8d,3
.channel:
        xor     edx,edx
        call    .spaces
        test    ecx,ecx
        jz      .bad
        mov     r9d,ecx
.digit:
        movzx   edi,byte [rsi]
        sub     edi,'0'
        cmp     edi,9
        ja      .end
        imul    edx,edx,10
        add     edx,edi
        cmp     edx,255
        ja      .bad
        inc     rsi
        dec     ecx
        jnz     .digit
.end:
        cmp     ecx,r9d
        je      .bad
        shl     eax,8
        or      eax,edx
        call    .spaces
        dec     r8d
        jz      .finish
        test    ecx,ecx
        jz      .bad
        cmp     byte [rsi],','
        jne     .bad
        inc     rsi
        dec     ecx
        jmp     .channel
.finish:
        test    ecx,ecx
        jnz     .bad
        clc
        ret
.bad:
        stc
        ret
.spaces:
        test    ecx,ecx
        jz      .return
        cmp     byte [rsi],' '
        je      .space
        cmp     byte [rsi],9
        jne     .return
.space:
        inc     rsi
        dec     ecx
        jmp     .spaces
.return:
        ret

; Re-evaluate the active document after tab changes and Save As.
syntax_mode:
        lea     rdi,[filename]
        mov     ecx,PATH_CAPACITY+1
        xor     eax,eax
        repne   scasb
        mov     byte [asm_mode],0
        cmp     ecx,PATH_CAPACITY-4
        ja      .done
        cmp     byte [rdi-5],'.'
        jne     .done
        mov     eax,[rdi-4]
        or      eax,0x202020
        cmp     eax,'asm'
        je      .enable
        cmp     eax,'inc'
        je      .enable
        cmp     eax,'mac'
        jne     .done
.enable:
        mov     byte [asm_mode],1
.done:
        ret

; EBX = first visible offset, R12D = physical row. Scan from the actual
; line start so scroll/zoom into a quoted string or comment keeps its color.
; R15D/EBP = half-open selection. Selection changes ink, never lexer state.
syntax_row:
        lea     rdi,[syntax_ink]
        cmp     byte [asm_mode],0
        jne     .assembly
        mov     ecx,[line_end]
        sub     ecx,ebx
        mov     eax,[syntax_text]
        rep     stosd
        jmp     .selection
.assembly:
        lea     rsi,[rows]
        mov     r8d,[rsi+r12*4]
        lea     rsi,[buffer]
        lea     r9,[syntax_map]
        mov     r10d,[line_end]
        xor     edx,edx               ; nonzero = quote byte
        xor     ecx,ecx               ; current token or zero at a boundary
        lea     r11,[syntax_colors]
.loop:
        cmp     r8d,r10d
        jae     .selection
        movzx   eax,byte [rsi+r8]
        cmp     ecx,SYNTAX_COMMENT
        je      .emit
        test    edx,edx
        jnz     .quoted
        cmp     al,';'
        je      .comment
        cmp     byte [r9+rax],0
        jne     .symbol
        test    ecx,ecx
        jnz     .emit
        cmp     al,39
        je      .string
        cmp     al,'"'
        je      .string
        mov     ecx,SYNTAX_WORD
        cmp     al,'$'
        jne     .decimal
        lea     eax,[r8+1]
        cmp     eax,r10d
        jae     .number
        movzx   eax,byte [rsi+r8+1]
        cmp     byte [r9+rax],0
        jne     .emit
        jmp     .number
.decimal:
        sub     eax,'0'
        cmp     eax,9
        ja      .emit
.number:
        mov     ecx,SYNTAX_NUMBER
        jmp     .emit
.string:
        mov     edx,eax
        mov     ecx,SYNTAX_STRING
        jmp     .emit
.quoted:
        cmp     eax,edx
        jne     .emit
        xor     edx,edx
        mov     eax,[syntax_string]
        jmp     .boundary
.comment:
        mov     ecx,SYNTAX_COMMENT
        jmp     .emit
.symbol:
        mov     eax,[syntax_symbol]
.boundary:
        xor     ecx,ecx
        jmp     .pixel
.emit:
        mov     eax,[r11+rcx*4-4]
.pixel:
        cmp     r8d,ebx
        jb      .next
        stosd
.next:
        inc     r8d
        jmp     .loop
.selection:
        mov     eax,r15d
        cmp     eax,ebx
        cmovb   eax,ebx
        mov     ecx,[line_end]
        cmp     ecx,ebp
        cmova   ecx,ebp
        sub     ecx,eax
        jbe     .done
        sub     eax,ebx
        lea     rdi,[syntax_ink]
        lea     rdi,[rdi+rax*4]
        mov     eax,[syntax_selected_text]
        rep     stosd
.done:
        ret

syntax_section db 'colors',0
syntax_symbols db '#&*\:/<>|{}()[]=+-, ',0
syntax_keys dq syntax_key_text,syntax_key_number,syntax_key_string,syntax_key_comment
            dq syntax_key_symbol,syntax_key_back,syntax_key_selected,syntax_key_selected_back
syntax_key_text db 'text',0
syntax_key_number db 'number',0
syntax_key_string db 'string',0
syntax_key_comment db 'comment',0
syntax_key_symbol db 'symbol',0
syntax_key_back db 'back',0
syntax_key_selected db 'text_sel',0
syntax_key_selected_back db 'back_sel',0
syntax_defaults dd COLOR_TEXT,0x94d38c,0xffb184,0x9faeb9
                dd 0x8bc8ff,COLOR_PANEL,COLOR_TEXT,COLOR_SELECTED
assert $-syntax_defaults=SYNTAX_COUNT*4

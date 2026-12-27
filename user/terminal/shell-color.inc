; The local console stores one style per UTF-8 character in the history ring.
SHELL_ESC = 1
SHELL_CSI = 2
SHELL_CSI_SKIP = 3
SHELL_OSC = 4
SHELL_OSC_END = 5

shell_reset_color:
        mov     dword [shell_fg],16
        mov     dword [shell_bg],17
        mov     byte [shell_bold],0
        mov     byte [shell_inverse],0
        ret

shell_start_escape:
        mov     byte [shell_escape],SHELL_ESC
        ret

shell_escape_byte:
        movzx   edx,byte [shell_escape]
        cmp     dl,SHELL_OSC
        je      .osc
        cmp     dl,SHELL_OSC_END
        je      .osc_end
        cmp     al,27
        je      shell_start_escape
        cmp     dl,SHELL_ESC
        je      .prefix
        cmp     al,0x40
        jae     .final
        cmp     dl,SHELL_CSI_SKIP
        je      .done
        movzx   ecx,byte [shell_sgr_index]
        cmp     al,';'
        je      .separator
        sub     al,'0'
        cmp     al,9
        ja      .discard
        movzx   eax,al
        lea     rdi,[shell_sgr]
        imul    edx,[rdi+rcx*4],10
        add     eax,edx
        cmp     eax,9999
        ja      .discard
        mov     [rdi+rcx*4],eax
.done:
        ret
.separator:
        cmp     ecx,15
        jae     .discard
        inc     byte [shell_sgr_index]
        ret
.discard:
        mov     byte [shell_escape],SHELL_CSI_SKIP
        ret
.prefix:
        mov     byte [shell_escape],0
        cmp     al,']'
        je      .osc_start
        cmp     al,'['
        jne     .done
        mov     byte [shell_escape],SHELL_CSI
        mov     byte [shell_sgr_index],0
        lea     rdi,[shell_sgr]
        mov     ecx,16
        xor     eax,eax
        rep stosd
        ret
; Accept complete OSC 0/2 captions terminated with BEL or ESC backslash.
; Discard an overlong or malformed command through its terminator.
.osc:
        cmp     al,7
        je      .osc_finish
        cmp     al,27
        je      .osc_escape
        cmp     al,32
        jb      .osc_drop
        cmp     al,127
        je      .osc_drop
        movzx   ecx,byte [shell_osc_size]
        cmp     ecx,WINDOW_TITLE_MAX+2
        jae     .osc_drop
        lea     rdi,[shell_osc]
        mov     [rdi+rcx],al
        inc     byte [shell_osc_size]
        ret
.osc_escape:
        mov     byte [shell_escape],SHELL_OSC_END
        ret
.osc_end:
        cmp     al,92
        je      .osc_finish
        cmp     al,7
        je      .osc_finish
.osc_drop:
        mov     byte [shell_osc_size],255
        jmp     .osc_wait
.osc_start:
        mov     byte [shell_osc_size],0
.osc_wait:
        mov     byte [shell_escape],SHELL_OSC
        ret
.osc_finish:
        mov     byte [shell_escape],0
        movzx   edx,byte [shell_osc_size]
        sub     edx,2
        cmp     edx,WINDOW_TITLE_MAX
        ja      .done
        cmp     word [shell_osc],'0;'
        je      .caption
        cmp     word [shell_osc],'2;'
        jne     .done
.caption:
        push    rsi
        lea     rsi,[shell_osc+2]
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        pop     rsi
        ret
.final:
        mov     byte [shell_escape],0
        cmp     dl,SHELL_CSI
        jne     .done
        cmp     al,'m'
        jne     shell_cursor_command
        movzx   ecx,byte [shell_sgr_index]
        inc     ecx
        lea     rdi,[shell_sgr]
.parameter:
        mov     eax,[rdi]
        add     rdi,4
        test    eax,eax
        jz      .reset
        cmp     eax,1
        je      .bold
        cmp     eax,22
        je      .normal
        cmp     eax,7
        je      .invert
        cmp     eax,27
        je      .uninvert
        cmp     eax,38
        je      .extended
        cmp     eax,48
        je      .extended
        cmp     eax,39
        je      .default_fg
        cmp     eax,49
        je      .default_bg
        sub     eax,30
        cmp     eax,7
        jbe     .fg
        sub     eax,10
        cmp     eax,7
        jbe     .bg
        sub     eax,50
        cmp     eax,7
        jbe     .bright_fg
        sub     eax,10
        cmp     eax,7
        jbe     .bright_bg
.next:
        dec     ecx
        jnz     .parameter
        ret
.reset:
        call    shell_reset_color
        jmp     .next
.bold:
        mov     byte [shell_bold],8
        jmp     .next
.normal:
        mov     byte [shell_bold],0
        jmp     .next
.invert:
        mov     byte [shell_inverse],1
        jmp     .next
.uninvert:
        mov     byte [shell_inverse],0
        jmp     .next
.default_fg:
        mov     eax,16
        jmp     .fg
.default_bg:
        mov     eax,17
        jmp     .bg
.bright_fg:
        add     eax,8
.fg:
        mov     [shell_fg],eax
        jmp     .next
.bright_bg:
        add     eax,8
.bg:
        mov     [shell_bg],eax
        jmp     .next
; A negative value carries an explicit RGB colour. Other values are
; palette indices, allowing bold to brighten the normal foreground.
.extended:
        cmp     ecx,2
        jb      .done
        mov     r8d,eax
        mov     edx,[rdi]
        cmp     edx,5
        je      .indexed
        cmp     edx,2
        jne     .done
        cmp     ecx,5
        jb      .done
        add     rdi,16
        sub     ecx,4
        mov     eax,[rdi-12]
        mov     edx,eax
        or      edx,[rdi-8]
        or      edx,[rdi-4]
        cmp     edx,255
        ja      .next
        shl     eax,8
        or      eax,[rdi-8]
        shl     eax,8
        or      eax,[rdi-4]
        jmp     .rgb
.indexed:
        cmp     ecx,3
        jb      .done
        mov     eax,[rdi+4]
        add     rdi,8
        sub     ecx,2
        cmp     eax,255
        ja      .next
        cmp     eax,16
        jae     .cube
        lea     rdx,[console_colors]
        mov     eax,[rdx+rax*4]
        jmp     .rgb
.cube:
        cmp     eax,232
        jb      .lookup
        sub     eax,232
        imul    eax,10
        add     eax,8
        imul    eax,0x010101
        jmp     .rgb
.lookup:
        sub     eax,16
        mov     r9d,6
        lea     r10,[.levels]
        xor     edx,edx
        div     r9d
        movzx   r11d,byte [r10+rdx]
        xor     edx,edx
        div     r9d
        movzx   eax,byte [r10+rax]
        shl     eax,8
        mov     al,[r10+rdx]
        shl     eax,8
        or      eax,r11d
.rgb:
        bts     eax,31
        cmp     r8d,38
        je      .fg
        jmp     .bg
.levels db 0,95,135,175,215,255

shell_restore_caption:
        set_native_caption terminal_caption
        ret

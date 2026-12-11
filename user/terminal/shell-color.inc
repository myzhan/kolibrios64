; The local console stores one style per UTF-8 character in the history ring.
SHELL_ESC = 1
SHELL_CSI = 2
SHELL_CSI_SKIP = 3
SHELL_OSC = 4
SHELL_OSC_END = 5

shell_reset_color:
        mov     byte [shell_fg],16
        mov     byte [shell_bg],17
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
        cmp     ecx,7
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
        mov     ecx,8
        xor     eax,eax
        rep stosd
        ret
.osc:
        cmp     al,7
        je      .osc_finish
        cmp     al,27
        jne     .done
        mov     byte [shell_escape],SHELL_OSC_END
        ret
.osc_end:
        cmp     al,92
        je      .osc_finish
        cmp     al,7
        je      .osc_finish
.osc_start:
        mov     byte [shell_escape],SHELL_OSC
        ret
.osc_finish:
        mov     byte [shell_escape],0
        ret
.final:
        mov     byte [shell_escape],0
        cmp     al,'m'
        jne     .done
        cmp     dl,SHELL_CSI
        jne     .done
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
        mov     [shell_fg],al
        jmp     .next
.bright_bg:
        add     eax,8
.bg:
        mov     [shell_bg],al
        jmp     .next
; Consume unsupported indexed/RGB operands before interpreting later SGR codes.
.extended:
        cmp     ecx,2
        jb      .done
        mov     edx,[rdi]
        mov     eax,2
        cmp     edx,5
        je      .skip_operands
        cmp     edx,2
        jne     .done
        mov     eax,4
.skip_operands:
        cmp     ecx,eax
        jbe     .done
        lea     rdi,[rdi+rax*4]
        sub     ecx,eax
        jmp     .next

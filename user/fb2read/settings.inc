; Read the original FB2 Reader INI before raw_ptr is reused for the book.
; Keep the loaded KF allocation for the lifetime of this reader instance.
load_reader_settings:
        lea     rsi,[browser_default]
        lea     rdi,[browser_path]
        mov     ecx,browser_default.end-browser_default
        rep movsb
        lea     rsi,[history_default]
        lea     rdi,[history_path]
        mov     ecx,history_default.end-history_default
        rep movsb
        lea     rsi,[day_defaults]
        lea     rdi,[day_colors]
        mov     ecx,5
        rep movsd
        lea     rdi,[ini_path]
        mov     rsi,[raw_ptr]
        mov     edx,65536
        call    load_bounded
        test    rax,rax
        jle     .default
        mov     r12d,eax
        xor     r13d,r13d
.colors:
        mov     rdi,[raw_ptr]
        mov     ecx,r12d
        lea     rsi,[colors_section]
        lea     rdx,[color_keys]
        mov     rdx,[rdx+r13*8]
        call    ini_value
        jc      .next
        call    parse_rgb
        jc      .next
        lea     rdi,[day_colors]
        mov     [rdi+r13*4],eax
.next:
        inc     r13d
        cmp     r13d,5
        jb      .colors
        mov     rdi,[raw_ptr]
        mov     ecx,r12d
        lea     rsi,[paths_section]
        lea     rdx,[browser_key]
        call    ini_value
        jc      .history
        mov     byte [browser_path],0
        cmp     ecx,PROCESS_PATH_BYTES
        jae     .history
        lea     rdi,[browser_path]
        rep movsb
        mov     byte [rdi],0
.history:
        mov     rdi,[raw_ptr]
        mov     ecx,r12d
        lea     rsi,[paths_section]
        lea     rdx,[history_key]
        call    ini_value
        jc      .font_path
        cmp     ecx,PROCESS_PATH_BYTES
        jae     .font_path
        lea     rdi,[history_path]
        rep movsb
        mov     byte [rdi],0
.font_path:
        mov     rdi,[raw_ptr]
        mov     ecx,r12d
        lea     rsi,[paths_section]
        lea     rdx,[font_key]
        call    ini_value
        jc      .default
        test    ecx,ecx
        jz      .default
        cmp     ecx,PROCESS_PATH_BYTES
        jae     .default
        lea     rdi,[dialog_path]
        rep movsb
        mov     byte [rdi],0
        lea     rsi,[dialog_path]
        call    .font
        test    eax,eax
        jnz     .done
.default:
        lea     rsi,[font_path]
.font:
        mov     eax,10
        mov     edi,PROCESS_LOAD_FILE
        syscall
        test    rax,rax
        jle     .bad
        mov     [font_ptr],rax
        cmp     rdx,156
        jb      .release
        mov     [font_bytes],edx
        mov     dword [font_size],16
        call    prepare_font
        test    eax,eax
        jnz     .done
.release:
        mov     eax,10
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,[font_ptr]
        syscall
.bad:
        xor     eax,eax
.done:
        ret

; RSI/ECX are the trimmed value. Accept three decimal byte channels only.
parse_rgb:
        lea     rdi,[rsi+rcx]
        xor     eax,eax
        mov     r8d,3
.channel:
        call    .spaces
        mov     r9,rsi
        xor     edx,edx
.digit:
        cmp     rsi,rdi
        jae     .end
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .end
        imul    edx,10
        add     edx,ecx
        cmp     edx,255
        ja      .bad
        inc     rsi
        jmp     .digit
.end:
        cmp     rsi,r9
        je      .bad
        shl     eax,8
        or      eax,edx
        call    .spaces
        dec     r8d
        jz      .last
        cmp     rsi,rdi
        jae     .bad
        cmp     byte [rsi],','
        jne     .bad
        inc     rsi
        jmp     .channel
.last:
        cmp     rsi,rdi
        jne     .bad
        clc
        ret
.bad:
        stc
        ret
.spaces:
        cmp     rsi,rdi
        jae     .done
        cmp     byte [rsi],' '
        je      .skip
        cmp     byte [rsi],9
        jne     .done
.skip:
        inc     rsi
        jmp     .spaces
.done:
        ret

day_defaults dd 0xf0f0c7,0,0x505050,0x0000ff,0x800080
color_keys dq back_key,text_key,italic_key,link_key,visited_key
back_key db 'back',0
text_key db 'text',0
italic_key db 'italic',0
link_key db 'link',0
visited_key db 'visited',0
colors_section db 'Colors',0
paths_section db 'Paths',0
font_key db 'font',0
ini_path db '/SYS/SETTINGS/FB2READ.INI',0
browser_key db 'browser',0
browser_default db '/SYS/NETWORK/WEBVIEW',0
.end:
history_key db 'history',0
history_default db '/SYS/SETTINGS/FB2_HIST.DAT',0
.end:

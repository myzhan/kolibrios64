; EventSetSmallFont keeps the viewport anchored during reflow.
; APP.INI is shared with other applications. Re-read the latest version
; into private scratch space, never into a live HTTP request or body.
persist_page_font:
        sub     rsp,8192
        lea     rdi,[proxy_ini]
        mov     rsi,rsp
        mov     edx,8192
        call    load_bounded
        cmp     rax,-3
        jne     .read
        xor     eax,eax
.read:
        test    rax,rax
        js      .error
        mov     ecx,eax
        mov     rdi,rsp
        lea     rsi,[proxy_section]
        lea     rdx,[font_key]
        movzx   eax,byte [font_compact]
        lea     r8,[font_values]
        lea     r8,[r8+rax*2]
        mov     r9d,8192
        call    ini_store
        test    eax,eax
        js      .error
        mov     r10d,eax
        mov     rdx,rsp
        lea     rsi,[proxy_ini]
        xor     edi,edi
        mov     eax,11
        syscall
        test    rax,rax
        jns     .done
.error:
        lea     rax,[font_save_error]
        mov     [message],rax
.done:
        add     rsp,8192
        ret
font_values db '0',0,'1',0
font_save_error db 'Cannot save font size to APP.INI.',0

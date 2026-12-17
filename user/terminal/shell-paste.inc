; Queue one complete UTF-8 line from the clipboard. Feed the existing
; console channel without blocking Terminal while Shell echoes the input.
read_paste:
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jz      .done
        lea     esi,[rax-1]
        mov     r8,rdx
        lea     rdx,[paste_buffer]
        mov     r10d,COMMAND_PASTE_BYTES
        call    clipboard_read_snapshot
        test    rax,rax
        jle     .done
        cmp     edx,CLIPBOARD_TEXT
        jne     .done
        lea     rsi,[paste_buffer]
        lea     rdi,[paste_scratch]
        mov     r8d,CLIP_UTF8
        mov     r10d,COMMAND_PASTE_BYTES
        call    clipboard_convert
        jc      .done
        mov     r12d,eax
        lea     rsi,[paste_buffer]
        cmp     byte [rsi+r12-1],0
        jne     .validate
        dec     r12d
        jz      .done
.validate:
        mov     ecx,r12d
        call    utf8_validate
        test    eax,eax
        jnz     .done
        lea     rsi,[paste_buffer]
        mov     ecx,r12d
.scan:
        lodsb
        cmp     al,9
        je      .next
        cmp     al,32
        jb      .done
        cmp     al,127
        je      .done
.next:
        loop    .scan
        mov     dword [paste_offset],0
        mov     [paste_size],r12d
        mov     dword [scroll_rows],0
        mov     byte [redraw],1
.done:
        ret

; EAX = number of input bytes already sent.
send_paste:
        lea     rsi,[paste_buffer]
        add     rsi,rax
        mov     edx,[paste_size]
        sub     edx,eax
        mov     edi,CONSOLE_WRITE
        mov     r10d,CONSOLE_NONBLOCK
        mov     eax,SYS_CONSOLE
        syscall
        cmp     rax,CONSOLE_BUSY
        je      .done
        test    rax,rax
        jle     .discard
        add     [paste_offset],eax
.done:
        ret
.discard:
        mov     dword [paste_size],0
        ret

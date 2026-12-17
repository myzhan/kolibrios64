; RDI = UTF-8 field, R9D = maximum payload bytes. The caller supplies
; paste_buffer and paste_scratch, each COMMAND_PASTE_BYTES bytes.
; EAX = 1 inserted, 0 empty, -1 rejected. Never partially insert text.
paste_line:
        push    r12
        push    r13
        push    r14
        mov     r13,rdi
        mov     r14d,r9d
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
        js      .bad
        jz      .done
        cmp     edx,CLIPBOARD_TEXT
        jne     .bad
        lea     rsi,[paste_buffer]
        lea     rdi,[paste_scratch]
        mov     r8d,CLIP_UTF8
        mov     r10d,COMMAND_PASTE_BYTES
        call    clipboard_convert
        jc      .bad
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
        jnz     .bad
        lea     rsi,[paste_buffer]
        mov     ecx,r12d
.scan:
        lodsb
if defined LINE_PASTE_TABS
        cmp     al,9
        je      .next
end if
        cmp     al,32
        jb      .bad
        cmp     al,127
        je      .bad
.next:
        loop    .scan
        mov     rdi,r13
        mov     r9d,r14d
        mov     ecx,r12d
        call    line_insert_bytes
        jmp     .out
.done:
        xor     eax,eax
        jmp     .out
.bad:
        mov     eax,-1
.out:
        pop     r14
        pop     r13
        pop     r12
        ret

include 'line-insert.inc'

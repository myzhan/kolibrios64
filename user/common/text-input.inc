; SysV. High dword = raw Set 1 code, low dword = Unicode character.
include 'keyboard-layout.inc'
text_key_event:
        mov     edi,SYSTEM_READ_KEY_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        shl     rdx,32
        or      rax,rdx
        ret

; SysV. RDI = UTF-8 bytes, RSI = length excluding the terminator.
text_clip_push:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     r10d,CLIP_UTF8
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        ret

; SysV. RDI points to two consecutive buffers of RSI bytes each. Return
; the exact UTF-8 length, or -1 without touching the caller's edit field.
; The caller supplies clipboard.inc, clipboard-text.inc and utf8.inc.
text_clip_read:
        push    r12
        push    r13
        mov     r12,rdi
        mov     r13,rsi
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .bad
        mov     r8,rdx
        lea     rsi,[rax-1]
        mov     rdx,r12
        mov     r10,r13
        mov     r9,-1
        mov     edi,SYSTEM_CLIP_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .bad
        cmp     rax,r13
        ja      .bad
        cmp     rdx,CLIPBOARD_TEXT
        jne     .bad
        mov     rsi,r12
        lea     rdi,[r12+r13]
        mov     r10,r13
        mov     r8d,CLIP_UTF8
        call    clipboard_convert
        jc      .bad
        ; Legacy producers may include the terminating NUL in the length.
        test    rax,rax
        jz      .bad
        cmp     byte [r12+rax-1],0
        jne     .validate
        dec     rax
        jz      .bad
.validate:
        mov     r13,rax
        mov     ecx,eax
        mov     rsi,r12
        call    utf8_validate
        test    eax,eax
        jnz     .bad
        mov     rax,r13
        jmp     .out
.bad:
        mov     rax,-1
.out:
        pop     r13
        pop     r12
        ret

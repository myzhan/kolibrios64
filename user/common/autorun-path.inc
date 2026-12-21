; Editors use the same precedence as Launcher. RDX initially names the
; native fallback. Leave it alone only if the original path is absent.
resolve_autorun_path:
        push    rsi
        push    rdx
        lea     rdi,[autorun_original]
        xor     esi,esi
        mov     eax,4
        syscall
        pop     rdx
        cmp     rax,-3
        je      .done
        test    rax,rax
        js      .original
        mov     rdi,rax
        mov     eax,6
        syscall
.original:
        lea     rdx,[autorun_original]
.done:
        pop     rsi
        ret
autorun_original db '/SYS/SETTINGS/AUTORUN.DAT',0

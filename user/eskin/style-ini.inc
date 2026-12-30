; ESkin and SkinCfg must agree on the active style file. An empty original
; is intentional. Fall back only on ENOENT, never on a read/size error.
; The caller supplies ini[STYLE_INI_CAP+1] and a writable style_path qword.
STYLE_INI_CAP = 64 * 1024
read_style_ini:
        lea     rdi,[original_ini]
        call    .read
        cmp     rax,-3
        jne     .done
        lea     rdi,[native_ini]
.read:
        mov     [style_path],rdi
        lea     rsi,[ini]
        mov     edx,STYLE_INI_CAP
        jmp     load_bounded
.done:
        ret
original_ini db '/SYS/SETTINGS/SYSTEM.INI',0
native_ini db '/SETTINGS/SYSTEM.INI',0

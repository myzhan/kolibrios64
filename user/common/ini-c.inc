; SysV wrapper for ini_value. Returns zero on missing/oversized values.
; get_setting(section, key, data, bytes, output, capacity)
get_setting:
        xchg    rdi,rdx
        xchg    rsi,rdx
        push    r8
        push    r9
        call    ini_value
        pop     r9
        pop     rdi
        jc      .miss
        cmp     ecx,r9d
        jae     .miss
        rep     movsb
        mov     byte [rdi],0
        mov     eax,1
        ret
.miss:
        xor     eax,eax
        ret

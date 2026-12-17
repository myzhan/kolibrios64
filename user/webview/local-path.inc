; RSI is a terminated local address without the file:// prefix, RDI a
; PROCESS_PATH_BYTES buffer (may be RSI). Return RDI at the NUL, CF on error.
; A native filename from Files may itself contain '%' or '#'. Prefer a
; literal match before interpreting URI punctuation. Do not decode twice.
local_file_path:
        push    rdi
        call    local_decode_path
        pop     rdx
        jc      .bad
        ; Upstream documents use /hd0/1 for their boot volume. Keep a
        ; native directory with that name authoritative when it exists.
        mov     ecx,6
        mov     eax,[rdx]
        or      eax,0x00202000
        cmp     eax,'/hd0'
        jne     .kolibri
        cmp     word [rdx+4],'/1'
        jne     .done
        cmp     byte [rdx+6],'/'
        jne     .done
        jmp     .probe
.kolibri:
        mov     ecx,10
        mov     rax, '/kolibri'
        cmp     qword [rdx],rax
        jne     .done
        cmp     word [rdx+8],'os'
        jne     .done
        cmp     byte [rdx+10],'/'
        jne     .done
.probe:
        push    rcx
        push    rdx
        push    rdi
        mov     rdi,rdx
        lea     rsi,[img_stat]
        mov     eax,8
        syscall
        pop     rdi
        pop     rdx
        pop     rcx
        test    rax,rax
        jz      .done
        lea     rsi,[rdx+rcx]
        mov     rcx,rdi
        sub     rcx,rsi
        inc     rcx
        mov     rdi,rdx
        rep movsb
        dec     rdi
.done:
        clc
        ret
.bad:
        stc
        ret

local_decode_path:
        mov     r8,rdi
        mov     r9,rsi
        cmp     byte [rsi],'/'
        je      .scan
        cmp     word [rsi+1],':/'
        jne     .bad
.scan:
        lodsb
        test    al,al
        jz      .decode
        cmp     al,'%'
        je      .literal
        cmp     al,'#'
        jne     .scan
.literal:
        push    r8
        push    r9
        mov     rdi,r9
        lea     rsi,[img_stat]
        mov     eax,8
        syscall
        pop     r9
        pop     r8
        test    rax,rax
        jnz     .decode
        mov     rsi,r9
        mov     rdi,r8
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        add     rdi,rax
        clc
        ret
.decode:
        mov     rsi,r9
        mov     rdi,r8
.next:
        lodsb
        test    al,al
        jz      .normalize
        cmp     al,'#'
        je      .normalize
        cmp     al,'?'
        je      .normalize
        cmp     al,'%'
        jne     .byte
        movzx   eax,byte [rsi]
        call    hex_digit
        jc      .percent
        mov     edx,eax
        shl     edx,4
        movzx   eax,byte [rsi+1]
        call    hex_digit
        jc      .percent
        or      eax,edx
        cmp     al,32
        jb      .bad
        cmp     al,'/'
        je      .bad
        cmp     al,92
        je      .bad
        cmp     al,':'
        je      .bad
        add     rsi,2
        jmp     .byte
.percent:
        mov     al,'%'
.byte:
        stosb
        jmp     .next
.normalize:
        mov     byte [rdi],0
        ; Collapse slash and dot segments in place without crossing the root.
        cmp     byte [r8],'/'
        je      .root
        add     r8,2
.root:
        inc     r8
        mov     rsi,r8
        mov     rdi,r8
.segment:
        lodsb
        test    al,al
        jz      .end
        cmp     al,'/'
        je      .segment
        cmp     al,'.'
        jne     .name
        cmp     byte [rsi],0
        je      .end
        cmp     byte [rsi],'/'
        je      .segment
        cmp     byte [rsi],'.'
        jne     .name
        cmp     byte [rsi+1],0
        je      .parent
        cmp     byte [rsi+1],'/'
        jne     .name
.parent:
        inc     rsi
.rewind:
        cmp     rdi,r8
        je      .segment
        dec     rdi
        cmp     byte [rdi],'/'
        jne     .rewind
        jmp     .segment
.name:
        cmp     rdi,r8
        je      .copy
        mov     byte [rdi],'/'
        inc     rdi
.copy:
        stosb
        lodsb
        cmp     al,'/'
        je      .segment
        test    al,al
        jnz     .copy
.end:
        mov     byte [rdi],0
        clc
        ret
.bad:
        stc
        ret

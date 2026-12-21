; RDI/ECX = INI byte span, RSI = section, RDX = key (terminated ASCII).
; Return RSI/ECX = trimmed value, CF clear on a match. Input may contain a
; UTF-8 BOM, blank lines, semicolon/hash comments, CRLF, LF or CR line ends.
; On a miss R8 is the insertion point in an existing section, or zero.
; For ordered enumeration, set RDX=0. On success R10/R11 holds the
; trimmed key span, RSI/ECX the value, and RDX the next line. Continue
; at that line with RSI=RDX=0 to stop at the next section.
if defined INI_ENUM_SECTIONS
; RDI/ECX = remaining bytes. On success RSI/ECX = trimmed section
; name, RDX = continuation pointer. Carry set at end of input.
ini_next_section:
        mov     rsi,-1
        xor     edx,edx
end if
ini_value:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12, rdi
        lea     r13, [rdi+rcx]
        mov     r14, rsi
        mov     r15, rdx
        xor     ebp, ebp
        xor     r11d, r11d
        test    r14, r14
        jnz     .start
        inc     ebp
        jmp     .line
.start:
        cmp     ecx, 3
        jb      .line
        cmp     word [r12], 0xbbef
        jne     .line
        cmp     byte [r12+2], 0xbf
        jne     .line
        add     r12, 3
.line:
        cmp     r12, r13
        jae     .missing
        mov     r8, r12
.end_line:
        cmp     r12, r13
        jae     .span
        mov     al, [r12]
        cmp     al, 13
        je      .span
        cmp     al, 10
        je      .span
        inc     r12
        jmp     .end_line
.span:
        mov     r9, r12
        cmp     r12, r13
        jae     .trim
        inc     r12
.trim:
        call    .strip
        cmp     r8, r9
        jae     .line
        mov     al, [r8]
        cmp     al, '['
        je      .section
        test    ebp, ebp
        jz      .line
        cmp     al, ';'
        je      .line
        cmp     al, '#'
        je      .line
        mov     rbx, r9
        mov     r10, r8
.equal:
        cmp     r10, rbx
        jae     .line
        cmp     byte [r10], '='
        je      .key
        inc     r10
        jmp     .equal
.key:
        mov     r9, r10
        call    .strip
        test    r15, r15
        jz      .pair
        mov     rdi, r15
        call    .matches
        jne     .line
        lea     r8, [r10+1]
        jmp     .value
.pair:
        mov     r11, r9
        sub     r11, r8
        jz      .line
        mov     rax, r8
        lea     r8, [r10+1]
        mov     r10, rax
        mov     rdx, r12
.value:
        mov     r9, rbx
        call    .strip
        mov     rsi, r8
        mov     rcx, r9
        sub     rcx, r8
        clc
        jmp     .return
.section:
        test    r14, r14
        jz      .missing
        test    ebp, ebp
        cmovnz  r11, r8
        xor     ebp, ebp
        cmp     byte [r9-1], ']'
        jne     .line
        inc     r8
        dec     r9
        call    .strip
if defined INI_ENUM_SECTIONS
        cmp     r14,-1
        jne     .match_section
        cmp     r8,r9
        jae     .line
        mov     rdx,r12
        mov     rsi,r8
        mov     rcx,r9
        sub     rcx,r8
        clc
        jmp     .return
.match_section:
end if
        mov     rdi, r14
        call    .matches
        sete    bpl
        jmp     .line
.strip:
        cmp     r8, r9
        jae     .stripped
        cmp     byte [r8], 32
        ja      .right
        inc     r8
        jmp     .strip
.right:
        cmp     byte [r9-1], 32
        ja      .stripped
        dec     r9
        cmp     r9, r8
        ja      .right
.stripped:
        ret
.matches:
        mov     rsi, r8
.compare:
        cmp     rsi, r9
        jae     .matched
        lodsb
        mov     dl, [rdi]
        inc     rdi
        cmp     al, dl
        je      .compare
        or      al, 32
        or      dl, 32
        cmp     al, 'a'
        jb      .different
        cmp     al, 'z'
        ja      .different
        cmp     al, dl
        je      .compare
.different:
        mov     eax, 1
        test    eax, eax
        ret
.matched:
        cmp     byte [rdi], 0
        ret
.missing:
        test    ebp, ebp
        cmovnz  r11, r13
        mov     r8, r11
        xor     esi, esi
        xor     ecx, ecx
        stc
.return:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

; Index lines by byte offset so a long book can scroll and seek without
; re-reading its FAT chain. A word longer than a line breaks at a character.
reflow:
        mov     rsi, [text_ptr]
        mov     rdi, [style_ptr]
        mov     r8, [lines_ptr]
        lea     r9, [widths]
        xor     ebx, ebx                 ; cursor
        xor     ebp, ebp                 ; line count
.line:
        cmp     ebx, [length]
        jae     .done
        cmp     ebp, LINE_MAX
        jae     .bad
        mov     [r8+rbp*4], ebx
        inc     ebp
        mov     r10d, ebx
        mov     r11d, -1                 ; most recent break after a space
        mov     ecx, LEFT_X
        test    ebx, ebx
        jz      .indent
        cmp     byte [rsi+rbx-1], 10
        jne     .char
.indent:
        test    byte [rdi+rbx], TITLE
        jnz     .char
        add     ecx, 30
.char:
        cmp     ebx, [length]
        jae     .done
        movzx   eax, byte [rsi+rbx]
        cmp     al, 10
        je      .newline
        movzx   edx, byte [r9+rax]
        test    byte [rdi+rbx], BOLD
        jz      .extent
        inc     edx
.extent:
        add     ecx, edx
        cmp     ecx, RIGHT_X-6
        ja      .wrap
        inc     ebx
        cmp     al, 32
        cmove   r11d, ebx
        jmp     .char
.wrap:
        cmp     r11d, r10d
        cmovg   ebx, r11d
        jmp     .line
.newline:
        inc     ebx
        jmp     .line
.done:
        mov     [line_count], ebp
        mov     eax, 1
        ret
.bad:
        xor     eax, eax
        ret

clamp_line:
        xor     edx, edx
        mov     ecx, [line_count]
        sub     ecx, [visible]
        cmovs   ecx, edx
        cmp     eax, ecx
        cmova   eax, ecx
        ret

; EAX offset -> line, by binary search over monotonic start offsets.
line_for_offset:
        xor     ecx, ecx
        mov     edx, [line_count]
        mov     r8, [lines_ptr]
.loop:
        lea     edi, [rcx+1]
        cmp     edi, edx
        jae     .done
        lea     esi, [rcx+rdx]
        shr     esi, 1
        cmp     [r8+rsi*4], eax
        ja      .lower
        mov     ecx, esi
        jmp     .loop
.lower:
        mov     edx, esi
        jmp     .loop
.done:
        mov     eax, ecx
        jmp     clamp_line

; EAX text offset. Remember the prior document location when it changes.
jump_offset:
        call    line_for_offset
        cmp     eax, [first_line]
        je      .done
        push    rax
        lea     rdi, [back_stack]
        lea     rsi, [back_count]
        call    push_location
        pop     rax
        mov     [first_line], eax
        mov     dword [forward_count], 0
.done:
        ret

push_location:
        mov     edx, [rsi]
        cmp     edx, 64
        jb      .append
        push    rsi
        push    rdi
        lea     rsi, [rdi+4]
        mov     ecx, 63
        rep     movsd
        pop     rdi
        pop     rsi
        dec     edx
.append:
        mov     eax, [first_line]
        mov     r8, [lines_ptr]
        mov     eax, [r8+rax*4]
        mov     [rdi+rdx*4], eax
        inc     edx
        mov     [rsi], edx
        ret

; RDI stack, RSI count to pop. RDX/RCX destination stack and count.
history_move:
        mov     eax, [rsi]
        test    eax, eax
        jz      .done
        dec     eax
        mov     [rsi], eax
        mov     eax, [rdi+rax*4]
        push    rax
        mov     rdi, rdx
        mov     rsi, rcx
        call    push_location
        pop     rax
        call    line_for_offset
        mov     [first_line], eax
.done:
        ret

; EDX selected directory/title index -> EDX first visible list index.
list_top:
        push    rax
        xor     eax, eax
        inc     edx
        sub     edx, [visible]
        cmovs   edx, eax
        pop     rax
        ret

; Starting offset in EAX, signed step in ECX. Fold ASCII and Russian case.
find_text:
        mov     r8d, ecx
        mov     r9d, [search_len]
        test    r9d, r9d
        jz      .done
        mov     r10d, [length]
        sub     r10d, r9d
        jb      .missing
        mov     ecx, eax
        mov     rsi, [text_ptr]
        lea     rdi, [search_word]
.candidate:
        cmp     ecx, r10d
        ja      .missing
        lea     r11, [rsi+rcx]
        xor     edx, edx
.char:
        movzx   eax, byte [r11+rdx]
        call    fold_char
        mov     ebx, eax
        movzx   eax, byte [rdi+rdx]
        call    fold_char
        cmp     ebx, eax
        jne     .more
        inc     edx
        cmp     edx, r9d
        jb      .char
        mov     [match_pos], ecx
        mov     dword [query_active], 1
        mov     eax, ecx
        jmp     jump_offset
.more:
        add     ecx, r8d
        jmp     .candidate
.missing:
        mov     dword [query_active], 2
.done:
        ret

fold_char:
        cmp     al, 'A'
        jb      .done
        cmp     al, 'Z'
        jbe     .lower
        cmp     al, 0xc0
        jb      .done
        cmp     al, 0xdf
        ja      .done
.lower:
        add     al, 32
.done:
        ret

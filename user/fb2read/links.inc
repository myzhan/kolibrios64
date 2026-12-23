; Parse quoted XML attributes. Keep id/href spans in the already bounded file
; and resolve against full names, including forward references in note bodies.
read_attributes:
.next:
        call    skip_ws
        cmp     rsi, r15
        jae     .bad
        cmp     byte [rsi], '>'
        je      .end
        cmp     byte [rsi], '/'
        je      .empty
        mov     r8, rsi
.name:
        cmp     rsi, r15
        jae     .bad
        mov     al, [rsi]
        cmp     al, '='
        je      .equals
        cmp     al, 32
        jbe     .equals
        cmp     al, '/'
        je      .bad
        cmp     al, '>'
        je      .bad
        cmp     al, '<'
        je      .bad
        cmp     al, ':'
        jne     .name_char
        lea     r8, [rsi+1]
.name_char:
        inc     rsi
        jmp     .name
.equals:
        mov     r9, rsi
        sub     r9, r8
        jz      .bad
        call    skip_ws
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, '='
        jne     .bad
        call    skip_ws
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, 34
        je      .start
        cmp     al, 39
        jne     .bad
.start:
        mov     dl, al
        mov     r10, rsi
.value:
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, '<'
        je      .bad
        cmp     al, dl
        jne     .value
        cmp     dword [sink], 1
        jne     .next
        lea     r11, [rsi-1]
        sub     r11, r10
        jz      .next
        cmp     r9d, 2
        jne     .href
        cmp     word [r8], 'id'
        jne     .next
        mov     ecx, [anchor_count]
        cmp     ecx, MAX_LINKS
        jae     .next
        inc     dword [anchor_count]
        shl     ecx, 4
        lea     rdi, [anchors]
        add     rdi, rcx
        jmp     .store
.href:
        cmp     r9d, 4
        jne     .next
        cmp     dword [r8], 'href'
        jne     .next
        cmp     byte [r10], '#'
        jne     .next
        inc     r10
        dec     r11
        jz      .next
        mov     eax, [depth]
        dec     eax
        lea     rdi, [stack_kind]
        cmp     dword [rdi+rax*4], TAG_LINK
        jne     .next
        mov     ecx, [link_count]
        cmp     ecx, MAX_LINKS
        jae     .next
        inc     dword [link_count]
        lea     rdi, [stack_link]
        lea     edx, [rcx+1]
        mov     [rdi+rax*4], edx
        imul    ecx, 24
        lea     rdi, [links]
        add     rdi, rcx
.store:
        mov     [rdi], r10
        mov     [rdi+8], r11d
        mov     eax, [length]
        mov     [rdi+12], eax
        jmp     .next
.end:
        inc     rsi
        xor     eax, eax
        ret
.empty:
        inc     rsi
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, '>'
        jne     .bad
        mov     eax, 1
        clc
        ret
.bad:
        stc
        ret

; A visible line needs one hit-test record regardless of its number of links.
record_line:
        mov     eax, [hit_count]
        cmp     eax, MAX_HITS
        jae     .done
        inc     dword [hit_count]
        shl     eax, 4
        lea     rdi, [hit_boxes]
        add     rdi, rax
        mov     [rdi], r14d
        mov     [rdi+4], r15d
        mov     [rdi+8], r12d
        mov     [rdi+12], r13d
.done:
        ret

; ECX/EAX client x/y. Locate the character with the layout's exact metrics.
follow_link:
        mov     edx, [hit_count]
        lea     rdi, [hit_boxes]
.hit:
        test    edx, edx
        jz      .done
        mov     r8d, eax
        sub     r8d, [rdi+4]
        cmp     r8d, [font_height]
        jb      .line
        add     rdi, 16
        dec     edx
        jmp     .hit
.line:
        sub     ecx, [rdi]
        jb      .done
        mov     eax, [rdi+8]
        mov     edx, [rdi+12]
        mov     r8, [text_ptr]
        mov     r9, [style_ptr]
        lea     r10, [widths]
.glyph:
        cmp     eax, edx
        jae     .done
        movzx   ebx, byte [r8+rax]
        cmp     bl, 10
        je      .done
        movzx   ebx, byte [r10+rbx]
        movzx   esi, byte [r9+rax]
        and     esi, BOLD
        add     ebx, esi
        sub     ecx, ebx
        jb      .find_link
        inc     eax
        jmp     .glyph
.find_link:
        test    byte [r9+rax], LINK
        jz      .done
        lea     r12, [links]
        mov     edx, [link_count]
.link:
        test    edx, edx
        jz      .done
        cmp     eax, [r12+12]
        jb      .done
        cmp     eax, [r12+16]
        jb      .find_id
        add     r12, 24
        dec     edx
        jmp     .link
.find_id:
        lea     r13, [anchors]
        mov     edx, [anchor_count]
.anchor:
        test    edx, edx
        jz      .done
        mov     ecx, [r12+8]
        cmp     ecx, [r13+8]
        jne     .next
        mov     rsi, [r12]
        mov     rdi, [r13]
        repe cmpsb
        je      .found
.next:
        add     r13, 16
        dec     edx
        jmp     .anchor
.found:
        call    mark_visited
        mov     eax, [r13+12]
        jmp     jump_offset
.done:
        ret

mark_visited:
        mov     eax, [r12+12]
        mov     ecx, [r12+16]
        sub     ecx, eax
        jz      .done
        mov     rdi, [style_ptr]
        add     rdi, rax
.mark:
        or      byte [rdi], VISITED
        inc     rdi
        loop    .mark
.done:
        ret

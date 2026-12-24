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
        ; Only web URLs may leave the reader. File paths and arbitrary
        ; commands from a document never reach the process loader.
        xor     ebx,ebx
        cmp     byte [r10], '#'
        je      .local
        cmp     r11d,8
        jb      .next
        mov     eax,[r10]
        or      eax,0x20202020
        cmp     eax,'http'
        jne     .next
        lea     rdi,[r10+4]
        mov     al,[rdi]
        or      al,32
        cmp     al,'s'
        jne     .scheme
        cmp     r11d,9
        jb      .next
        inc     rdi
.scheme:
        cmp     byte [rdi],':'
        jne     .next
        cmp     word [rdi+1],'//'
        jne     .next
        cmp     byte [rdi+3],'/'
        je      .next
        mov     ebx,1
        jmp     .target
.local:
        inc     r10
        dec     r11
        jz      .next
.target:
        mov     eax, [depth]
        dec     eax
        lea     rdi, [stack_kind]
        cmp     dword [rdi+rax*4], TAG_LINK
        jne     .next
        lea     rdi,[stack_link]
        cmp     dword [rdi+rax*4],0      ; one href per anchor
        jne     .bad
        mov     ecx, [link_count]
        cmp     ecx, MAX_LINKS
        jae     .next
        inc     dword [link_count]
        lea     edx, [rcx+1]
        mov     [rdi+rax*4], edx
        imul    ecx, 24
        lea     rdi, [links]
        add     rdi, rcx
        ; Keep existing FBH1 internal-link indices. External links use
        ; the opposite end of the same bitmap, in document order.
        mov     eax,[external_count]
        test    ebx,ebx
        jz      .internal
        inc     dword [external_count]
        xor     eax,MAX_LINKS-1
        jmp     .index
.internal:
        neg     eax
        add     eax,[link_count]
        dec     eax
.index:
        mov     [rdi+20],ax
        mov     [rdi+22],bl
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
        cmp     byte [r12+22],0
        jne     open_browser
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
        call    visit_target
        mov     eax, [r13+12]
        jmp     jump_offset
.done:
        ret

; Like DOM.setVisited, update every reference to the same destination.
; Compare exact bounded href spans and keep local and web targets separate.
visit_target:
        mov     r8,r12
        mov     r9d,[link_count]
        lea     r12,[links]
.next:
        mov     al,[r8+22]
        cmp     al,[r12+22]
        jne     .skip
        mov     ecx,[r8+8]
        cmp     ecx,[r12+8]
        jne     .skip
        mov     rsi,[r8]
        mov     rdi,[r12]
        repe cmpsb
        jne     .skip
        call    mark_visited
.skip:
        add     r12,24
        dec     r9d
        jnz     .next
        ret

mark_visited:
        mov     eax, [r12+12]
        mov     ecx, [r12+16]
        sub     ecx, eax
        jbe     .done
        mov     rdi, [style_ptr]
        add     rdi, rax
.mark:
        or      byte [rdi], VISITED
        inc     rdi
        loop    .mark
.done:
        ret

; Pass a single bounded URL argument to the configured browser. Decode
; XML escapes in query strings, keeping raw UTF-8 and percent escapes.
open_browser:
        cmp     byte [browser_path],0
        je      .done
        mov     rsi,[r12]
        mov     r15d,[r12+8]
        add     r15,rsi
        lea     rdi,[browser_url]
        lea     r14,[browser_url+PROCESS_ARGUMENT_BYTES-1]
.copy:
        cmp     rsi,r15
        jae     .launch
        cmp     rdi,r14
        jae     .done
        lodsb
        cmp     al,'&'
        jne     .check
        dec     rsi
        push    rdi
        call    entity
        pop     rdi
        jc      .done
        cmp     eax,127
        jae     .done
.check:
        cmp     al,33
        jb      .done
        cmp     al,127
        je      .done
        stosb
        jmp     .copy
.launch:
        mov     byte [rdi],0
        mov     eax,10
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[browser_path]
        lea     rdx,[browser_url]
        syscall
        test    rax,rax
        jg      visit_target
.done:
        ret

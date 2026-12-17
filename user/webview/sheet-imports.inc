; Parse the import prelude before string masking in parse_sheet. CSS URLs
; are literal bytes, not HTML attributes. Save them before wire is reused.
; RSI..R8 input, returned span starts at the remaining rules.
sheet_imports:
        mov     r12,rsi
        mov     r13,r8
        xor     r15d,r15d
        mov     r14d,1
        mov     eax,[sheet_parent]
        cmp     eax,-1
        je      .next
        imul    eax,SL_BYTES
        lea     rdi,[sheet_list]
        add     r14d,[rdi+rax+sl_level]
.next:
        call    .space
        mov     rbx,r12
        lea     rax,[r12+8]
        cmp     rax,r13
        ja      .done
        mov     rax,[r12]
        mov     rdx,0x2020202020202000
        or      rax,rdx
        cmp     al,'@'
        jne     .done
        mov     rdx,'@charset'
        cmp     rax,rdx
        je      .charset
        shl     rax,8
        shr     rax,8
        mov     rdx,'@import'
        cmp     rax,rdx
        jne     .done
        add     r12,7
        call    .space
        xor     r9d,r9d
        lea     rax,[r12+4]
        cmp     rax,r13
        ja      .address
        mov     eax,[r12]
        or      eax,0x202020
        cmp     eax,'url('
        jne     .address
        mov     r9d,1
        add     r12,4
        call    .space
.address:
        cmp     r12,r13
        jae     .done
        mov     dl,[r12]
        cmp     dl,39
        je      .quote
        cmp     dl,'"'
        je      .quote
        test    r9d,r9d
        jz      .done
        xor     edx,edx
        jmp     .start
.quote:
        inc     r12
.start:
        mov     r10,r12
.scan:
        cmp     r12,r13
        jae     .done
        mov     al,[r12]
        test    al,al
        jz      .done
        cmp     al,92
        je      .done
        test    dl,dl
        jz      .bare
        cmp     al,dl
        je      .end
        jmp     .advance
.bare:
        cmp     al,')'
        je      .end
        cmp     al,32
        jbe     .end
.advance:
        inc     r12
        jmp     .scan
.end:
        mov     r11,r12
        sub     r11,r10
        test    dl,dl
        jz      .paren
        inc     r12
.paren:
        test    r9d,r9d
        jz      .media
        call    .space
        cmp     r12,r13
        jae     .done
        cmp     byte [r12],')'
        jne     .done
        inc     r12
.media:
        call    .space
        mov     rsi,r12
.terminator:
        cmp     r12,r13
        jae     .done
        mov     al,[r12]
        inc     r12
        cmp     al,'{'
        je      .done
        cmp     al,';'
        jne     .terminator
        test    r11d,r11d
        jz      .next
        cmp     r11d,URL_MAX
        ja      .next
        cmp     r14d,6
        ja      .next
        cmp     dword [sheet_links],CSS_LINKS
        jae     .next
        lea     rcx,[r12-1]
        sub     rcx,rsi
        push    r10
        push    r11
        call    sheet_media_query
        pop     r11
        pop     r10
        jc      .next
        mov     eax,[sheet_links]
        imul    edi,eax,SL_BYTES
        lea     rsi,[sheet_list]
        add     rdi,rsi
        mov     dword [rdi+sl_size],0
        mov     [rdi+sl_owner],eax
        mov     dword [rdi+sl_remote],0
        mov     edx,[sheet_parent]
        mov     [rdi+sl_parent],edx
        mov     [rdi+sl_level],r14d
        ; High 32 bits identify the HTML position. Each import level
        ; replaces five 1 bits with a sibling index, before its parent.
        imul    ecx,r14d,-5
        add     ecx,32
        mov     edx,31
        sub     edx,r15d
        shl     edx,cl
        mov     rsi,[sheet_order]
        sub     rsi,rdx
        mov     [rdi+sl_order],rsi
        imul    eax,URL_MAX+1
        lea     rdi,[sheet_addresses]
        add     rdi,rax
        mov     rsi,r10
        mov     ecx,r11d
        rep movsb
        mov     byte [rdi],0
        inc     dword [sheet_links]
        inc     r15d
        jmp     .next
.charset:
        add     r12,8
.charset_end:
        cmp     r12,r13
        jae     .done
        mov     al,[r12]
        inc     r12
        cmp     al,';'
        jne     .charset_end
        jmp     .next
.done:
        mov     rsi,rbx
        mov     r8,r13
        ret
.space:
        cmp     r12,r13
        jae     .return
        cmp     byte [r12],32
        ja      .comment
        inc     r12
        jmp     .space
.comment:
        lea     rax,[r12+2]
        cmp     rax,r13
        ja      .return
        cmp     word [r12],'/*'
        jne     .return
        add     r12,2
.skip:
        lea     rax,[r12+2]
        cmp     rax,r13
        ja      .return
        cmp     word [r12],'*/'
        je      .after
        inc     r12
        jmp     .skip
.after:
        add     r12,2
        jmp     .space
.return:
        ret

; Cache the resolved target. Do not follow an ancestor again, even if
; the reference adds a fragment. Pending identical requests can be shared.
remember_sheet_target:
        mov     r10d,eax
        imul    edi,eax,URL_MAX+1
        lea     rdx,[sheet_addresses]
        add     rdi,rdx
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     rsi,rdi
        imul    eax,r10d,SL_BYTES
        lea     r9,[sheet_list]
        add     r9,rax
        mov     edx,[r9+sl_parent]
.ancestor:
        cmp     edx,-1
        je      .pending
        call    .equal
        je      .reject
        imul    edi,edx,SL_BYTES
        lea     rax,[sheet_list]
        mov     edx,[rax+rdi+sl_parent]
        jmp     .ancestor
.pending:
        mov     edx,[sheet_next]
.find:
        cmp     edx,r10d
        jae     .keep
        imul    edi,edx,SL_BYTES
        lea     rax,[sheet_list]
        cmp     dword [rax+rdi+sl_remote],0
        je      .advance
        call    .equal
        je      .share
.advance:
        inc     edx
        jmp     .find
.share:
        mov     [r9+sl_owner],edx
.reject:
        stc
        ret
.keep:
        clc
        ret
.equal:
        imul    edi,edx,URL_MAX+1
        lea     rax,[sheet_addresses]
        add     rdi,rax
        xor     ecx,ecx
.char:
        mov     al,[rsi+rcx]
        cmp     al,'#'
        jne     .other
        xor     al,al
.other:
        mov     ah,[rdi+rcx]
        cmp     ah,'#'
        jne     .compare
        xor     ah,ah
.compare:
        cmp     al,ah
        jne     .return
        inc     ecx
        test    al,al
        jnz     .char
.return:
        ret

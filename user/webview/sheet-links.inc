; Keep references in the immutable HTML until the document base is known.
; Equal href spans share one transfer but participate at every source slot.
queue_sheet:
        cmp     byte [css_hidden],0
        jne     .out
        cmp     dword [sheet_links],CSS_LINKS
        jae     .out
        call    sheet_media_matches
        jc      .out
        lea     rsi,[sheet_disabled]
        call    attribute
        jnc     .out
        lea     rsi,[sheet_type]
        call    attribute
        jc      .rel
        test    ecx,ecx
        jz      .rel
        lea     rdi,[sheet_css]
        call    style_word_equals
        jne     .out
.rel:
        lea     rsi,[sheet_rel]
        call    attribute
        jc      .out
        lea     r9,[rsi+rcx]
        xor     r10d,r10d
.token:
        cmp     rsi,r9
        jae     .check
        cmp     byte [rsi],32
        ja      .start
        inc     rsi
        jmp     .token
.start:
        mov     r11,rsi
.end:
        inc     r11
        cmp     r11,r9
        jae     .compare
        cmp     byte [r11],32
        ja      .end
.compare:
        mov     rcx,r11
        sub     rcx,rsi
        lea     rdi,[sheet_alternate]
        call    style_word_equals
        je      .out
        lea     rdi,[sheet_stylesheet]
        call    style_word_equals
        jne     .advance
        inc     r10d
.advance:
        mov     rsi,r11
        jmp     .token
.check:
        test    r10d,r10d
        jz      .out
        lea     rsi,[attr_href]
        call    attribute
        jc      .out
.trim:
        test    ecx,ecx
        jz      .out
        cmp     byte [rsi],32
        ja      .right
        inc     rsi
        dec     ecx
        jmp     .trim
.right:
        cmp     byte [rsi+rcx-1],32
        ja      .store
        dec     ecx
        jmp     .trim
.store:
        cmp     ecx,URL_MAX
        ja      .out
        mov     eax,[sheet_links]
        mov     edx,eax
        imul    eax,SL_BYTES
        lea     r8,[sheet_list]
        lea     r9,[r8+rax]
        sub     rsi,[raw]
        mov     [r9+sl_offset],esi
        mov     dword [r9+sl_order+4],esi
        mov     dword [r9+sl_order],-1
        mov     dword [r9+sl_parent],-1
        mov     dword [r9+sl_level],0
        mov     [r9+sl_size],ecx
        mov     dword [r9+sl_remote],0
.duplicate:
        cmp     r8,r9
        jae     .owner
        mov     ecx,[r9+sl_size]
        cmp     ecx,[r8+sl_size]
        jne     .next
        mov     esi,[r9+sl_offset]
        mov     edi,[r8+sl_offset]
        add     rsi,[raw]
        add     rdi,[raw]
        repe cmpsb
        jne     .next
        mov     edx,[r8+sl_owner]
        jmp     .owner
.next:
        add     r8,SL_BYTES
        jmp     .duplicate
.owner:
        mov     [r9+sl_owner],edx
        inc     dword [sheet_links]
.out:
        ret

sheet_media_matches:
        lea     rsi,[sheet_media]
        call    attribute
        jc      .yes
        jmp     sheet_media_query
.yes:
        clc
        ret

; EAX = link index. Return the absolute target in RSI, CF on invalid
; references or duplicate slots. Network documents cannot select local files.
sheet_target:
        mov     edx,eax
        imul    edx,SL_BYTES
        lea     rdi,[sheet_list]
        add     rdi,rdx
        cmp     eax,[rdi+sl_owner]
        jne     .bad
        cmp     dword [rdi+sl_size],0
        je      .import
        mov     esi,[rdi+sl_offset]
        add     rsi,[raw]
        mov     ecx,[rdi+sl_size]
        lea     rdi,[reference]
        mov     eax,URL_MAX
        call    decode_attribute_text
        test    eax,eax
        jle     .bad
        lea     rsi,[reference]
        jmp     resolve_link_target
.import:
        mov     edx,[rdi+sl_parent]
        imul    eax,URL_MAX+1
        lea     rsi,[sheet_addresses]
        add     rsi,rax
        push    rdx
        lea     rdi,[reference]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        pop     rdx
        lea     rsi,[reference]
        cmp     edx,-1
        je      resolve_link_target
        imul    edx,URL_MAX+1
        lea     r11,[sheet_addresses]
        add     r11,rdx
        jmp     resolve_against_base
.bad:
        stc
        ret

; EAX = owner index, RSI = buffer, EDX = exact byte length.
sheet_import:
        test    edx,edx
        jz      .out
        cmp     edx,3
        jb      .ready
        cmp     word [rsi],0xbbef
        jne     .ready
        cmp     byte [rsi+2],0xbf
        jne     .ready
        add     rsi,3
        sub     edx,3
.ready:
        lea     r8,[rsi+rdx]
        mov     ecx,eax
.next:
        cmp     ecx,[sheet_links]
        jae     .out
        mov     edi,ecx
        imul    edi,SL_BYTES
        lea     rdx,[sheet_list]
        add     rdi,rdx
        cmp     [rdi+sl_owner],eax
        jne     .skip
        mov     rdx,[rdi+sl_order]
        mov     [sheet_order],rdx
        mov     [sheet_parent],ecx
        push    rax
        push    rcx
        push    rsi
        push    r8
        cmp     eax,ecx
        je      .parse
        ; Aliases also need the final address for nested relative imports.
        imul    edi,ecx,URL_MAX+1
        imul    esi,eax,URL_MAX+1
        lea     rdx,[sheet_addresses]
        add     rdi,rdx
        add     rsi,rdx
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     r8,[rsp]
        mov     rsi,[rsp+8]
.parse:
        mov     eax,[sheet_parent]
        lea     rdi,[bg_ranges]
        mov     edx,[sheet_used]
        mov     [rdi+rax*8],edx
        push    rax
        call    parse_sheet
        pop     rax
        lea     rdi,[bg_ranges]
        mov     edx,[sheet_used]
        mov     [rdi+rax*8+4],edx
        pop     r8
        pop     rsi
        pop     rcx
        pop     rax
.skip:
        inc     ecx
        jmp     .next
.out:
        ret

sheet_disabled db 'disabled',0
sheet_type db 'type',0
sheet_css db 'text/css',0
sheet_rel db 'rel',0
sheet_stylesheet db 'stylesheet',0
sheet_alternate db 'alternate',0

include 'sheet-media.inc'

include 'sheet-imports.inc'

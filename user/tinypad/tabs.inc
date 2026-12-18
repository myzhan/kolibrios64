; The live document occupies a fixed working buffer. Each inactive tab
; owns a snapshot of the document, including caret, selection and search.
tab_new:
        cmp     dword [tab_count], TAB_LIMIT
        jae     .full
        call    tab_store
        mov     eax, [tab_count]
        inc     dword [tab_count]
        mov     [tab_active], eax
        lea     rdi, [document]
        xor     eax, eax
        mov     ecx, DOC_BYTES / 8
        rep     stosq
        mov     byte [doc_codec], CLIP_CP866
        call    tab_show_active
        clc
        ret
.full:
        lea     rax, [tabs_full]
        mov     [message], rax
        stc
        ret

tab_store:
        mov     eax, [tab_active]
        call    tab_address
        mov     rdi, rax
        lea     rsi, [document]
        mov     ecx, DOC_BYTES / 8
        rep     movsq
        ret

; Activate the tab in EAX. Provisional modal input belongs to the window.
tab_switch:
        cmp     eax, [tab_active]
        je      .done
        push    rax
        call    tab_store
        pop     rax
        jmp     tab_restore
.done:
        ret

tab_restore:
        mov     [tab_active], eax
        call    tab_address
        mov     rsi, rax
        lea     rdi, [document]
        mov     ecx, DOC_BYTES / 8
        rep     movsq
        mov     byte [dragging], 0
        jmp     tab_show_active

tab_address:
        imul    eax, DOC_BYTES
        lea     rdx, [tab_documents]
        add     rax, rdx
        ret

tab_show_active:
        mov     eax, [tab_active]
        mov     ecx, [tab_first]
        cmp     eax, ecx
        cmovb   ecx, eax
        lea     edx, [rax - TAB_VISIBLE + 1]
        cmp     ecx, edx
        cmovl   ecx, edx
        mov     eax, [tab_count]
        sub     eax, TAB_VISIBLE
        jns     .clamp
        xor     eax, eax
.clamp:
        cmp     ecx, eax
        cmova   ecx, eax
        mov     [tab_first], ecx
        ret

tab_cycle:
        mov     eax, [tab_active]
        test    dword [modifiers], SHIFT_MASK
        jnz     .previous
        inc     eax
        cmp     eax, [tab_count]
        jb      tab_switch
        xor     eax, eax
        jmp     tab_switch
.previous:
        sub     eax, 1
        jnc     tab_switch
        mov     eax, [tab_count]
        dec     eax
        jmp     tab_switch

; EAX = packed client click position.
tab_click:
        cmp     dword [tab_count], 1
        jbe     .miss
        mov     ecx, eax
        shr     ecx, 16
        sub     ecx, TAB_Y
        cmp     ecx, TAB_H
        jae     .miss
        movzx   eax, ax
        sub     eax, TAB_X
        cmp     eax, TAB_VISIBLE * TAB_STEP
        jae     .miss
        xor     edx, edx
        mov     ecx, TAB_STEP
        div     ecx
        cmp     edx, TAB_W
        jae     .miss
        add     eax, [tab_first]
        cmp     eax, [tab_count]
        jae     .miss
        call    tab_switch
        clc
        ret
.miss:
        stc
        ret

; Do not store the discarded document. Move later snapshots down one slot.
tab_remove:
        mov     r8d, [tab_active]
        ; As in tp-tabctl.asm, keep the target attached to its file.
        lea     eax, [r8 + 1]
        cmp     eax, [tab_default]
        ja      .remove
        jb      .shift
        mov     dword [tab_default], 0
        jmp     .remove
.shift:
        dec     dword [tab_default]
.remove:
        dec     dword [tab_count]
        mov     ecx, [tab_count]
        sub     ecx, r8d
        jz      .last
        mov     eax, r8d
        call    tab_address
        mov     rdi, rax
        lea     rsi, [rax + DOC_BYTES]
        imul    ecx, DOC_BYTES / 8
        rep     movsq
        mov     eax, r8d
        jmp     tab_restore
.last:
        lea     eax, [r8d - 1]
        jmp     tab_restore

; Bulk close keeps all tabs until the window exits. Cancel therefore keeps
; unmodified snapshots of any earlier tabs the user agreed to discard.
tab_find_unsaved:
        call    tab_store
        xor     ebx, ebx
.next:
        bt      [close_skipped], ebx
        jc      .advance
        mov     eax, ebx
        call    tab_address
        cmp     byte [rax + dirty - document], 0
        jne     .found
.advance:
        inc     ebx
        cmp     ebx, [tab_count]
        jb      .next
        stc
        ret
.found:
        mov     eax, ebx
        call    tab_restore
        clc
        ret

paint_tabs:
        mov     r12d, [tab_first]
        mov     r13d, TAB_X
        mov     r14d, TAB_VISIBLE
.next:
        mov     eax, r12d
        call    tab_address
        mov     r15, rax
        mov     ecx, COLOR_PANEL
        cmp     r12d, [tab_active]
        jne     .box
        lea     r15, [document]
        mov     ecx, COLOR_SELECTED
.box:
        mov     edi, r13d
        mov     esi, TAB_Y
        mov     edx, TAB_W
        mov     r8d, TAB_H
        call    fill_box
        lea     rcx, [r15 + filename - document]
        cmp     byte [rcx], 0
        je      .untitled
        mov     rsi, rcx
.basename:
        lodsb
        test    al, al
        jz      .caption
        cmp     al, '/'
        cmove   rcx, rsi
        jmp     .basename
.untitled:
        lea     rcx, [untitled]
.caption:
        mov     rsi, rcx
        lea     rdi, [tab_label]
        mov     ecx, TAB_NAME_CHARS
.copy:
        lodsb
        test    al, al
        jz      .text
        stosb
        loop    .copy
.text:
        mov     byte [rdi], 0
        lea     edi, [r13 + 6]
        lea     eax, [r12 + 1]
        cmp     eax, [tab_default]
        jne     .title
        ; Original TinyPad reserves 13 pixels for a checked square.
        mov     esi, TAB_Y + 8
        mov     edx, 11
        mov     ecx, COLOR_TITLE
        mov     r8d, 11
        call    fill_box
        lea     rdi, [frame + ((TAB_Y + 10)*CLIENT_W + 8)*4]
        lea     rdi, [rdi + r13*4]
        lea     rsi, [tab_check]
        mov     ecx, 7
.row:
        lodsb
        xor     edx, edx
.dot:
        bt      eax, edx
        jnc     .skip
        mov     dword [rdi + rdx*4], COLOR_PANEL
.skip:
        inc     edx
        cmp     edx, 7
        jb      .dot
        add     rdi, CLIENT_W*4
        loop    .row
        lea     edi, [r13 + 19]
.title:
        mov     esi, 10
        mov     edx, COLOR_TEXT
        lea     rcx, [tab_label]
        call    draw_text
        cmp     byte [r15 + dirty - document], 0
        je      .advance
        lea     edi, [r13 + TAB_W - 14]
        mov     esi, 10
        mov     edx, COLOR_TITLE
        lea     rcx, [edited]
        call    draw_text
.advance:
        add     r13d, TAB_STEP
        inc     r12d
        cmp     r12d, [tab_count]
        jae     .done
        dec     r14d
        jnz     .next
.done:
        ret

tab_check db 0, 64, 96, 49, 27, 14, 4

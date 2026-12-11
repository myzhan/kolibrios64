; EAX packed client position. CF is set when a scrollbar owns the press.
scrollbar_hit:
        movzx   ecx, ax
        mov     edx, eax
        shr     edx, 16
        sub     edx, HSCROLL_Y
        cmp     edx, SCROLL_SIZE
        jae     .vertical
        sub     ecx, EDIT_X
        cmp     ecx, HSCROLL_W
        jae     .miss
        cmp     dword [last_col], 0
        je      .miss
        mov     byte [dragging], DRAG_HSCROLL
        jmp     .hit
.vertical:
        add     edx, HSCROLL_Y - EDIT_Y
        cmp     edx, VSCROLL_H
        jae     .miss
        sub     ecx, VSCROLL_X
        cmp     ecx, SCROLL_SIZE
        jae     .miss
        cmp     dword [last_row], 0
        je      .miss
        mov     byte [dragging], DRAG_VSCROLL
.hit:
        mov     dword [scrollbar_grab], -1
        stc
        ret
.miss:
        clc
        ret

scrollbar_drag:
        cmp     byte [dragging], DRAG_HSCROLL
        jne     .vertical
        movzx   edi, ax
        sub     edi, EDIT_X
        mov     eax, HSCROLL_W
        mov     ecx, [visible_cols]
        mov     edx, [last_col]
        lea     rbx, [page_col]
        jmp     .position
.vertical:
        mov     edi, eax
        shr     edi, 16
        sub     edi, EDIT_Y
        mov     eax, VSCROLL_H
        mov     ecx, [visible_rows]
        mov     edx, [last_row]
        lea     rbx, [page_row]
.position:
        call    thumb_geometry
        cmp     dword [scrollbar_grab], -1
        jne     .clamp
        mov     r11d, eax
        mov     eax, [rbx]
        imul    eax, ecx
        xor     edx, edx
        div     r8d
        mov     edx, edi
        sub     edx, eax
        mov     eax, r11d
        shr     eax, 1
        cmp     edx, r11d
        cmovb   eax, edx
        mov     [scrollbar_grab], eax
.clamp:
        sub     edi, [scrollbar_grab]
        xor     eax, eax
        test    edi, edi
        cmovs   edi, eax
        cmp     edi, ecx
        cmova   edi, ecx
        imul    edi, r8d
        mov     eax, edi
        xor     edx, edx
        div     ecx
        mov     [rbx], eax
        ret

paint_scrollbars:
        cmp     dword [last_col], 0
        je      .vertical
        canvas_box EDIT_X,HSCROLL_Y,HSCROLL_W,SCROLL_SIZE,COLOR_BACK
        mov     eax, HSCROLL_W
        mov     ecx, [visible_cols]
        mov     edx, [last_col]
        call    thumb_geometry
        mov     r11d, eax
        mov     eax, [page_col]
        imul    eax, ecx
        xor     edx, edx
        div     r8d
        lea     edi, [rax + EDIT_X]
        canvas_box edi,HSCROLL_Y,r11d,SCROLL_SIZE,COLOR_MUTED
.vertical:
        cmp     dword [last_row], 0
        je      .done
        canvas_box VSCROLL_X,EDIT_Y,SCROLL_SIZE,VSCROLL_H,COLOR_BACK
        mov     eax, VSCROLL_H
        mov     ecx, [visible_rows]
        mov     edx, [last_row]
        call    thumb_geometry
        mov     r11d, eax
        mov     eax, [page_row]
        imul    eax, ecx
        xor     edx, edx
        div     r8d
        lea     esi, [rax + EDIT_Y]
        canvas_box VSCROLL_X,esi,SCROLL_SIZE,r11d,COLOR_MUTED
.done:
        ret

; EAX track length, ECX visible units, EDX maximum origin (>0).
; Return EAX thumb length, ECX travel, R8D maximum origin.
thumb_geometry:
        mov     r8d, edx
        mov     r9d, eax
        imul    eax, ecx
        add     ecx, edx
        xor     edx, edx
        div     ecx
        mov     ecx, 12
        cmp     eax, ecx
        cmovb   eax, ecx
        mov     ecx, r9d
        sub     ecx, eax
        ret

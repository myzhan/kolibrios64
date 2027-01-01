; Native events and client overlay for the Oberon context menu.
assert context_x = context_open+4 & context_y = context_open+8
assert context_width = context_open+12 & context_height = context_open+16
assert context_hover = context_open+20 & context_pressed = context_open+24
assert context_capture = context_open+28 & context_rows = context_open+32
include 'context-items.inc'
assert $-context_items = 7*24

context_keyboard:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
context_open_at:
        mov     dword [tab_pending],0
        mov     qword [selection_active],0
        mov     dword [scroll_axis],0
        mov     dword [menu],0
        mov     ebx,eax
        ; A metadata-only snapshot checks the type and size without
        ; copying data. Paste obtains a fresh revision and validates it.
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .empty
        lea     rsi,[rax-1]
        mov     r8,rdx
        xor     edx,edx
        xor     r10d,r10d
        call    clipboard_read_snapshot
        test    rax,rax
        jle     .empty
        cmp     rax,DOC_CAP
        ja      .empty
        cmp     edx,CLIPBOARD_TEXT
        jne     .empty
        mov     r8d,1
        jmp     .open
.empty:
        xor     r8d,r8d
.open:
        mov     ecx,ebx
        xor     edx,edx
        jmp     context_action

context_pointer:
        mov     ecx,eax
        test    edx,POLL_MIDDLE_PRESS or POLL_RIGHT_PRESS
        jnz     context_dismiss
        test    edx,POLL_PRESS
        jnz     .press
        cmp     dword [context_capture],0
        je      .hover
        test    edx,1
        jnz     .hover
        mov     edx,3
        jmp     context_action
.hover:
        mov     edx,1
        jmp     context_action
.press:
        mov     edx,2
        jmp     context_action
context_key:
        movzx   ecx,dl
        mov     edx,4
        jmp     context_action
context_dismiss:
        mov     edx,5
context_action:
        mov     rbp,[active]
        mov     rdi,rbp
        lea     rsi,[context_open]
        document_call cedit_context
        cmp     eax,'X'
        je      .cut
        cmp     eax,'C'
        je      .copy
        cmp     eax,'V'
        je      .paste
        cmp     eax,2
        jne     .done
        mov     dword [goal_col],-1
        mov     qword [status],0
.done:
        ret
.cut:
        call    cut_selection
        jmp     .changed
.copy:
        call    copy_selection
        jmp     .changed
.paste:
        call    paste_selection
.changed:
        mov     eax,2
        ret

; Menu.repaint colors, itemHeight, TOP and LEFT use the original 8x16 grid.
paint_context:
        mov     edi,[context_x]
        mov     esi,[context_y]
        mov     edx,[context_width]
        inc     edx
        mov     r8d,[context_height]
        inc     r8d
        xor     ecx,ecx
        call    fill_box
        mov     edi,[context_x]
        inc     edi
        mov     esi,[context_y]
        inc     esi
        mov     edx,[context_width]
        dec     edx
        mov     r8d,[context_height]
        dec     r8d
        mov     ecx,0xf0f0f0
        call    fill_box
        xor     r12d,r12d
        mov     r13d,[context_y]
        inc     r13d
        lea     r14,[context_items]
        lea     r15,[context_rows]
.row:
        cmp     r12d,[context_hover]
        jne     .text
        mov     edi,[context_x]
        inc     edi
        mov     esi,r13d
        mov     edx,[context_width]
        dec     edx
        mov     r8d,19
        mov     ecx,0x91c9f7
        cmp     byte [r15+1],0
        jne     .highlight
        mov     ecx,0xe4e4e4
.highlight:
        call    fill_box
.text:
        mov     edi,[context_x]
        add     edi,16
        lea     esi,[r13+1]
        mov     rcx,r14
        xor     edx,edx
        cmp     byte [r15+1],0
        jne     .label
        mov     edx,0x808080
.label:
        call    draw_text
        cmp     byte [r15+2],0
        je      .next
        mov     edi,[context_x]
        inc     edi
        lea     esi,[r13+20]
        mov     edx,[context_width]
        dec     edx
        mov     r8d,1
        xor     ecx,ecx
        call    fill_box
.next:
        add     r14,24
        add     r15,4
        add     r13d,22
        inc     r12d
        cmp     r12d,7
        jb      .row
        jmp     present_canvas

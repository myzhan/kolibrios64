; Only the sidebar and one board strip need backing in application memory.
panel:
        mov     edi, 0
        mov     esi, 0
        mov     edx, PANEL_W
        mov     r8d, [side]
        add     r8d, 10
        mov     ecx, WORK
        call    fill_box
        xor     ebp, ebp
.colors:
        mov     eax, ebp
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        imul    edi, edx, 36
        add     edi, 17
        imul    esi, eax, 36
        add     esi, 15
        lea     rax, [palette]
        mov     ecx, [rax + rbp*4]
        mov     edx, 35
        mov     r8d, 35
        call    fill_box
        inc     ebp
        cmp     ebp, 6
        jb      .colors
        canvas_text 19, 100, INK, clicks
        mov     eax, [turns]
        cmp     eax, 10
        mov     ebx, 83
        mov     ecx, 91
        cmovb   ebx, ecx
        call    .num
        mov     eax, [turn_limit]
        mov     ebx, 107
        call    .num
        xor     ebp, ebp
.buttons:
        imul    ebx, ebp, 31
        add     ebx, 140
        canvas_box 17, ebx, 110, 25, BUTTON
        lea     rdi, [button_text]
        mov     rcx, [rdi + rbp*8]
        lea     esi, [rbx + 6]
        mov     edi, 21
        mov     edx, INK
        call    draw_text
        inc     ebp
        cmp     ebp, 3
        jb      .buttons
        mov     ebx, [side]
        sub     ebx, 24
        mov     edi, 69
        cmp     dword [dim_cells], 14
        je      .size
        mov     edi, 101
.size:
        canvas_box edi, ebx, 26, 25, BUTTON
        add     ebx, 6
        canvas_text 17, ebx, INK, size_label
        canvas_text 78, ebx, INK, small_label
        canvas_text 110, ebx, INK, large_label
        lea     rdi, [frame]
        mov     rsi, rdi
        mov     ebx, [side]
        add     ebx, 10
.pack:
        mov     ecx, PANEL_W
        rep movsd
        add     rsi, (CLIENT_W-PANEL_W)*4
        dec     ebx
        jnz     .pack
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, PANEL_W
        mov     r8d, [side]
        add     r8d, 10
        mov     eax, SYS_BLIT
        syscall
        ret
.num:
        lea     rdi, [digits]
        call    format_decimal
        canvas_text ebx, 100, INK, digits
        ret

field:
        lea     r13, [board]
        xor     ebp, ebp
        mov     eax, 0xa2a8b4
        lea     rdi, [strip]
        mov     ecx, [side]
        add     ecx, 4
        imul    ecx, 5
        rep stosd
        mov     edx, CLIENT_Y
        mov     r8d, 5
        call    .upload
.rows:
        lea     rdi, [strip]
        lea     rbx, [palette]
        mov     r14d, [dim_cells]
.cells:
        movzx   eax, byte [r13]
        inc     r13
        mov     eax, [rbx + rax*4]
        mov     ecx, [cell_size]
        rep stosd
        dec     r14d
        jnz     .cells
        mov     ecx, 4
        mov     eax, 0xa2a8b4
        rep stosd
        mov     r14d, [cell_size]
        dec     r14d
.repeat:
        lea     rsi, [strip]
        mov     ecx, [side]
        add     ecx, 4
        rep movsd
        dec     r14d
        jnz     .repeat
        mov     edx, ebp
        imul    edx, [cell_size]
        add     edx, CLIENT_Y + 5
        mov     r8d, [cell_size]
        call    .upload
        inc     ebp
        cmp     ebp, [dim_cells]
        jb      .rows
        lea     rdi, [strip]
        mov     ecx, [side]
        add     ecx, 4
        imul    ecx, 5
        mov     eax, 0xa2a8b4
        rep stosd
        mov     edx, [side]
        add     edx, CLIENT_Y + 5
        mov     r8d, 5
.upload:
        lea     rdi, [strip]
        mov     esi, CLIENT_X + PANEL_W
        mov     r10d, [side]
        add     r10d, 4
        mov     eax, SYS_BLIT
        syscall
        ret

help:
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 400 or (200 shl 16)
        xor     r10d, r10d
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     quit
        lea     rsi, [help_title]
        mov     edx, 4
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
        canvas_box 0, 0, CLIENT_W, CLIENT_H, WORK
        lea     rbx, [help_text]
        mov     ebp, 12
.line:
        mov     rcx, [rbx]
        test    rcx, rcx
        jz      .paint
        mov     edi, 7
        mov     esi, ebp
        mov     edx, INK
        call    draw_text
        add     ebp, 19
        add     rbx, 8
        jmp     .line
.paint:
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
        jmp     quit

palette dd 0xf18db6, 0x605ca8, 0xfddc80, 0xdc4a20, 0x46b1e2, 0x7e9d1e
button_text dq restart, help_button, exit_button
restart db 'Restart [F2]', 0
help_button db ' Help  [F1]', 0
exit_button db ' Exit  [Esc]', 0
clicks db 'Clicks:   /', 0
size_label db 'Board:',0
small_label db 'S',0
large_label db 'L',0
self_path db '/PROGRAMS/FLOOD-IT.BIN',0
help_arg db 'help',0
help_title db 'Help',0
help_text dq h1, empty, h2, h3, h4, h5, h6, empty, h8, h9, h10, 0
empty db 0
h1 db 'How to play Flood-it?',0
h2 db 'You start from the TOP LEFT corner and progress by selecting one',0
h3 db 'of the colored buttons on the left. When you change your current area',0
h4 db 'color, every adjacent square with the same color also changes, that',0
h5 db 'way you can flood other areas of the board. Select from 2 sizes of',0
h6 db 'the board and try to flood-it in the least amount of steps!',0
h8 db 'You can also play with keyboard:',0
h9 db '[Q] [W] [E]',0
h10 db '[A] [S] [D]',0

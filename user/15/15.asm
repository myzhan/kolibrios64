; Game 15, by Lloyd and Andrey Ivushkin. Native port of the original puzzles.
WINDOW_CLIENT_WIDTH = 276
WINDOW_CLIENT_HEIGHT = 276
DEMO_X = 200
DEMO_Y = 200
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
tiles rb 16
hole rd 1
task_number rd 1
moves rd 1
status rd 1                     ; 0 choose, 1 playing, 2 solved
generator rd 1
caption rb 24
digits rb 24
end virtual

main:
        mov     edi, SYSTEM_TIME
        mov     eax, SYS_SYSTEM
        syscall
        ror     eax, 16
        mov     [generator], eax
        mov     dword [task_number], 2
.next_task:
        mov     eax, [task_number]
        inc     eax
        cmp     eax, 3
        jb      .selected
        xor     eax, eax
.selected:
        mov     [task_number], eax
        call    target
        lea     rdi, [tiles]
        mov     ecx, 16
        rep movsb
        movzx   eax, byte [rsi]
        mov     [hole], eax
        mov     dword [status], 0
        mov     dword [moves], 0
        lea     rsi, [title]
        lea     rdi, [caption]
        mov     ecx, title_end - title
        rep movsb
        mov     eax, [task_number]
        add     al, '1'
        stosb
        lea     rsi, [caption]
        mov     edx, title_end - title + 1
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 0x39
        je      .shuffle
        cmp     edx, 0x1c
        je      .next_task
        mov     eax, 1
        cmp     edx, 0x4b
        je      .move
        neg     eax
        cmp     edx, 0x4d
        je      .move
        mov     eax, 4
        cmp     edx, 0x48
        je      .move
        neg     eax
        cmp     edx, 0x50
        je      .move
        jmp     .wait
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 256
        jb      .tile
        cmp     eax, 269
        jae     .wait
        lea     edx, [rbx - 13]
        cmp     edx, 14
        jb      .next_task
        sub     ebx, 202
        cmp     ebx, 61
        jae     .wait
.shuffle:
        mov     ebp, 400
.shuffling:
        mov     eax, [generator]
        sub     eax, 0x43ab45b5
        ror     eax, 1
        xor     eax, 0x32c4324f
        ror     eax, 1
        mov     [generator], eax
        and     eax, 3
        lea     rdi, [directions]
        movsx   eax, byte [rdi + rax]
        call    slide
        jnc     .shuffling
        dec     ebp
        jnz     .shuffling
        mov     dword [moves], 0
        mov     dword [status], 1
        jmp     .paint
.tile:
        sub     eax, 4
        cmp     eax, 252
        jae     .wait
        mov     ecx, 63
        xor     edx, edx
        div     ecx
        cmp     edx, 61
        jae     .wait
        lea     ebp, [rax*4]
        lea     eax, [rbx - 13]
        cmp     eax, 252
        jae     .wait
        xor     edx, edx
        div     ecx
        cmp     edx, 61
        jae     .wait
        add     eax, ebp
        sub     eax, [hole]
.move:
        cmp     dword [status], 2
        je      .wait
        call    slide
        jnc     .wait
        inc     word [moves]
        call    target
        lea     rdi, [tiles]
        mov     ecx, 16
        repe cmpsb
        jne     .paint
        mov     dword [status], 2
        jmp     .paint

; EAX is the proposed offset of the tile relative to the empty cell.
slide:
        mov     ecx, [hole]
        lea     edx, [rcx + rax]
        cmp     edx, 16
        jae     .invalid
        cmp     eax, -4
        je      .swap
        cmp     eax, 4
        je      .swap
        cmp     eax, 1
        je      .same_row
        cmp     eax, -1
        jne     .invalid
.same_row:
        mov     eax, ecx
        xor     eax, edx
        test    eax, 12
        jnz     .invalid
.swap:
        lea     rdi, [tiles]
        mov     al, [rdi + rdx]
        mov     [rdi + rcx], al
        mov     byte [rdi + rdx], 0
        mov     [hole], edx
        stc
        ret
.invalid:
        clc
        ret
target:
        imul    eax, [task_number], 17
        lea     rsi, [puzzles]
        add     rsi, rax
        ret

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xaabbcc
        call    target
        mov     r14, rsi
        lea     r15, [tiles]
        xor     ebp, ebp
.tile:
        movzx   eax, byte [r15 + rbp]
        test    eax, eax
        jz      .next
        mov     ebx, ebp
        and     ebx, 3
        imul    ebx, 63
        add     ebx, 13
        mov     r12d, ebp
        shr     r12d, 2
        imul    r12d, 63
        add     r12d, 4
        cmp     al, [r14 + rbp]
        mov     ecx, 0xafbb55
        mov     edx, 0x28c314
        cmove   ecx, edx
        mov     edi, ebx
        mov     esi, r12d
        mov     edx, 60
        mov     r8d, 60
        call    fill_box
        movzx   eax, byte [r15 + rbp]
        cmp     eax, 10
        jae     .number
        add     ebx, 4
.number:
        lea     rdi, [digits]
        call    format_decimal
        lea     edi, [rbx + 23]
        lea     esi, [r12 + 23]
        lea     rcx, [digits]
        xor     edx, edx
        call    draw_text
.next:
        inc     ebp
        cmp     ebp, 16
        jb      .tile
        canvas_box 13, 256, 13, 13, 0xafbb55
        canvas_box 202, 256, 60, 13, 0xafbb55
        lea     rcx, [choose_button]
        mov     edi, 18
        call    small_text
        lea     rcx, [shuffle_button]
        mov     edi, 212
        call    small_text
        mov     edi, 35
        lea     rcx, [choose]
        cmp     dword [status], 0
        je      .message
        lea     rcx, [victory]
        cmp     dword [status], 2
        je      .message
        lea     rcx, [move_label]
        call    small_text
        mov     eax, [moves]
        lea     rdi, [digits]
        call    format_decimal
        lea     rcx, [digits]
        mov     edi, 78
.message:
        call    small_text
        jmp     present_canvas

; Original status bar uses six-pixel glyphs at y=283 in window coordinates.
small_text:
        lea     rsi, [frame + 259*STRIDE]
        lea     rsi, [rsi + rdi*4]
        lea     r11, [font6]
.glyph:
        movzx   eax, byte [rcx]
        inc     rcx
        test    al, al
        jz      .done
        imul    eax, 9
        lea     rdi, [r11 + rax]
        mov     r8, rsi
        mov     r10d, 9
.row:
        mov     al, [rdi]
        inc     rdi
        xor     edx, edx
.pixel:
        shr     al, 1
        jnc     .skip
        mov     dword [r8 + rdx*4], 0xffffff
.skip:
        inc     edx
        cmp     edx, 6
        jb      .pixel
        add     r8, STRIDE
        dec     r10d
        jnz     .row
        add     rsi, 24
        jmp     .glyph
.done:
        ret

puzzles db 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0,15
        db 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0
        db 1,2,3,4,12,13,14,5,11,0,15,6,10,9,8,7,9
directions db 1,-4,4,-1
title db 'Game 15 - puzzle '
title_end:
choose db 'Select task, then press ->', 0
victory db 'Puzzle completed!   Press->', 0
move_label db 'Moves:', 0
shuffle_button db 'Shuffle', 0
choose_button db '>', 0
font6 file '../charsets/fonts/cp866-6x9.raw'

; Native port of Fire for Kolibri.
WINDOW_CLIENT_WIDTH = 480
WINDOW_CLIENT_HEIGHT = 222
DEMO_X = 100
DEMO_Y = 70
include '../common/rgb-demo.inc'

FLAME_Y = 22
FLAME_H = 200
HEAT_W = CLIENT_W / 4
HEAT_H = FLAME_H / 2
HEAT_VISIBLE = HEAT_W * HEAT_H
HEAT_HIDDEN = CLIENT_W * 3
PIXEL_STRIDE = CLIENT_W * 3
PIXEL_BYTES = PIXEL_STRIDE * FLAME_H
TYPE_X = 5
SPEED_X = 18
COLOR_X = 31
BUTTON_Y = 5
BUTTON_SIZE = 12
DEFAULT_BUTTON = 0x9a0000

virtual at RGB_DATA_END
heat rb HEAT_VISIBLE + HEAT_HIDDEN
pixels rb PIXEL_BYTES + 4
noise_seed rd 1
flame_type rb 1
fast_mode rb 1
palette_shift rb 1
end virtual

main:
        set_native_caption title
        mov     dword [noise_seed], 0x1234
        mov     byte [palette_shift], 2
.paint:
        call    propagate_heat
        call    propagate_heat
        call    colorize
        call    paint_controls
        call    present_canvas
        movzx   esi, byte [fast_mode]
        xor     esi, 1
        inc     esi
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        jz      .paint
        test    al, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    eax, eax
        js      .paint
        test    edx, POLL_PRESS
        jz      .paint
        mov     ecx, eax
        shr     ecx, 16
        sub     ecx, BUTTON_Y
        cmp     ecx, BUTTON_SIZE
        jae     .paint
        movzx   eax, ax
        lea     ecx, [rax - TYPE_X]
        cmp     ecx, BUTTON_SIZE
        jb      .type
        lea     ecx, [rax - SPEED_X]
        cmp     ecx, BUTTON_SIZE
        jb      .speed
        sub     eax, COLOR_X
        cmp     eax, BUTTON_SIZE
        jae     .paint
        inc     byte [palette_shift]
        cmp     byte [palette_shift], 3
        jb      .clear_pixels
        mov     byte [palette_shift], 0
.clear_pixels:
        lea     rdi, [pixels]
        mov     ecx, PIXEL_BYTES / 4
        xor     eax, eax
        rep stosd
        jmp     .paint
.type:
        xor     byte [flame_type], 1
        jmp     .paint
.speed:
        xor     byte [fast_mode], 1
        jmp     .paint

paint_controls:
        canvas_box 0, 0, CLIENT_W, FLAME_Y, 0
        mov     ebx, DEFAULT_BUTTON
        mov     r12d, COLOR_SELECTED
        cmp     byte [flame_type], 0
        cmovne  ebx, r12d
        canvas_box TYPE_X, BUTTON_Y, BUTTON_SIZE, BUTTON_SIZE, ebx
        mov     ebx, DEFAULT_BUTTON
        cmp     byte [fast_mode], 0
        cmovne  ebx, r12d
        canvas_box SPEED_X, BUTTON_Y, BUTTON_SIZE, BUTTON_SIZE, ebx
        canvas_box COLOR_X, BUTTON_Y, BUTTON_SIZE, BUTTON_SIZE, DEFAULT_BUTTON
        canvas_text TYPE_X + 3, BUTTON_Y + 1, COLOR_TEXT, type_label
        canvas_text SPEED_X + 3, BUTTON_Y + 1, COLOR_TEXT, speed_label
        canvas_text COLOR_X + 3, BUTTON_Y + 1, COLOR_TEXT, color_label
        canvas_text (CLIENT_W - 16 * 6) / 2, 7, 0xffffff, title
        ret

propagate_heat:
        lea     rdi, [pixels - HEAT_W]
        mov     ecx, HEAT_W
        mov     eax, [noise_seed]
        mov     r8d, 0x8405
.fuel:
        mul     r8d
        inc     eax
        mov     [rdi], dl
        inc     rdi
        loop    .fuel
        mov     [noise_seed], eax

        lea     rsi, [heat + HEAT_W]
        mov     ecx, HEAT_VISIBLE + HEAT_HIDDEN - HEAT_W
.heat:
        movzx   eax, byte [rsi]
        cmp     byte [flame_type], 0
        jne     .biased
        movzx   edx, byte [rsi + 1]
        add     eax, edx
        movzx   edx, byte [rsi + 2]
        add     eax, edx
        movzx   edx, byte [rsi + HEAT_W + 1]
        jmp     .cool
.biased:
        movzx   edx, byte [rsi - 1]
        lea     eax, [rax + rdx * 2]
        movzx   edx, byte [rsi + HEAT_W - 1]
.cool:
        add     eax, edx
        shr     eax, 2
        jz      .store
        dec     eax
.store:
        mov     [rsi - HEAT_W], al
        inc     rsi
        dec     ecx
        jnz     .heat
        ret

colorize:
        lea     rsi, [heat]
        movzx   eax, byte [palette_shift]
        lea     rdi, [pixels]
        add     rdi, rax
        mov     r8d, HEAT_H
.row:
        mov     ecx, HEAT_W
.cell:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     edx, eax
        shr     eax, 1
        add     dl, al
        mov     dh, al
        ; Preserve the packed channel offsets and 4x2 cell expansion.
        mov     [rdi], edx
        mov     [rdi + 3], edx
        mov     [rdi + 6], edx
        mov     [rdi + 9], dx
        mov     [rdi + PIXEL_STRIDE], edx
        mov     [rdi + PIXEL_STRIDE + 3], edx
        mov     [rdi + PIXEL_STRIDE + 6], edx
        mov     [rdi + PIXEL_STRIDE + 9], dx
        add     rdi, 12
        dec     ecx
        jnz     .cell
        add     rdi, PIXEL_STRIDE
        dec     r8d
        jnz     .row

        lea     rsi, [pixels]
        lea     rdi, [frame + FLAME_Y * STRIDE]
        mov     ecx, CLIENT_W * FLAME_H
.expand:
        mov     eax, [rsi]
        and     eax, 0xffffff
        stosd
        add     rsi, 3
        dec     ecx
        jnz     .expand
        ret

title db 'Fire for Kolibri'
.end: db 0
type_label db 'T', 0
speed_label db 'S', 0
color_label db 'C', 0

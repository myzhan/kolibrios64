; Native 32x32 bitmap editor.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 344
WINDOW_CLIENT_HEIGHT = 314
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

ICON_SIDE = 32
ICON_PIXELS = ICON_SIDE * ICON_SIDE
BMP_PITCH = ICON_SIDE * 3
BMP_HEADER = 54
BMP_BYTES = BMP_HEADER + ICON_SIDE * BMP_PITCH
FILE_CAPACITY = 4096
PATH_CAPACITY = 128
GRID_X = 8
GRID_Y = 12
GRID_SHIFT = 3
GRID_SIZE = ICON_SIDE shl GRID_SHIFT
PREVIEW_X = 290
PREVIEW_Y = 12
BUTTON_X = 271
BUTTON_Y = 49
BUTTON_W = 65
BUTTON_H = 19
BUTTON_STEP = 22
BUTTON_COUNT = 7
PALETTE_X = 272
PALETTE_Y = 204
PATH_Y = 276

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
pixels          rd ICON_PIXELS
bitmap          rb FILE_CAPACITY
path            rb PATH_CAPACITY
edit_path       rb PATH_CAPACITY
edit_length     rd 1
brush           rd 1
status          rq 1
editing         rb 1
end virtual

start:
        cld
        mov     r12, rdi
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 100 or (100 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        mov     dword [brush], 0xffffff
        mov     rsi, r12
        cmp     byte [rsi], 0
        jne     .path
        lea     rsi, [default_path]
.path:
        lea     rdi, [path]
        mov     ecx, PATH_CAPACITY - 1
        call    copy_bounded_text
        call    load_bitmap
.paint:
        call    paint
.event:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK or EVENT_AUX_POINTER
        mov     esi, 1                 ; sample drag motion as well as press events
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .mouse
        test    edx, 0x80
        jnz     .mouse
        cmp     byte [editing], 0
        jne     .edit_key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3c              ; F2 save
        je      .save
        cmp     edx, 0x3d              ; F3 load
        je      .load
        cmp     edx, 0x3e              ; F4 type the path
        je      .edit
        jmp     .mouse
.edit_key:
        cmp     edx, 1
        je      .end_edit
        mov     ecx, [edit_length]
        cmp     edx, 0x1c
        je      .accept_path
        cmp     edx, 0x0e
        je      .backspace
        cmp     al, 32
        jb      .event
        cmp     al, 127
        jae     .event
        cmp     ecx, PATH_CAPACITY-1
        jae     .event
        lea     rdi, [edit_path]
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .edit_store
.backspace:
        test    ecx, ecx
        jz      .event
        dec     ecx
        lea     rdi, [edit_path]
.edit_store:
        mov     byte [rdi + rcx], 0
        mov     [edit_length], ecx
        jmp     .paint
.accept_path:
        test    ecx, ecx
        jz      .end_edit
        lea     rsi, [edit_path]
        lea     rdi, [path]
        inc     ecx
        rep     movsb
.end_edit:
        mov     byte [editing], 0
        jmp     .paint
.mouse:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        cmp     eax, -1
        je      .event
        cmp     byte [editing], 0
        jne     .event
        movzx   ecx, ax
        shr     eax, 16
        lea     r8d, [rcx - GRID_X]
        lea     r9d, [rax - GRID_Y]
        cmp     r8d, GRID_SIZE
        jae     .controls
        cmp     r9d, GRID_SIZE
        jae     .controls
        test    edx, 3 or POLL_PRESS or POLL_RIGHT_PRESS
        jz      .event
        shr     r8d, GRID_SHIFT
        shr     r9d, GRID_SHIFT
        shl     r9d, 5
        add     r9d, r8d
        xor     eax, eax
        test    edx, 2 or POLL_RIGHT_PRESS
        cmovz   eax, [brush]
        lea     rdi, [pixels]
        cmp     [rdi + r9*4], eax
        je      .event
        mov     [rdi + r9*4], eax
        jmp     .changed
.controls:
        test    edx, POLL_PRESS
        jz      .event
        cmp     eax, PATH_Y
        jae     .edit
        lea     edx, [rcx - PALETTE_X]
        lea     esi, [rax - PALETTE_Y]
        cmp     edx, 64
        jae     .button
        cmp     esi, 64
        jae     .button
        call    palette_color
        mov     [brush], eax
        jmp     .paint
.button:
        sub     ecx, BUTTON_X
        cmp     ecx, BUTTON_W
        jae     .event
        sub     eax, BUTTON_Y
        cmp     eax, BUTTON_STEP * BUTTON_COUNT
        jae     .event
        xor     edx, edx
        mov     ecx, BUTTON_STEP
        div     ecx
        cmp     edx, BUTTON_H
        jae     .event
        lea     rdi, [actions]
        jmp     qword [rdi + rax*8]
.load:
        call    load_bitmap
        jmp     .paint
.save:
        call    save_bitmap
        jmp     .paint
.clear:
        lea     rdi, [pixels]
        xor     eax, eax
        mov     ecx, ICON_PIXELS
        rep     stosd
        jmp     .changed
.vertical:
        mov     edx, ICON_PIXELS - ICON_SIDE
        jmp     .flip
.horizontal:
        mov     edx, ICON_SIDE - 1
        jmp     .flip
.both:
        mov     edx, ICON_PIXELS - 1
.flip:
        lea     rdi, [pixels]
        xor     ecx, ecx
.swap:
        mov     r8d, ecx
        xor     r8d, edx
        cmp     ecx, r8d
        jae     .next_pixel
        mov     eax, [rdi + rcx*4]
        mov     esi, [rdi + r8*4]
        mov     [rdi + rcx*4], esi
        mov     [rdi + r8*4], eax
.next_pixel:
        inc     ecx
        cmp     ecx, ICON_PIXELS
        jb      .swap
.changed:
        mov     qword [status], 0
        jmp     .paint
.background:
        lea     rsi, [pixels]
        mov     edx, ICON_SIDE or (ICON_SIDE shl 16)
        mov     r10d, BACKGROUND_TILE
        mov     edi, SYSTEM_BACKGROUND
        mov     eax, SYS_SYSTEM
        syscall
        lea     rcx, [background_error]
        lea     rdx, [background_done]
        test    rax, rax
        cmovz   rcx, rdx
        mov     [status], rcx
        jmp     .paint
.edit:
        mov     byte [editing], 1
        mov     dword [edit_length], 0
        mov     byte [edit_path], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

actions dq start.load, start.save, start.clear, start.vertical, start.horizontal, start.both, start.background

; Parse the 24-bit Windows BMP before touching the current icon.
load_bitmap:
        lea     rdi, [path]
        lea     rsi, [bitmap]
        mov     edx, FILE_CAPACITY
        call    load_bounded
        lea     rcx, [load_error]
        mov     [status], rcx
        cmp     rax, BMP_BYTES
        jl      .out
        lea     rsi, [bitmap]
        cmp     word [rsi], 'BM'
        jne     .out
        cmp     dword [rsi + 14], 40
        jb      .out
        cmp     dword [rsi + 18], ICON_SIDE
        jne     .out
        cmp     dword [rsi + 26], (24 shl 16) or 1
        jne     .out
        cmp     dword [rsi + 30], 0
        jne     .out
        mov     edx, [rsi + 14]
        add     rdx, 14
        mov     ecx, [rsi + 10]
        cmp     rcx, rdx
        jb      .out
        lea     rdx, [rcx + ICON_SIDE * BMP_PITCH]
        cmp     rdx, rax
        ja      .out
        mov     r9d, BMP_PITCH
        cmp     dword [rsi + 22], -ICON_SIDE
        je      .decode
        cmp     dword [rsi + 22], ICON_SIDE
        jne     .out
        add     rcx, (ICON_SIDE - 1) * BMP_PITCH
        neg     r9
.decode:
        add     rsi, rcx
        lea     rdi, [pixels]
        mov     r8d, ICON_SIDE
.row:
        mov     ecx, ICON_SIDE
        mov     r10, rsi
.pixel:
        movzx   eax, word [rsi]
        movzx   edx, byte [rsi + 2]
        shl     edx, 16
        or      eax, edx
        add     rsi, 3
        stosd
        dec     ecx
        jnz     .pixel
        lea     rsi, [r10 + r9]
        dec     r8d
        jnz     .row
        lea     rcx, [loaded]
        mov     [status], rcx
.out:
        ret

save_bitmap:
        lea     rdi, [bitmap]
        lea     rsi, [bmp_template]
        mov     ecx, BMP_HEADER
        rep     movsb
        lea     rsi, [pixels + (ICON_SIDE - 1) * ICON_SIDE * 4]
        mov     r8d, ICON_SIDE
.row:
        mov     ecx, ICON_SIDE
.pixel:
        lodsd
        stosw
        shr     eax, 16
        stosb
        dec     ecx
        jnz     .pixel
        sub     rsi, ICON_SIDE * 8
        dec     r8d
        jnz     .row
        xor     edi, edi
        lea     rsi, [path]
        lea     rdx, [bitmap]
        mov     r10d, BMP_BYTES
        mov     eax, 11
        syscall
        lea     rcx, [save_error]
        lea     rdx, [saved]
        test    rax, rax
        cmovz   rcx, rdx
        mov     [status], rcx
        ret

; Four 32x32 gradients. EDX/ESI are palette-local x/y.
palette_color:
        mov     eax, edx
        and     eax, 31
        shl     eax, 3
        mov     ecx, esi
        and     ecx, 31
        shl     ecx, 3
        test    esi, 32
        jnz     .bottom
        test    edx, 32
        jnz     .gray
        not     eax
        and     eax, 255
        shl     eax, 16
        xor     ecx, 255
        shl     ecx, 8
        or      eax, ecx
        ret
.gray:
        imul    eax, ecx, 0x010101
        ret
.bottom:
        test    edx, 32
        jnz     .cyan
        xor     eax, 255
        shl     eax, 16
        or      eax, ecx
        ret
.cyan:
        shl     eax, 8
        or      eax, ecx
        ret

paint:
        call    clear_canvas
        lea     r15, [pixels]
        lea     r12, [frame + PREVIEW_Y * STRIDE + PREVIEW_X * 4]
        xor     r13d, r13d
.row:
        xor     r14d, r14d
.pixel:
        mov     ecx, [r15]
        mov     [r12 + r14*4], ecx
        add     r15, 4
        lea     edi, [r14 * 8 + GRID_X]
        lea     esi, [r13 * 8 + GRID_Y]
        mov     edx, 7
        mov     r8d, 7
        call    fill_box
        inc     r14d
        cmp     r14d, ICON_SIDE
        jb      .pixel
        add     r12, STRIDE
        inc     r13d
        cmp     r13d, ICON_SIDE
        jb      .row

        xor     r13d, r13d
        lea     r12, [frame + PALETTE_Y * STRIDE + PALETTE_X * 4]
.palette_row:
        xor     r14d, r14d
.palette_pixel:
        mov     edx, r14d
        mov     esi, r13d
        call    palette_color
        mov     [r12 + r14*4], eax
        inc     r14d
        cmp     r14d, 64
        jb      .palette_pixel
        add     r12, STRIDE
        inc     r13d
        cmp     r13d, 64
        jb      .palette_row
        canvas_box BUTTON_X, 15, 13, 26, [brush]
        xor     r13d, r13d
        lea     r12, [button_names]
.buttons:
        imul    r14d, r13d, BUTTON_STEP
        add     r14d, BUTTON_Y
        canvas_box BUTTON_X, r14d, BUTTON_W, BUTTON_H, COLOR_PANEL
        mov     edi, BUTTON_X + 4
        lea     esi, [r14 + 1]
        mov     edx, COLOR_TEXT
        mov     rcx, [r12 + r13*8]
        call    draw_text
        inc     r13d
        cmp     r13d, BUTTON_COUNT
        jb      .buttons
        canvas_text 8, PATH_Y, COLOR_MUTED, path_prefix
        lea     rcx, [path]
        lea     rdx, [edit_path]
        cmp     byte [editing], 0
        cmovne  rcx, rdx
        xor     eax, eax
.path_end:
        cmp     byte [rcx + rax], 0
        je      .path_text
        inc     eax
        jmp     .path_end
.path_text:
        sub     eax, 33
        jbe     .short_path
        add     rcx, rax
.short_path:
        mov     edi, 56
        mov     esi, PATH_Y
        mov     edx, COLOR_TEXT
        call    draw_text
        mov     rcx, [status]
        lea     rdx, [typing]
        cmp     byte [editing], 0
        cmovne  rcx, rdx
        test    rcx, rcx
        jz      .present
        mov     edi, 8
        mov     esi, 295
        mov     edx, COLOR_TITLE
        call    draw_text
.present:
        jmp     present_canvas

include '../common/fileio.inc'
include '../common/canvas.inc'

caption db 'IconEdit'
.end:
default_path db '/WRITE.BMP',0
path_prefix db 'Path:',0
typing db 'Enter path, then press Enter.',0
loaded db 'Bitmap loaded.',0
load_error db 'Use a 32x32 24-bit BMP.',0
saved db 'Bitmap saved.',0
save_error db 'Could not save bitmap.',0
background_done db 'Desktop background set.',0
background_error db 'Could not set background.',0
button_names dq load_text, save_text, clear_text, vertical_text, horizontal_text, both_text, background_text
load_text db 'Load',0
save_text db 'Save',0
clear_text db 'Clear',0
vertical_text db 'Flip V',0
horizontal_text db 'Flip H',0
both_text db 'Flip HV',0
background_text db 'Set BGR',0
bmp_template:
        db 'BM'
        dd BMP_BYTES, 0, BMP_HEADER
        dd 40, ICON_SIDE, ICON_SIDE
        dw 1, 24
        dd 0, ICON_SIDE * BMP_PITCH, 0, 0, 0, 0

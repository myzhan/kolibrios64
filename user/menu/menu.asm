; Native launcher for the original KolibriOS MENU.DAT files.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 792
WINDOW_CLIENT_HEIGHT = 416
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/fileio.inc'
SYS_PROCESS = 10
LIMIT = 65536
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
state rb 32768
contents rb LIMIT + 1
align 8
press_token rq 1
previous_xy rd 1
pixel rd 1
shape rb CLIENT_W*(CLIENT_H+24)/4
scratch_end = $
assert scratch_end < 0x100800000-16384
end virtual

start:
        and     rsp, -16
        cld
        mov     r15d, 2
        lea     r12, [default_file]
        test    rdi, rdi
        jz      .default
        cmp     byte [rdi], 0
        jne     .load
.default:
        mov     rdi, r12
.load:
        mov     r13, rdi
        lea     rsi, [contents]
        mov     edx, LIMIT
        call    load_bounded
        test    rax, rax
        jns     .parse
        cmp     r13, r12
        jne     .place
        cmp     rax, -3
        jne     .place
        lea     rdi, [contents]
        lea     rsi, [stock]
        mov     ecx, stock_end-stock
        mov     eax, ecx
        rep     movsb
.parse:
        lea     rsi, [contents]
        mov     byte [rsi+rax], 0
        lea     rdi, [state]
        call    parse_menu
        test    eax, eax
        jz      .place
        xor     r15d, r15d
.place:
        ; Anchor the visible root to the edge adjacent to the panel.
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_SCREEN_WORKAREA
        syscall
        mov     ecx, eax
        shr     ecx, 16
        movzx   eax, dx
        shr     edx, 16
        jnz     .top
        inc     eax
        sub     eax, r8d
        sub     eax, CLIENT_H
        jns     .fit
        xor     eax, eax
        jmp     .fit
.top:
        mov     eax, edx
.fit:
        shl     eax, 16
        lea     ebx, [rax+rcx+5]
        lea     rdi, [state]
        mov     esi, edx
        call    anchor_menu
        mov     edx, ebx
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     r10d, WINDOW_TOPMOST
        syscall
        test    rax, rax
        js      .exit
        ; Ignore the press that opened the launcher and keep a stationary
        ; pointer from overriding a keyboard selection.
        mov     qword [press_token], -1
        call    sample
        mov     [press_token], rdx
        mov     [previous_xy], r8d
.paint:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        syscall
        test    rax, rax
        js      .exit
        movzx   esi, dx
        lea     rdi, [state]
        call    set_width
        lea     rdi, [state]
        lea     rsi, [frame]
        lea     rdx, [icons]
        lea     rcx, [font]
        mov     r8d, r15d
        call    draw_menu
        lea     rdi, [state]
        lea     rsi, [shape]
        mov     edx, r15d
        call    make_shape
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_SHAPE
        lea     rsi, [shape]
        mov     edx, 1
        syscall
        test    rax, rax
        js      .exit
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, CLIENT_W
        mov     r8d, CLIENT_H
        mov     eax, SYS_BLIT
        syscall
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY or EVENT_POINTER or EVENT_REDRAW or EVENT_FOCUS_LOST or EVENT_POINTER_MOVE
        ; Also check the global press token for clicks through transparent
        ; parts of the menu that do not transfer keyboard focus.
        mov     esi, 3
        syscall
        test    eax, EVENT_FOCUS_LOST
        jnz     .exit
        test    eax, EVENT_POINTER
        jnz     .click
        test    eax, EVENT_KEY
        jnz     .keyboard
        test    eax, EVENT_REDRAW
        jnz     .paint
        jmp     .motion
.keyboard:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .wait
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        jne     .key
        cmp     r15d, 2
        je      .exit
        lea     rdi, [state]
        call    at_root
        test    eax, eax
        jnz     .exit
        mov     edx, 1
.key:
        movzx   esi, dl
        jmp     .act
.motion:
        call    sample
        test    rax, rax
        js      .wait
        xor     r14d, r14d
        cmp     rdx, [press_token]
        setne   r14b
        mov     [press_token], rdx
        test    r14d, r14d
        jnz     .point
        cmp     r8d, [previous_xy]
        je      .wait
.point:
        mov     [previous_xy], r8d
        mov     r12d, r8d
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        syscall
        test    rax, rax
        js      .exit
        mov     ecx, edx
        mov     edx, eax
        mov     esi, r12d
        lea     rdi, [state]
        mov     r8d, r14d
        mov     r9d, r15d
        call    pointer_move
        test    eax, eax
        js      .exit
        jz      .wait
        xor     r15d, r15d
        jmp     .paint
.click:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        ; Account for this press against the old mask before collapsing
        ; a parent or shifting the first visible panel.
        mov     r12d, eax
        call    sample
        mov     [press_token], rdx
        mov     [previous_xy], r8d
        mov     edx, r12d
        mov     esi, 0x100
.act:
        cmp     r15d, 2
        je      .wait
        xor     r15d, r15d
        lea     rdi, [state]
        call    navigate
        test    rax, rax
        jz      .paint
        mov     r12, rax
        lea     rdi, [state]
        call    arguments
        mov     rdx, rax
        mov     rsi, r12
        mov     edi, PROCESS_SPAWN_CHECKED
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .exit
        mov     r15d, 1
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

sample:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_SCREEN_PICK
        lea     rsi, [pixel]
        mov     rdx, [press_token]
        mov     r10d, 1
        syscall
        ret

include 'native.inc'
default_file db '/SETTINGS/MENU.DAT',0
stock file 'menu.dat'
stock_end:
font file '../charsets/fonts/cp866-8x16.raw'
align 4
icons file '../../kernel/desktop/assets/classic-menu.bgrx'
assert $-icons = 75*18*18*4

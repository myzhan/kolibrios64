use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 128
WINDOW_CLIENT_HEIGHT = 120
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'

ICON_WIDTH = 30
ICON_HEIGHT = 45
ICON_BYTES = ICON_WIDTH * ICON_HEIGHT * 4
VOLUME_ART_LEFT = (CLIENT_W - 120) / 2
VOLUME_BACKGROUND = 0x3d3d3d
VOLUME_IDLE_TICKS = 3 * EVENT_TICKS_PER_SECOND

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
volume_state rq 1
save_failed db ?
end virtual

entry:
        cld
        mov     ebx, PCM_VOLUME_GET
        test    rdi, rdi
        jz      .window
        cmp     byte [rdi], '+'
        jne     .minus
        mov     ebx, PCM_VOLUME_UP
        jmp     .window
.minus:
        cmp     byte [rdi], '-'
        jne     .mute
        mov     ebx, PCM_VOLUME_DOWN
        jmp     .window
.mute:
        cmp     byte [rdi], 'm'
        jne     .window
        mov     ebx, PCM_VOLUME_TOGGLE
.window:
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, (452 - VOLUME_ART_LEFT) or (314 shl 16)
        mov     r10d, WINDOW_TOPMOST
        mov     eax, SYS_SYSTEM
        syscall
        mov     esi, ebx
        jmp     change

wait_input:
        mov     edi, EVENT_MASK or EVENT_SCROLL or EVENT_PCM_VOLUME
        mov     esi, VOLUME_IDLE_TICKS
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        jle     exit
        test    eax, EVENT_PCM_VOLUME
        jz      .input
        mov     esi, PCM_VOLUME_GET
        jmp     change
.input:
        test    eax, EVENT_SCROLL
        jnz     wheel
        test    eax, EVENT_KEY
        jnz     key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      wait_input
        movzx   ecx, ax
        shr     eax, 16
        sub     ecx, 20 + VOLUME_ART_LEFT
        sub     eax, 22
        cmp     ecx, 80
        jae     wait_input
        cmp     eax, 60
        jae     wait_input
        jmp     toggle

wheel:
        mov     edi, SYSTEM_POINTER_SCROLL
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        js      louder
        jnz     quieter
        jmp     wait_input

key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      exit
        cmp     edx, 0x14b             ; Left
        je      quieter
        cmp     edx, 0x151             ; Page Down
        je      quieter
        cmp     edx, 0x14d             ; Right
        je      louder
        cmp     edx, 0x149             ; Page Up
        je      louder
        cmp     edx, 0x150             ; Down
        je      toggle
        cmp     edx, 0x14f             ; End
        je      toggle
        cmp     edx, 0x148             ; Up
        je      unmute
        cmp     edx, 0x147             ; Home
        jne     wait_input
unmute:
        mov     esi, PCM_VOLUME_UNMUTE
        jmp     change
quieter:
        mov     esi, PCM_VOLUME_DOWN
        jmp     change
louder:
        mov     esi, PCM_VOLUME_UP
        jmp     change
toggle:
        mov     esi, PCM_VOLUME_TOGGLE
change:
        mov     edi, SYSTEM_PCM_VOLUME
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        sets    byte [save_failed]
        jns     .paint
        mov     edi, SYSTEM_PCM_VOLUME
        mov     esi, PCM_VOLUME_GET
        mov     eax, SYS_SYSTEM
        syscall
.paint:
        mov     [volume_state], rax
        call    draw_panel
        jmp     wait_input

exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

draw_panel:
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        mov     eax, VOLUME_BACKGROUND
        rep stosd

        lea     rsi, [icons]
        lea     rdi, [frame + (30 * CLIENT_W + VOLUME_ART_LEFT + 31) * 4]
        call    copy_icon
        mov     eax, 1
        mov     r12d, dword [volume_state]
        test    r12d, r12d
        jz      .wave
        inc     eax
        cmp     r12d, 5
        jb      .wave
        inc     eax
        cmp     r12d, 9
        jb      .wave
        inc     eax
.wave:
        cmp     dword [volume_state+4], 0
        je      .unmuted
        mov     eax, 5
.unmuted:
        imul    eax, ICON_BYTES
        lea     rsi, [icons]
        add     rsi, rax
        lea     rdi, [frame + (30 * CLIENT_W + VOLUME_ART_LEFT + 61) * 4]
        call    copy_icon

        xor     ebx, ebx
.bar:
        imul    r13d, ebx, 10
        add     r13d, 11 + VOLUME_ART_LEFT
        canvas_box r13d, 100, 9, 1, 0x252525
        mov     edi, r13d
        mov     esi, 96
        mov     edx, 9
        mov     r8d, 4
        mov     ecx, 0x737373
        mov     eax, 0xe5e5e5
        cmp     ebx, r12d
        cmovb   ecx, eax
        call    fill_box
        inc     ebx
        cmp     ebx, PCM_VOLUME_MAX
        jb      .bar
        cmp     byte [save_failed], 0
        je      .present
        canvas_text 12, 5, 0xffd0a0, not_saved
.present:
        jmp     present_canvas

copy_icon:
        mov     edx, ICON_HEIGHT
.row:
        mov     ecx, ICON_WIDTH
        rep movsd
        add     rdi, (CLIENT_W - ICON_WIDTH) * 4
        dec     edx
        jnz     .row
        ret

caption db 'Volume'
.end:
not_saved db 'Not saved', 0
include '../common/canvas.inc'
icons file 'icon.bgrx'
assert $ - icons = 6 * ICON_BYTES

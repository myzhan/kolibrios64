; Native counterpart to the KolibriOS MIDI TEST program.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 120
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

PLAY_TOP = 40
RESET_TOP = 63
BUTTON_HEIGHT = 17
FIRST_NOTE = 50
LAST_PAIR = 90
NOTE_TICKS = 8
TAIL_TICKS = 20
MIDI_BUSY = -12

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
message         rq 1
pair            rd 1
end virtual

start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W + (CLIENT_H shl 16)
        mov     edx, 20 + (20 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        lea     rax, [ready]
show:
        mov     [message], rax
        call    paint
wait_input:
        mov     esi, NOTE_TICKS
        cmp     dword [pair], LAST_PAIR + 8
        jne     .period
        mov     esi, TAIL_TICKS
.period:
        cmp     dword [pair], 0
        jne     .active
        mov     rsi, EVENT_FOREVER
.active:
        mov     edi, EVENT_MASK
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .click
        mov     eax, [pair]
        test    eax, eax
        jz      wait_input
        cmp     eax, LAST_PAIR + 8
        je      .finished
        lea     edx, [rax + 3]
        call    note_on
        test    rax, rax
        js      failed
        add     dword [pair], 8
        cmp     dword [pair], LAST_PAIR
        jbe     play_first
        jmp     wait_input
.finished:
        mov     dword [pair], 0
        mov     esi, MPU401_RELEASE
        call    control
        test    rax, rax
        js      failed
        lea     rax, [finished]
        jmp     show
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      exit
        cmp     edx, 0x124              ; media stop
        je      reset
        cmp     edx, 0x122              ; toggle the current demo
        jne     .letter
        cmp     dword [pair], 0
        je      play
        jmp     reset
.letter:
        cmp     edx, 0x13               ; R
        je      reset
        cmp     edx, 0x39               ; Space
        je      play
        jmp     wait_input
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      wait_input
        movzx   ecx, ax
        sub     ecx, 10
        cmp     ecx, 200
        jae     wait_input
        shr     eax, 16
        sub     eax, PLAY_TOP
        cmp     eax, BUTTON_HEIGHT
        jb      play
        sub     eax, RESET_TOP - PLAY_TOP
        cmp     eax, BUTTON_HEIGHT
        jb      reset
        jmp     wait_input

play:
        cmp     dword [pair], 0
        jne     wait_input
        mov     esi, MPU401_RESET
        call    control
        test    rax, rax
        js      failed
        mov     dword [pair], FIRST_NOTE
        lea     rax, [playing]
        mov     [message], rax
        call    paint
play_first:
        mov     edx, [pair]
        call    note_on
        test    rax, rax
        js      failed
        jmp     wait_input

reset:
        mov     dword [pair], 0
        mov     esi, MPU401_RESET
        call    control
        test    rax, rax
        js      failed
        lea     rax, [reset_done]
        jmp     show

failed:
        mov     dword [pair], 0
        cmp     rax, MIDI_BUSY
        je      .busy
        mov     esi, MPU401_RELEASE
        call    control
        lea     rax, [unavailable]
        jmp     show
.busy:
        lea     rax, [busy]
        jmp     show

exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

note_on:
        mov     esi, MPU401_NOTE
        mov     r10d, 100
control:
        mov     edi, SYSTEM_MPU401
        mov     eax, SYS_SYSTEM
        syscall
        ret

paint:
        call    clear_canvas
        canvas_box 10, PLAY_TOP, 200, BUTTON_HEIGHT, COLOR_SELECTED
        canvas_box 10, RESET_TOP, 200, BUTTON_HEIGHT, COLOR_SELECTED
        canvas_text 25, PLAY_TOP + 1, COLOR_TEXT, play_label
        canvas_text 25, RESET_TOP + 1, COLOR_TEXT, reset_label
        mov     edi, 10
        mov     esi, 93
        mov     edx, COLOR_TITLE
        mov     rcx, [message]
        call    draw_text
        jmp     present_canvas

include '../common/canvas.inc'

caption db 'MIDI TEST'
.end:
play_label db 'PLAY A FEW NOTES', 0
reset_label db 'RESET MIDI DEVICE', 0
ready db 'MPU-401 at 330h', 0
playing db 'Playing notes...', 0
finished db 'Playback complete.', 0
reset_done db 'MIDI device reset.', 0
unavailable db 'MPU-401 did not respond.', 0
busy db 'MIDI port is in use.', 0

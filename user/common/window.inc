; Native window services shared by small desktop utilities.
SYS_EXIT = 0
SYS_BLIT = 1
SYS_READ_KEY = 2
SYS_POLL = 3
POLL_CLIENT = 0x434C4E54
POLL_PRESS = 0x100
POLL_RIGHT_PRESS = 0x200
POLL_MIDDLE_PRESS = 0x400
; Mouse-button release is the next event bit in the native poll ABI.
POLL_RELEASE = 0x800
CLIENT_X = 192
CLIENT_Y = 224
if defined WINDOW_CLIENT_WIDTH
        CLIENT_W = WINDOW_CLIENT_WIDTH
        CLIENT_H = WINDOW_CLIENT_HEIGHT
else
        CLIENT_W = 640
        CLIENT_H = 320
end if
STRIDE = CLIENT_W * 4

COLOR_BACK = 0x182532
COLOR_PANEL = 0x263B4C
COLOR_SELECTED = 0x365672
COLOR_TEXT = 0xE9EDF2
COLOR_MUTED = 0xACBCCD
COLOR_TITLE = 0xADE8F4

macro canvas_text x, y, ink, label
        mov     edi, x
        mov     esi, y
        mov     edx, ink
        lea     rcx, [label]
        call    draw_text
end macro

macro canvas_box x, y, width, height, ink
        mov     edi, x
        mov     esi, y
        mov     edx, width
        mov     r8d, height
        mov     ecx, ink
        call    fill_box
end macro

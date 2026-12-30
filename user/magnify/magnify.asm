; Native port of the KolibriOS Screen magnifier.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

SAMPLE_W = 40
SAMPLE_H = 30
ZOOM = 8
ZOOM_X = (CLIENT_W - SAMPLE_W * ZOOM) / 2
ZOOM_Y = 54
SAMPLE_BYTES = SAMPLE_W * SAMPLE_H * 4
GRID_OFFSET = ZOOM_Y * STRIDE + ZOOM_X * 4

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
sample          rd SAMPLE_W * SAMPLE_H
last_pointer    rd 1
last_size       rd 1
end virtual

start:
        cld
        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, heading
        canvas_text 24, 302, COLOR_MUTED, hint
        ; Prime the sample before showing our grid, even on a held launch click.
        mov     edi, SYSTEM_SCREEN_POINTER
        mov     eax, SYS_SYSTEM
        syscall
        rol     eax, 16
        mov     r9d, eax
        call    update_sample
        call    present_canvas
        mov     edi, SYSTEM_WINDOW_CONTROL
        mov     esi, WINDOW_ALLOW_SHADE
        xor     edx, edx
        mov     eax, SYS_SYSTEM
        syscall
.wait:
        ; Motion wakes the foreground view. The timeout keeps tracking
        ; outside the window when another program has keyboard focus.
        mov     edi, EVENT_KEY or EVENT_POINTER_MOVE
        mov     esi, 5
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .track
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .track
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2
.track:
        mov     edi, SYSTEM_POINTER_CLIENT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax                ; shaded or minimized
        js      .suspend
        test    edx, 1                  ; keep the last sample until release
        jnz     .suspend
        call    update_sample
        test    eax, eax
        jz      .wait
        mov     edi, SYSTEM_BLIT_BITMAP
        mov     esi, BLIT_CLIENT_RELATIVE
        lea     rdx, [grid]
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .wait
.suspend:
        mov     dword [last_size], 0
        jmp     .wait

; R9D = absolute x<<16 | y. Like the original EV_MOUSE handler, retain
; the sample across redraws so a stationary pointer over the grid cannot
; magnify the result of the preceding redraw over and over.
update_sample:
        mov     r12d, r9d
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, [last_size]
        jne     .capture
        cmp     r12d, [last_pointer]
        je      .unchanged
.capture:
        mov     r13d, eax
        movzx   r8d, ax
        shr     eax, 16
        sub     r8d, SAMPLE_W
        jb      .unchanged
        sub     eax, SAMPLE_H
        jb      .unchanged
        mov     ecx, r12d
        shr     ecx, 16
        movzx   edx, r12w
        xor     edi, edi
        sub     ecx, SAMPLE_W / 2
        cmovs   ecx, edi
        cmp     ecx, r8d
        cmova   ecx, r8d
        sub     edx, SAMPLE_H / 2
        cmovs   edx, edi
        cmp     edx, eax
        cmova   edx, eax
        shl     edx, 16
        or      edx, ecx
        lea     rsi, [sample]
        mov     r10d, SAMPLE_W or (SAMPLE_H shl 16)
        ; Original SF_GET_IMAGE reads the mouse-under pixels.
        mov     edi, SYSTEM_SCREEN_READ_CLEAN
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, SAMPLE_BYTES
        jne     .unchanged
        mov     [last_pointer], r12d
        mov     [last_size], r13d

        ; The grid is also the previous sample. Touch only changed 7x7
        ; interiors, leaving the one-pixel gaps and fixed labels intact.
        lea     rsi, [sample]
        lea     rdi, [frame + GRID_OFFSET]
        xor     edx, edx
        mov     r8d, SAMPLE_H
.row:
        mov     ecx, SAMPLE_W
.pixel:
        lodsd
        cmp     eax, [rdi]
        je      .next
        mov     edx, 1
        mov     r9d, eax
        shl     r9, 32
        or      rax, r9
        assert  ZOOM = 8
        repeat ZOOM - 1
                mov     [rdi + (%-1)*STRIDE], rax
                mov     [rdi + (%-1)*STRIDE + 8], rax
                mov     [rdi + (%-1)*STRIDE + 16], rax
                mov     [rdi + (%-1)*STRIDE + 24], eax
        end repeat
.next:
        add     rdi, ZOOM * 4
        dec     ecx
        jnz     .pixel
        add     rdi, ZOOM * (STRIDE - SAMPLE_W * 4)
        dec     r8d
        jnz     .row
        mov     eax, edx
        ret
.unchanged:
        xor     eax, eax
        ret

grid:
        dd ZOOM_X, ZOOM_Y, SAMPLE_W * ZOOM, SAMPLE_H * ZOOM
        dd ZOOM_X, ZOOM_Y, CLIENT_W, CLIENT_H
        dq frame
        dd STRIDE, 0
assert $ - grid = BLIT_RECORD_BYTES

heading db 'Screen magnifier', 0
hint    db 'Hold the left mouse button to freeze the sample.', 0
include '../common/canvas.inc'

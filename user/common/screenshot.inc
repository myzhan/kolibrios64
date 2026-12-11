use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include 'window.inc'
include 'events.inc'
include 'system.inc'
include 'screen.inc'

SYS_STAT = 8
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9
SCREEN_W = 1024
SCREEN_H = 768
BATCH_ROWS = 4
PREVIEW_W = SCREEN_W / 4
PREVIEW_H = SCREEN_H / 4
PREVIEW_X = 24
PREVIEW_Y = 62
BUTTON_X = 320
BUTTON_Y = 72
BUTTON_STEP = 44
BUTTON_W = 232
BUTTON_H = 32
ROW_BYTES = SCREEN_W * 3
PNG_BATCH_BYTES = (ROW_BYTES + 1) * BATCH_ROWS

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
pixels       rd SCREEN_READ_MAX_PIXELS
preview      rd PREVIEW_W * PREVIEW_H
encoded      rb PNG_BATCH_BYTES + 32
path         rb 16
number_text  rb 21
stat_data    rb 128
sequence     rd 1
delay        rd 1
file_row     rd 1
adler_a      rd 1
adler_b      rd 1
message      rq 1
have_preview db 1
recording    db 1
end virtual

start:
        cld
        mov     dword [sequence], 1
if SHOT_PNG
        cmp     dword [rdi],'DIRE'
        jne     .interactive
        cmp     word [rdi+4],'CT'
        jne     .interactive
        cmp     byte [rdi+6],0
        je      .direct
.interactive:
end if
        mov     dword [delay], 1
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_shot
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [recording], 0
        je      .sleep
        mov     esi, [delay]
        test    esi, esi
        jnz     .record_interval
        inc     esi
.record_interval:
        imul    esi, EVENT_TICKS_PER_SECOND
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        cmp     byte [recording], 0
        je      .wait
        jmp     .capture
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x1c
        je      .capture
        cmp     edx, 0x3c
        je      .secondary
        cmp     edx, 0x148
        je      .increase
        cmp     edx, 0x150
        je      .decrease
        jmp     .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, BUTTON_X
        cmp     ecx, BUTTON_W
        jae     .wait
        shr     eax, 16
        sub     eax, BUTTON_Y
        cmp     eax, BUTTON_STEP * 4
        jae     .wait
        xor     edx, edx
        mov     ecx, BUTTON_STEP
        div     ecx
        cmp     edx, BUTTON_H
        jae     .wait
        test    eax, eax
        jz      .capture
        cmp     eax, 1
        je      .secondary
        cmp     eax, 2
        je      .increase
.decrease:
        cmp     dword [delay], 0
        je      .wait
        dec     dword [delay]
        jmp     .paint
.increase:
        cmp     dword [delay], 10
        jae     .wait
        inc     dword [delay]
        jmp     .paint
.capture:
        cmp     byte [recording], 0
        jne     .take
        mov     edi, SYSTEM_SCREEN_WINDOW
        mov     esi, 1
        call    system_call
        xor     edi, edi
        imul    esi, [delay], EVENT_TICKS_PER_SECOND
        inc     esi                     ; compositor flush, even at zero delay
        mov     eax, SYS_WAIT_EVENT
        syscall
.take:
        mov     edi, SYSTEM_SCREEN_CAPTURE
        call    system_call
        mov     ebx, eax
        cmp     byte [recording], 0
        jne     .check
        mov     edi, SYSTEM_SCREEN_WINDOW
        xor     esi, esi
        call    system_call
.check:
        lea     rax, [capture_error]
        test    ebx, ebx
        jnz     .failure
        call    build_preview
        lea     rax, [capture_error]
        jc      .failure
        mov     byte [have_preview], 1
if SHOT_PNG
        jmp     .save
else
        lea     rax, [captured]
        jmp     .status
end if
.secondary:
if SHOT_PNG
        xor     byte [recording], 1
        lea     rax, [recording_label]
        cmp     byte [recording], 0
        jne     .status
        lea     rax, [ready]
        jmp     .status
else
        cmp     byte [have_preview], 0
        je      .wait
end if
.save:
        call    save_shot
if SHOT_PNG
        push    rax
        mov     edi, SYSTEM_SCREEN_DROP
        call    system_call
        pop     rax
end if
        test    eax, eax
        lea     rax, [save_error]
        jnz     .failure
        lea     rax, [path]
        jmp     .status
.failure:
        mov     byte [recording], 0
.status:
        mov     [message], rax
        jmp     .paint
.exit:
        xor     edi, edi
.exit_status:
        mov     eax, SYS_EXIT
        syscall
        ud2

if SHOT_PNG
.direct:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        call    system_call
        xor     edi,edi
        mov     esi,1                   ; allow the desktop to recompose
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     edi,SYSTEM_SCREEN_CAPTURE
        call    system_call
        test    eax,eax
        jnz     .direct_status
        call    save_shot
.direct_status:
        mov     edi,eax
        jmp     .exit_status
end if

system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

; EDI source row, returns four packed BGRX rows at pixels.
read_rows:
        mov     edx, edi
        shl     edx, 16
        lea     rsi, [pixels]
        mov     r10d, SCREEN_W or (BATCH_ROWS shl 16)
        mov     edi, SYSTEM_SCREEN_CAPTURE_READ
        jmp     system_call

build_preview:
        xor     ebx, ebx
        lea     r12, [preview]
.row:
        mov     edi, ebx
        call    read_rows
        cmp     eax, SCREEN_W * BATCH_ROWS * 4
        jne     .error
        lea     rsi, [pixels]
        mov     ecx, PREVIEW_W
.pixel:
        mov     eax, [rsi]
        mov     [r12], eax
        add     rsi, 16
        add     r12, 4
        dec     ecx
        jnz     .pixel
        add     ebx, BATCH_ROWS
        cmp     ebx, SCREEN_H
        jb      .row
        clc
        ret
.error:
        stc
        ret

paint_shot:
        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, heading
        mov     edi, 24
        mov     esi, 36
        mov     edx, COLOR_MUTED
        mov     rcx, [message]
        call    draw_text
        canvas_box PREVIEW_X, PREVIEW_Y, PREVIEW_W, PREVIEW_H, COLOR_PANEL
        cmp     byte [have_preview], 0
        je      .buttons
        lea     rsi, [preview]
        lea     rdi, [frame + (PREVIEW_Y * CLIENT_W + PREVIEW_X) * 4]
        mov     edx, PREVIEW_H
.preview:
        mov     ecx, PREVIEW_W
        rep movsd
        add     rdi, STRIDE - PREVIEW_W * 4
        dec     edx
        jnz     .preview
.buttons:
        xor     ebx, ebx
.button:
        imul    r12d, ebx, BUTTON_STEP
        add     r12d, BUTTON_Y
        canvas_box BUTTON_X, r12d, BUTTON_W, BUTTON_H, COLOR_SELECTED
        lea     rax, [button_labels]
        mov     rcx, [rax + rbx * 8]
        mov     edi, BUTTON_X + 8
        lea     esi, [r12 + 8]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, 4
        jb      .button
        mov     eax, [delay]
        lea     rdi, [number_text]
        call    format_decimal
        canvas_text 320, 254, COLOR_MUTED, delay_label
        canvas_text 488, 254, COLOR_TEXT, number_text
        jmp     present_canvas

; Numbered FAT32 paths prevent overwriting existing shots.
next_path:
.next:
        mov     eax, [sequence]
        cmp     eax, 9999
        ja      .full
        lea     rdi, [path]
        lea     rsi, [path_template]
        mov     ecx, path_template_end - path_template
        rep     movsb
        lea     rdi, [path + 9]
        mov     ecx, 10
        mov     esi, 4
.digit:
        xor     edx, edx
        div     ecx
        add     dl, '0'
        dec     rdi
        mov     [rdi], dl
        dec     esi
        jnz     .digit
        lea     rdi, [path]
        lea     rsi, [stat_data]
        mov     eax, SYS_STAT
        syscall
        cmp     rax, -3
        je      .found
        test    rax, rax
        js      .out
        inc     dword [sequence]
        jmp     .next
.found:
        xor     eax, eax
.out:
        ret
.full:
        mov     eax, -2
        ret

save_shot:
        call    next_path
        test    eax, eax
        jnz     .out
        mov     edi, STREAM_BEGIN
        lea     rsi, [path]
        mov     edx, 1
        call    mutate
        test    eax, eax
        jnz     .out
        lea     rsi, [image_header]
        mov     edx, image_header_end - image_header
        call    append
        test    eax, eax
        jnz     .cancel
        call    save_pixels
        test    eax, eax
        jnz     .cancel
        mov     edi, STREAM_COMMIT
        call    mutate
        test    eax, eax
        jnz     .cancel
        inc     dword [sequence]
.out:
        ret
.cancel:
        mov     ebx, eax
        mov     edi, STREAM_CANCEL
        call    mutate
        mov     eax, ebx
        ret

append:
        mov     edi, STREAM_APPEND
mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

; ESI points to packed BGRX, RDI to output. The format selects channel order.
pack_row:
        mov     ecx, SCREEN_W
.pixel:
        lodsd
if SHOT_PNG
        rol     eax, 16
        stosb
        shr     eax, 24
        stosb
        mov     al, [rsi - 4]
        stosb
else
        stosw
        shr     eax, 16
        stosb
end if
        dec     ecx
        jnz     .pixel
        ret

if SHOT_PNG
include 'screenshot-png.inc'
heading           db 'EasyShot', 0
secondary_label   db 'Record / stop (F2)', 0
recording_label   db 'Recording desktop frames', 0
path_template     db '/EASY0000.PNG', 0
else
include 'screenshot-bmp.inc'
heading           db 'Screenshooter', 0
secondary_label   db 'Save BMP (F2)', 0
captured          db 'Preview ready. Press F2 to save.', 0
path_template     db '/SHOT0000.BMP', 0
end if
path_template_end:
capture_label     db 'Screenshot (Enter)', 0
increase_label    db 'Increase delay (Up)', 0
decrease_label    db 'Decrease delay (Down)', 0
delay_label       db 'Delay in seconds', 0
ready             db 'Ready', 0
capture_error     db 'Could not read the desktop', 0
save_error        db 'Could not save the screenshot', 0
align 8
button_labels     dq capture_label, secondary_label, increase_label, decrease_label
include 'canvas.inc'

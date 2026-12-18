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
include 'display-mode.inc'
if SHOT_PNG = 0
include 'keyboard-layout.inc'
include 'clipboard.inc'
include 'cjk16.inc'
LINE_EDIT_UTF8 = 1
TEXT_UNICODE_UTF8 = 1
end if

SYS_STAT = 8
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9
PREVIEW_W = 256
PREVIEW_H = 192
PREVIEW_X = 24
PREVIEW_Y = 62
BUTTON_X = 320
BUTTON_Y = 72
BUTTON_STEP = 44
BUTTON_W = 232
BUTTON_H = 32
; Each input buffer contains whole rows. Budget up to three BMP padding
; bytes per row, or one PNG filter byte plus the block and chunk headers.
MAX_BATCH_ROWS = SCREEN_READ_MAX_PIXELS / DISPLAY_LOGICAL_MIN_WIDTH
ENCODED_BYTES = SCREEN_READ_MAX_PIXELS * 3 + MAX_BATCH_ROWS * 3 + 32
assert DISPLAY_MAX_WIDTH <= SCREEN_READ_MAX_PIXELS
assert ENCODED_BYTES <= 65535

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
pixels       rd SCREEN_READ_MAX_PIXELS
preview      rd PREVIEW_W * PREVIEW_H
encoded      rb ENCODED_BYTES
if SHOT_PNG
path         rb 16
else
SHOT_PATH_CHARS = 260
SHOT_PATH_MAX = 4*SHOT_PATH_CHARS
path         rb SHOT_PATH_MAX+1
shot_pattern rb SHOT_PATH_MAX+1
shot_edit    rb SHOT_PATH_MAX+1
shot_first   rb 12
shot_width_s rb 12
shot_ticks   rb 12
address_view rb 51*4+1
shot_keys    rb 2
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
cjk16_storage
shot_digits  rd 1
shot_deadline rq 1
shot_autosave rb 1
shot_field   rb 1
shot_bad     rb 1
input_len    rd 1
cursor       rd 1
first_col    rd 1
select_all   rb 1
end if
number_text  rb 21
stat_data    rb 128
sequence     rd 1
delay        rd 1
file_row     rd 1
shot_width   rd 1
shot_height  rd 1
batch_rows   rd 1
batch_count  rd 1
batch_bytes  rd 1
header_copy  rb 54
adler_a      rd 1
adler_b      rd 1
message      rq 1
have_preview db 1
recording    db 1
assert $ <= 0x100800000 - 0x4000  ; leave the native stack intact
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
        mov     dword [delay], 1
else
        lea     rsi,[shot_default]
        lea     rdi,[shot_pattern]
        call    shot_copy
        mov     dword [shot_digits],4
        mov     dword [delay],EVENT_TICKS_PER_SECOND
end if
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_shot
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [recording], 0
        je      .sleep
if SHOT_PNG
        mov     esi, [delay]
        test    esi, esi
        jnz     .record_interval
        inc     esi
.record_interval:
        imul    esi, EVENT_TICKS_PER_SECOND
else
        ; Pointer motion must not keep restarting the autoshoot interval.
        call    shot_timeout
        mov     edi,EVENT_MASK
end if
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
if SHOT_PNG
        mov     eax, SYS_READ_KEY
        syscall
else
        mov     edi,SYSTEM_READ_KEY_TEXT
        call    system_call
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        jne     .key_ready
        mov     ecx,edx
        shr     edx,8
        and     edx,1
        lea     rdi,[shot_keys]
        test    cl,0x80
        setz    byte [rdi+rdx]
        jmp     .wait
.key_ready:
        test    dl,0x80
        jnz     .wait
        cmp     byte [shot_field],0
        jne     .editing
        cmp     edx,0x3d
        je      .settings
        cmp     edx,0x3e
        je      .autosave
        cmp     edx,0x3f
        je      .autoshoot
end if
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
if SHOT_PNG = 0
        cmp     byte [shot_field],0
        jne     .edit_click
        mov     ecx,eax
        shr     ecx,16
        sub     ecx,278
        cmp     ecx,30
        jb      .controls
end if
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
if SHOT_PNG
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
else
        jmp     .decrease
include '../scrshoot/controls.inc'
end if
.capture:
        cmp     byte [recording], 0
        jne     .take
        mov     edi, SYSTEM_SCREEN_WINDOW
        mov     esi, 1
        call    system_call
        xor     edi, edi
if SHOT_PNG
        imul    esi, [delay], EVENT_TICKS_PER_SECOND
else
        mov     esi,[delay]
end if
        inc     esi                     ; compositor flush, even at zero delay
        mov     eax, SYS_WAIT_EVENT
        syscall
.take:
        call    take_snapshot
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
        cmp     byte [recording],0
        jne     .save
        cmp     byte [shot_autosave],0
        jne     .save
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
        cmp     byte [recording],0
        jne     .wait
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
if SHOT_PNG = 0
        mov     qword [shot_deadline],0
end if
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
        call    take_snapshot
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

take_snapshot:
        mov     edi, SYSTEM_SCREEN_CAPTURE
        call    system_call
        test    eax, eax
        jnz     .out
        mov     eax, edx
        movzx   edx, ax
        shr     eax, 16
        cmp     edx, DISPLAY_LOGICAL_MIN_WIDTH
        jb      .unsupported
        cmp     edx, DISPLAY_MAX_WIDTH
        ja      .unsupported
        cmp     eax, DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .unsupported
        cmp     eax, DISPLAY_MAX_HEIGHT
        ja      .unsupported
        mov     [shot_width], edx
        mov     [shot_height], eax
        mov     eax, SCREEN_READ_MAX_PIXELS
        xor     edx, edx
        div     dword [shot_width]
        mov     [batch_rows], eax
        xor     eax, eax
.out:
        ret
.unsupported:
        mov     edi, SYSTEM_SCREEN_DROP
        call    system_call
        mov     eax, -9
        ret

; EDI first row, ECX requested rows. A partial final batch is legal.
read_rows:
        mov     eax, [shot_height]
        sub     eax, edi
        cmp     ecx, eax
        cmova   ecx, eax
        mov     [batch_count], ecx
        mov     edx, edi
        shl     edx, 16
        lea     rsi, [pixels]
        mov     r10d, ecx
        shl     r10d, 16
        or      r10d, [shot_width]
        mov     edi, SYSTEM_SCREEN_CAPTURE_READ
        call    system_call
        mov     ecx, [batch_count]
        imul    ecx, [shot_width]
        shl     ecx, 2
        cmp     eax, ecx
        ret

build_preview:
        lea     rdi, [preview]
        mov     ecx, PREVIEW_W * PREVIEW_H
        mov     eax, COLOR_PANEL
        rep     stosd
        ; Fit the entire snapshot inside the preview with centered margins.
        mov     r13d, PREVIEW_W
        mov     r14d, PREVIEW_H
        imul    eax, [shot_height], PREVIEW_W
        imul    ecx, [shot_width], PREVIEW_H
        xor     edx, edx
        cmp     eax, ecx
        ja      .fit_height
        div     dword [shot_width]
        mov     r14d, eax
        jmp     .center
.fit_height:
        mov     eax, ecx
        div     dword [shot_height]
        mov     r13d, eax
.center:
        mov     eax, PREVIEW_H
        sub     eax, r14d
        shr     eax, 1
        imul    eax, PREVIEW_W
        mov     ecx, PREVIEW_W
        sub     ecx, r13d
        shr     ecx, 1
        add     eax, ecx
        lea     r12, [preview]
        lea     r12, [r12+rax*4]
        xor     ebx, ebx
.row:
        mov     eax, ebx
        imul    eax, [shot_height]
        xor     edx, edx
        div     r14d
        mov     edi, eax
        mov     ecx, 1
        call    read_rows
        jne     .error
        lea     rsi, [pixels]
        mov     rdi, r12
        xor     ecx, ecx
.pixel:
        mov     eax, ecx
        imul    eax, [shot_width]
        xor     edx, edx
        div     r13d
        mov     eax, [rsi+rax*4]
        stosd
        inc     ecx
        cmp     ecx, r13d
        jb      .pixel
        add     r12, PREVIEW_W * 4
        inc     ebx
        cmp     ebx, r14d
        jb      .row
        clc
        ret
.error:
        stc
        ret

paint_shot:
        call    clear_canvas
if SHOT_PNG = 0
        cmp     byte [shot_field],0
        jne     shot_settings_paint
end if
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
if SHOT_PNG = 0
        call    shot_controls_paint
end if
        jmp     present_canvas

; Numbered FAT32 paths prevent overwriting existing shots.
next_path:
.next:
if SHOT_PNG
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
else
        call    shot_expand
        jc      .full
end if
        lea     rdi, [path]
        lea     rsi, [stat_data]
        mov     eax, SYS_STAT
        syscall
        cmp     rax, -3
        je      .found
        test    rax, rax
        js      .out
if SHOT_PNG = 0
        cmp     dword [shot_digits],0
        je      .full
end if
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
        lea     rdi, [header_copy]
        mov     ecx, image_header_end - image_header
        rep     movsb
        call    prepare_header
        lea     rsi, [header_copy]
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
if SHOT_PNG = 0
        cmp     dword [shot_digits],0
        je      .out
end if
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
        mov     ecx, [shot_width]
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
include '../scrshoot/settings.inc'
end if
path_template_end:
capture_label     db 'Screenshot (Enter)', 0
increase_label    db 'Increase delay (Up)', 0
decrease_label    db 'Decrease delay (Down)', 0
if SHOT_PNG
delay_label       db 'Delay in seconds', 0
else
delay_label       db 'Delay (1/100 s)', 0
end if
ready             db 'Ready', 0
capture_error     db 'Could not read the desktop', 0
save_error        db 'Could not save the screenshot', 0
align 8
button_labels     dq capture_label, secondary_label, increase_label, decrease_label
include 'canvas.inc'

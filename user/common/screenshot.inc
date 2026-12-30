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
include 'keyboard-layout.inc'
include 'clipboard.inc'
include 'cjk16.inc'
LINE_EDIT_UTF8 = 1
TEXT_UNICODE_UTF8 = 1

SYS_STAT = 8
include 'screenshot-buffer.inc'
PREVIEW_W = 256
PREVIEW_H = 192
PREVIEW_X = 24
PREVIEW_Y = 62
BUTTON_X = 320
BUTTON_Y = 72
BUTTON_STEP = 44
BUTTON_W = 232
BUTTON_H = 32

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
shot_origin  rd 1
full_w       rd 1
full_h       rd 1
fit_w        rd 1
fit_h        rd 1
fit_x        rd 1
fit_y        rd 1
corner_x     rd 1
corner_y     rd 1
last_x       rd 1
last_y       rd 1
selecting    rb 1
snapshot_storage
preview      rd PREVIEW_W * PREVIEW_H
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
number_text  rb 21
stat_data    rb 128
sequence     rd 1
delay        rd 1
message      rq 1
have_preview db 1
recording    db 1
assert $ <= 0x100800000 - 0x4000  ; leave the native stack intact
end virtual

start:
        cld
        mov     rbx,rdi
        mov     dword [sequence], 1
        lea     rsi,[shot_default]
        lea     rdi,[shot_pattern]
        call    shot_copy
        mov     dword [shot_digits],4
        mov     dword [delay],EVENT_TICKS_PER_SECOND
        test    rbx,rbx
        jz      .interactive
        cmp     dword [rbx],'DIRE'
        jne     .interactive
        cmp     word [rbx+4],'CT'
        jne     .interactive
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        call    system_call
        test    rax,rax
        jnz     .direct_error
        xor     edi,edi
        mov     esi,1
        mov     eax,SYS_WAIT_EVENT
        syscall
        call    take_snapshot
        test    eax,eax
        jnz     .direct_error
        call    save_shot
        test    eax,eax
        jz      .exit
.direct_error:
        mov     edi,1
        jmp     .exit_status
.interactive:
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_shot
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [recording], 0
        je      .sleep
        ; Pointer motion must not keep restarting the autoshoot interval.
        call    shot_timeout
        mov     edi,EVENT_MASK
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
        cmp     edx,0x40
        je      .whole
        cmp     edx,0x2e
        jne     @f
        cmp     word [shot_keys],0
        jne     .copy
@@:
        cmp     edx,0x3d
        je      .settings
        cmp     edx,0x3e
        je      .autosave
        cmp     edx,0x3f
        je      .autoshoot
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
        cmp     byte [shot_field],0
        jne     .edit_click
        cmp     byte [have_preview],0
        je      .buttons
        cmp     byte [recording],0
        jne     .buttons
        movzx   ecx,ax
        sub     ecx,PREVIEW_X
        cmp     ecx,PREVIEW_W
        jae     .buttons
        mov     ecx,eax
        shr     ecx,16
        sub     ecx,PREVIEW_Y
        cmp     ecx,PREVIEW_H
        jae     .buttons
        call    shot_corner
        test    rax,rax
        jz      .wait
        jmp     .status
.buttons:
        mov     ecx,eax
        shr     ecx,16
        sub     ecx,278
        cmp     ecx,30
        jb      .controls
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
        jmp     .decrease
include '../scrshoot/controls.inc'
.whole:
        cmp     byte [have_preview],0
        je      .wait
        call    shot_whole
        lea     rax,[captured]
        jmp     .status
.copy:
        cmp     byte [have_preview],0
        je      .wait
        cmp     byte [recording],0
        jne     .wait
        cmp     byte [selecting],1
        je      .wait
        mov     esi,[shot_origin]
        mov     edx,[shot_height]
        shl     edx,16
        or      edx,[shot_width]
        mov     edi,SYSTEM_CLIP_CAPTURE
        call    system_call
        test    rax,rax
        lea     rax,[copied]
        jz      .status
        lea     rax,[copy_error]
        jmp     .status
.capture:
        cmp     byte [recording], 0
        jne     .take
        mov     edi, SYSTEM_SCREEN_WINDOW
        mov     esi, 1
        call    system_call
        xor     edi, edi
        mov     esi,[delay]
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
        mov     byte [have_preview],0
        mov     byte [selecting],0
        mov     eax,[shot_width]
        mov     [full_w],eax
        mov     eax,[shot_height]
        mov     [full_h],eax
        call    build_preview
        lea     rax, [capture_error]
        jc      .failure
        mov     byte [have_preview], 1
        cmp     byte [recording],0
        jne     .save
        cmp     byte [shot_autosave],0
        jne     .save
        lea     rax, [captured]
        jmp     .status
.secondary:
        cmp     byte [selecting],1
        je      .wait
        cmp     byte [recording],0
        jne     .wait
        cmp     byte [have_preview], 0
        je      .wait
.save:
        call    save_shot
        test    eax, eax
        lea     rax, [save_error]
        jnz     .failure
        mov     qword [shot_deadline],0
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

include 'screenshot-stream.inc'
include '../scrshoot/selection.inc'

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
        mov     [fit_w],r13d
        mov     [fit_h],r14d
        mov     eax, PREVIEW_H
        sub     eax, r14d
        shr     eax, 1
        lea     edx,[rax+PREVIEW_Y]
        mov     [fit_y],edx
        imul    eax, PREVIEW_W
        mov     ecx, PREVIEW_W
        sub     ecx, r13d
        shr     ecx, 1
        lea     edx,[rcx+PREVIEW_X]
        mov     [fit_x],edx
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
        cmp     byte [shot_field],0
        jne     shot_settings_paint
        canvas_text 24, 18, COLOR_TITLE, heading
        cmp     byte [have_preview],0
        je      @f
        canvas_text 24, 254, COLOR_MUTED, selection_help
@@:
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
        call    shot_mark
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
        call    shot_controls_paint
        jmp     present_canvas

; Numbered FAT32 paths prevent overwriting existing shots.
next_path:
.next:
        call    shot_expand
        jc      .full
        lea     rdi, [path]
        lea     rsi, [stat_data]
        mov     eax, SYS_STAT
        syscall
        cmp     rax, -3
        je      .found
        test    rax, rax
        js      .out
        cmp     dword [shot_digits],0
        je      .full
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
        lea     rsi, [path]
        call    write_snapshot
        test    eax, eax
        jnz     .out
        cmp     dword [shot_digits],0
        je      .out
        inc     dword [sequence]
.out:
        ret

include 'screenshot-bmp.inc'
heading           db 'Screenshooter', 0
secondary_label   db 'Save BMP (F2)', 0
captured          db 'Preview ready. Press F2 to save.', 0
include '../scrshoot/settings.inc'
capture_label     db 'Screenshot (Enter)', 0
increase_label    db 'Increase delay (Up)', 0
decrease_label    db 'Decrease delay (Down)', 0
delay_label       db 'Delay (1/100 s)', 0
ready             db 'Ready', 0
copied            db 'Image copied to clipboard.',0
copy_error        db 'Clipboard copy failed.',0
other_corner      db 'Click the opposite corner or press F6 to reset.',0
region_ready      db 'Selection ready. F2 saves, Ctrl+C copies, F6 resets.',0
selection_help    db 'Two corners   Ctrl+C Copy   F6 Reset',0
capture_error     db 'Could not read the desktop', 0
save_error        db 'Could not save the screenshot', 0
align 8
button_labels     dq capture_label, secondary_label, increase_label, decrease_label
include 'canvas.inc'

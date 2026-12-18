; Native image viewer shared by Kolibri Image Viewer and zSea.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/display-mode.inc'
include '../common/dirent.inc'

SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_STAT = 8
PATH_BYTES = PROCESS_PATH_BYTES
HEADER_BYTES = 4096
IMAGE_INPUT_BYTES = 4096
MAX_DIMENSION = 8192
VIEW_X = 16
VIEW_Y = 46
VIEW_W = 608
VIEW_H = 228
KEYBOARD_STEP = 32
; Share one full-width export scanline with the fullscreen upload buffer.
FULL_BUFFER_PIXELS = MAX_DIMENSION
assert FULL_BUFFER_PIXELS >= DISPLAY_MAX_WIDTH
TOOL_STEP = 51
TOOL_WIDTH = 49
TOOL_COUNT = 12

virtual at 0x100600000
frame         rd CLIENT_W * CLIENT_H
tile          rd BACKGROUND_TILE_MAX * BACKGROUND_TILE_MAX
full_pixels   rd FULL_BUFFER_PIXELS
file_header   rb HEADER_BYTES
kiv_raster_bytes rq 1
kiv_decoded_image rb 32
scanline      rb MAX_DIMENSION * 8 + 1
png_storage
inflate_storage
gif_storage
gif_lzw_storage
image_rows_a  rq MAX_DIMENSION
image_rows_b  rq MAX_DIMENSION
image_input:
  .data       rb IMAGE_INPUT_BYTES + 3
  .fd         rd 1
  .start      rd 1
  .end        rd 1
current       rb IMAGE_RECORD_BYTES
pending       rb IMAGE_RECORD_BYTES
request       rb PATH_BYTES
sort_compare_fn rq 1
path          rb PATH_BYTES
directory     rb PATH_BYTES
record        rb UTF8_DIRENT_LONG_SIZE
alias_name    rb 13
best_name     rb PATH_BYTES
if defined ZSEA_VIEWER
best_key      rq 1
end if
end_name      rb PATH_BYTES
if defined ZSEA_VIEWER
end_key       rq 1
current_key   rq 1
candidate_key rq 1
file_stat     rb 64
sort_mode     db 1
sort_choice   db 1
zsea_options  rd 3
zsea_pending  rd 3
zsea_option   rd 1
zsea_number   rb 16
zsea_zoom_text rb 16
zsea_ini      rb ZSEA_INI_CAPACITY
zsea_row_keys rd 2
zsea_rows     rd 2 * MAX_DIMENSION
end if
rgb_dim       rb 24
status_text   rq 1
gif_deadline  rq 1
spectrum_phase db 1
spectrum_raw  rb SPECTRUM_BYTES
spectrum_pending rb SPECTRUM_BYTES
slide_deadline rq 1
render_dst    rq 1
render_stride rd 1
render_width  rd 1
render_height rd 1
source_width  rd 1
source_height rd 1
source_x      rd 1
source_y      rd 1
full_left     rd 1
full_top      rd 1
full_width    rd 1
full_height   rd 1
full_capacity rd 1
full_count    rd 1
full_first    rd 1
full_row      rd 1
full_reverse  db 1
cache_y       rd 1
pan_x         rd 1
pan_y         rd 1
path_length   rd 1
wall_mode     rd 1
turn_buffer   rq 1
view_width    rd 1
view_height   rd 1
raster_width  rd 1
raster_height rd 1
crop_x        rd 1
crop_y        rd 1
selection_x0  rd 1
selection_y0  rd 1
selection_x1  rd 1
selection_y1  rd 1
viewport_x    rd 1
viewport_y    rd 1
selection_ink rd VIEW_W
export_storage
icon_storage
selection     db 1
turn          db 1
direction     rd 1
dir_fd        rd 1
edit_open     db 1
native_size   db 1
if defined ZSEA_VIEWER
zoom_percent  rd 1
zsea_ctrl     rb 2
wall_thread   rq 1
wall_frame    rq 1
wall_result   rb 1
wall_choice   rb 1
wall_group    rb 1
wall_anchor   rb 1
wall_color    rd 1
wall_rgb      rb 7
end if
flip_x        db 1
flip_y        db 1
slideshow     db 1
wall_restore db 1
wall_param rb PATH_BYTES+4
align 16
bg_settings_base = $
assert bg_settings_base + SETUP_INI_CAP <= 0x1007ef000
end virtual
include '../common/background-settings.inc'

start:
        cld
        call    bind_sort_utf8
        test    rax,rax
        lea     rdx,[sort_compare_utf8]
        cmovz   rax,rdx
        mov     [sort_compare_fn],rax
        lea     rbp, [current]
        mov     dword [rbp + image_fd], -1
if defined ZSEA_VIEWER
        push    rdi
        mov     byte [sort_mode], ZSEA_SORT_TYPE
        mov     dword [zsea_options + ZSEA_DELAY], 500
        mov     dword [zsea_options + ZSEA_PAN], 10
        mov     byte [wall_anchor],4
        mov     dword [wall_color],0xffffff
        call    zsea_load_settings
        pop     rdi
end if
        mov     rsi, rdi
        cmp     byte [rsi], 0
        je      .await_path
        cmp     byte [rsi], 92
        jne     .copy_arg
        mov     al, [rsi + 1]
        or      al, 0x20
        cmp     al, 't'
        je      .tile_arg
        cmp     al, 's'
        jne     .copy_arg
        mov     dword [wall_mode], BACKGROUND_STRETCH
        jmp     .wall_arg
.tile_arg:
        mov     dword [wall_mode], BACKGROUND_TILE
.wall_arg:
        ; ESkin's double-underscore form replays the saved recipe.
        cmp     word [rsi+2],'__'
        sete    byte [wall_restore]
        add     rsi, 2
.prefix:
        cmp     byte [rsi], ' '
        je      .skip_prefix
        cmp     byte [rsi], '_'
        jne     .copy_arg
.skip_prefix:
        inc     rsi
        jmp     .prefix
.copy_arg:
        lea     rdi, [request]
        mov     ecx, PATH_BYTES - 1
        xor     ah, ah
        cmp     byte [rsi], '"'
        jne     .arg_char
        inc     rsi
        mov     ah, '"'
.arg_char:
        lodsb
        test    al, al
        jz      .open_arg
        cmp     al, ah
        je      .open_arg
        stosb
        loop    .arg_char
.open_arg:
        mov     byte [rdi], 0
        call    open_image
        cmp     dword [wall_mode], 0
        je      .paint
        test    eax, eax
        jnz     .exit
        call    apply_wallpaper
        jmp     .exit
.await_path:
        mov     byte [edit_open], 1
.paint:
        mov     byte [selection], 0
        call    paint_viewer
.wait:
        mov     edi, EVENT_MASK
if defined ZSEA_VIEWER
        cmp     qword [wall_thread],0
        je      .wait_events
        or      edi,EVENT_REDRAW
.wait_events:
end if
        call    viewer_wait
if defined ZSEA_VIEWER
        cmp     byte [wall_result],0
        jne     .wall_done
end if
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .click
        cmp     byte [selection], 1
        je      .drag_selection
        call    viewer_due
        cmp     eax, 1
        je      .next
        cmp     eax, 2
        jne     .wait
        call    viewer_advance
        call    refresh_turn
        jmp     .paint
if defined ZSEA_VIEWER
; Track each Ctrl in queue order, including releases while fullscreen or
; editing. A live modifier query may already see the end of a queued chord.
.read_key:
        mov     eax, SYS_READ_KEY
        syscall
        mov     ecx, edx
        and     ecx, 0x7f
        cmp     ecx, 0x1d
        jne     .key_ready
        mov     ecx, edx
        shr     ecx, 8
        and     ecx, 1
        lea     rdi, [zsea_ctrl]
        test    dl, 0x80
        setz    byte [rdi + rcx]
.key_ready:
        ret
end if
.key:
if defined ZSEA_VIEWER
        call    .read_key
else
        mov     eax, SYS_READ_KEY
        syscall
end if
        test    edx, 0x80
        jnz     .wait
        cmp     byte [edit_open], 0
        jne     .input
        cmp     edx, 1
        jne     .crop_key
if defined ZSEA_VIEWER
        cmp     byte [slideshow], 0
        jne     .slide
end if
        cmp     byte [selection], 0
        jne     .paint
        jmp     .exit_ok
.crop_key:
if defined ZSEA_VIEWER
        cmp     edx, 0x11c              ; keypad Enter
        je      .fullscreen
        cmp     edx, 0x1c
        je      .fullscreen
        cmp     edx, 0x147
        je      .first
        cmp     edx, 0x14f
        je      .last
        cmp     edx, 0x137
        je      .slide
        cmp     edx, 0x1f               ; S
        je      .sort_mode
        cmp     edx, 0x18               ; O
        jne     .view_keys
        cmp     word [zsea_ctrl], 0
        jne     .open
        jmp     .options
.view_keys:
        ; zSea key.inc accepts both keyboard and keypad zoom controls.
        cmp     edx, 0x37               ; keypad multiply
        je      .fit
        cmp     edx, 0x2b               ; backslash
        je      .actual
        cmp     edx, 0x135              ; keypad divide
        je      .actual
        cmp     edx, 0x4e
        je      .zoom_in
        cmp     edx, 0x4a
        je      .zoom_out
        cmp     al, '0'
        je      .fit
        cmp     al, '/'
        je      .actual
        cmp     al, '|'
        je      .actual
        cmp     al, '+'
        je      .zoom_in
        cmp     al, '-'
        je      .zoom_out
        cmp     al, 'i'
        je      .file_info
        cmp     al, 'I'
        je      .file_info
        cmp     edx, 0x39
        jne     .open_key
        cmp     byte [slideshow], 0
        jne     .slide
.open_key:
else
        cmp     edx, 0x1c
        je      .crop
end if
        cmp     edx, 0x3d
        je      .open
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x149
        je      .previous
        cmp     edx, 0x151
        je      .next
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x57
        je      .fullscreen
        or      al, 0x20
        cmp     al, 'f'
        je      .scale
        cmp     al, 'h'
        je      .flip_h
        cmp     al, 'v'
        je      .flip_v
        cmp     al, 's'
        je      .slide
        cmp     al, 'w'
        je      .wall
        cmp     al, 'r'
        je      .rotate_right
        cmp     al, 'l'
        je      .rotate_left
        cmp     al, 'c'
        je      .crop
        jmp     .wait
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
if defined ZSEA_VIEWER
        cmp     byte [edit_open], 4
        je      .sort_pointer
        cmp     byte [edit_open], 5
        je      .option_pointer
end if
        cmp     byte [edit_open], 0
        jne     .wait
        mov     r10d, eax
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 8
        cmp     eax, 24
        jae     .select
        lea     eax, [rcx - 16]
        cmp     eax, TOOL_STEP * TOOL_COUNT
        jae     .wait
        xor     edx, edx
        mov     ecx, TOOL_STEP
        div     ecx
        cmp     edx, TOOL_WIDTH
        jae     .wait
        lea     rcx, [actions]
        jmp     qword [rcx + rax*8]
.select:
        mov     eax, r10d
        call    select_start
        jmp     .wait
.drag_selection:
        call    select_motion
        jmp     .wait
.crop:
        cmp     byte [selection], 2
        jne     .wait
        call    apply_crop
        jmp     .paint
.open:
        mov     byte [edit_open], 1
        jmp     .prepare_prompt
.save:
        cmp     dword [rbp + image_fd], 0
        jl      .wait
        mov     byte [edit_open], 2
.prepare_prompt:
        mov     byte [slideshow], 0
        mov     dword [path_length], 0
        mov     byte [request], 0
        jmp     .paint
if defined ZSEA_VIEWER
.file_info:
        cmp     dword [rbp + image_fd], 0
        jl      .wait
        mov     byte [edit_open], 3
        jmp     .paint
.sort_mode:
        mov     al,[sort_mode]
        mov     [sort_choice],al
        mov     byte [edit_open],4
        jmp     .paint
.sort_key:
        call    zsea_sort_key
        jmp     .paint
.sort_pointer:
        call    zsea_sort_click
        jmp     .paint
.options:
        call    zsea_open_options
        jmp     .paint
.option_key:
        call    zsea_option_key
        jmp     .paint
.option_pointer:
        call    zsea_option_click
        jmp     .paint
end if
.input:
if defined ZSEA_VIEWER
        cmp     byte [edit_open], 3
        je      .cancel
        cmp     byte [edit_open], 4
        je      .sort_key
        cmp     byte [edit_open], 5
        je      .option_key
end if
        cmp     edx, 1
        je      .cancel
        cmp     edx, 0x1c
        je      .submit
        mov     ecx, [path_length]
        lea     rdi, [request]
        cmp     edx, 0x0e
        je      .erase
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        cmp     ecx, PATH_BYTES - 1
        jae     .wait
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .edit
.erase:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.edit:
        mov     [path_length], ecx
        mov     byte [rdi + rcx], 0
        jmp     .paint
.cancel:
        mov     byte [edit_open], 0
        jmp     .paint
.submit:
        cmp     byte [edit_open], 2
        mov     byte [edit_open], 0
        je      .export
        call    open_image
        jmp     .paint
.export:
        call    export_image
        jmp     .paint
.left:
if defined ZSEA_VIEWER
        mov     eax, -1
        imul    eax, [zsea_options + ZSEA_PAN]
        add     [pan_x], eax
else
        cmp     byte [native_size], 0
        je      .previous
        sub     dword [pan_x], KEYBOARD_STEP
end if
        jmp     .paint
.right:
if defined ZSEA_VIEWER
        mov     eax, [zsea_options + ZSEA_PAN]
        add     [pan_x], eax
else
        cmp     byte [native_size], 0
        je      .next
        add     dword [pan_x], KEYBOARD_STEP
end if
        jmp     .paint
.up:
if defined ZSEA_VIEWER
        mov     eax, [zsea_options + ZSEA_PAN]
        sub     [pan_y], eax
else
        sub     dword [pan_y], KEYBOARD_STEP
end if
        jmp     .paint
.down:
if defined ZSEA_VIEWER
        mov     eax, [zsea_options + ZSEA_PAN]
        add     [pan_y], eax
else
        add     dword [pan_y], KEYBOARD_STEP
end if
        jmp     .paint
if defined ZSEA_VIEWER
.first:
        mov     edi, 2
        jmp     .neighbor
.last:
        mov     edi, -2
        jmp     .neighbor
.fit:
        xor     eax, eax
        jmp     .set_zoom
.actual:
        mov     eax, 100
        jmp     .set_zoom
.zoom_in:
        mov     ecx, 1
        jmp     .adjust_zoom
.zoom_out:
        mov     ecx, -1
.adjust_zoom:
        call    zsea_next_zoom
.set_zoom:
        mov     [zoom_percent], eax
        mov     dword [pan_x], 0
        mov     dword [pan_y], 0
        jmp     .paint
end if
.previous:
        mov     edi, -1
        jmp     .neighbor
.next:
        mov     edi, 1
.neighbor:
        mov     qword [slide_deadline], 0
        call    navigate_image
        jmp     .paint
.scale:
if defined ZSEA_VIEWER
        cmp     dword [zoom_percent], 0
        je      .actual
        jmp     .fit
else
        xor     byte [native_size], 1
        jmp     .paint
end if
.flip_h:
        xor     byte [flip_x], 1
        jmp     .paint
.flip_v:
        xor     byte [flip_y], 1
        jmp     .paint
.rotate_right:
        mov     eax, 1
        jmp     .rotate
.rotate_left:
        mov     eax, -1
.rotate:
        cmp     dword [rbp + image_fd], 0
        jl      .wait
        call    turn_image
        jmp     .paint
.slide:
        cmp     dword [rbp + image_fd], 0
        jl      .wait
        xor     byte [slideshow], 1
        mov     qword [slide_deadline], 0
        jmp     .paint
.wall:
if defined ZSEA_VIEWER
        cmp     dword [rbp+image_fd],0
        jl      .wait
        call    zsea_wall_open
        jmp     .wait
.wall_done:
        ; The viewer owns the decoder. Apply the choice to the image on
        ; display at confirmation, never to stale worker-side pointers.
        mov     al,[wall_result]
        mov     byte [wall_result],0
        mov     qword [wall_thread],0
        cmp     al,1
        je      .wall_apply
        cmp     al,2
        je      .wait
        lea     rax,[wall_window_error]
        mov     [status_text],rax
        jmp     .paint
.wall_apply:
        movzx   eax,byte [wall_choice]
        lea     rdx,[wall_modes]
        movzx   eax,byte [rdx+rax]
        mov     [wall_mode],eax
else
        mov     dword [wall_mode], BACKGROUND_STRETCH
end if
        call    apply_wallpaper
        jmp     .paint
.fullscreen:
        cmp     dword [rbp + image_fd], 0
        jl      .wait
        mov     esi, FULLSCREEN_ACQUIRE_NATIVE
        call    fullscreen_call
        test    eax, eax
        jz      .full_size
        cmp     eax, -2                 ; insufficient RAM for native staging
        jne     .full_error
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen_call
        test    eax, eax
        jnz     .full_error
        mov     edx, 1024 or (768 shl 16)
.full_size:
        movzx   ecx, dx
        shr     edx, 16
        cmp     ecx, DISPLAY_LOGICAL_MIN_WIDTH
        jb      .full_release_error
        cmp     ecx, DISPLAY_MAX_WIDTH
        ja      .full_release_error
        cmp     edx, DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .full_release_error
        cmp     edx, DISPLAY_MAX_HEIGHT
        ja      .full_release_error
        mov     [full_width], ecx
        mov     [full_height], edx
        mov     eax, FULL_BUFFER_PIXELS
        xor     edx, edx
        div     ecx
        mov     [full_capacity], eax
        mov     byte [selection], 0
.full_draw:
        call    paint_fullscreen
        test    eax, eax
        jnz     .full_release_error
.full_wait:
        mov     edi, EVENT_KEY
        call    viewer_wait
        test    eax, EVENT_KEY
        jnz     .full_key
        call    viewer_due
        cmp     eax, 1
        je      .full_next
        cmp     eax, 2
        jne     .full_wait
        call    viewer_advance
        call    refresh_turn
        jmp     .full_draw
.full_key:
if defined ZSEA_VIEWER
        call    .read_key
else
        mov     eax, SYS_READ_KEY
        syscall
end if
        cmp     edx, 1
        je      .full_leave
        cmp     edx, 0x57
        je      .full_leave
if defined ZSEA_VIEWER
        cmp     edx, 0x11c
        je      .full_leave
        cmp     edx, 0x1c
        je      .full_leave
        cmp     edx, 0x137
        je      .full_slide
        cmp     edx, 0x39
        jne     .full_browse_keys
        cmp     byte [slideshow], 0
        jne     .full_slide
.full_browse_keys:
        ; full_win.inc uses the active directory order, preserving the
        ; window zoom while the image is fitted to the native display.
        cmp     edx, 0x149
        je      .full_previous
        cmp     edx, 0x151
        je      .full_next
        cmp     edx, 0x147
        je      .full_first
        cmp     edx, 0x14f
        jne     .full_arrows
        mov     edi, -2
        jmp     .full_browse
.full_first:
        mov     edi, 2
        jmp     .full_browse
.full_arrows:
end if
        cmp     edx, 0x14b
        je      .full_previous
        cmp     edx, 0x14d
        jne     .full_wait
.full_next:
        mov     edi, 1
        jmp     .full_browse
.full_previous:
        mov     edi, -1
.full_browse:
        mov     qword [slide_deadline], 0
        call    navigate_image
        jmp     .full_draw
if defined ZSEA_VIEWER
.full_slide:
        xor     byte [slideshow], 1
        mov     qword [slide_deadline], 0
        jmp     .full_wait
end if
.full_leave:
        mov     esi, FULLSCREEN_RELEASE
        call    fullscreen_call
        jmp     .paint
.full_release_error:
        mov     esi, FULLSCREEN_RELEASE
        call    fullscreen_call
.full_error:
        lea     rax, [fullscreen_error]
        mov     [status_text], rax
        jmp     .paint
.exit_ok:
        xor     eax, eax
.exit:
        mov     edi, eax
        mov     eax, SYS_EXIT
        syscall
        ud2

paint_viewer:
if defined ZSEA_VIEWER
        cmp     byte [edit_open], 3
        je      zsea_file_info
        cmp     byte [edit_open], 4
        je      zsea_sort_panel
        cmp     byte [edit_open], 5
        je      zsea_options_panel
end if
        cmp     byte [edit_open], 0
        je      .canvas
        cmp     dword [rbp + image_fd], 0
        jge     .prompt
.canvas:
        call    clear_canvas
        lea     rbx, [buttons]
        mov     r12d, 16
.button:
        canvas_box r12d, 8, TOOL_WIDTH, 24, COLOR_PANEL
        lea     edi, [r12 + 3]
        mov     esi, 12
        mov     edx, COLOR_TEXT
        mov     rcx, [rbx]
        call    draw_text
        add     rbx, 8
        add     r12d, TOOL_STEP
        cmp     r12d, 16 + TOOL_STEP * TOOL_COUNT
        jb      .button
        cmp     dword [rbp + image_fd], 0
        jl      .empty
        canvas_box VIEW_X, VIEW_Y, VIEW_W, VIEW_H, 0x11191f
        call    setup_view
        call    render_image
        test    eax, eax
        jnz     .preview_error
if defined ZSEA_VIEWER
        test    dword [zsea_options + ZSEA_FLAGS], ZSEA_FILENAME
        jnz     .file_label
end if
        jmp     .preview_path
.preview_error:
        lea     rax, [read_error]
        mov     [status_text], rax
if defined ZSEA_VIEWER
        jmp     .preview_path
.file_label:
        call    zsea_filename_overlay
end if
.preview_path:
        lea     rcx, [path]
        mov     eax, 64
        call    path_display_tail
        mov     edi, 16
        mov     esi, 280
        mov     edx, COLOR_TITLE
        call    draw_text
        call    draw_dimensions
        jmp     .bottom
.empty:
        canvas_text 16, 72, COLOR_TITLE, empty_text
.bottom:
        cmp     byte [edit_open], 0
        jne     .prompt
        mov     rcx, [status_text]
        test    rcx, rcx
        jnz     .hint
        lea     rcx, [help]
if ~ defined ZSEA_VIEWER
        cmp     byte [native_size], 0
        je      .slide_hint
        lea     rcx, [pan_help]
.slide_hint:
end if
        cmp     byte [slideshow], 0
        je      .hint
        lea     rcx, [sliding]
.hint:
        mov     edi, 16
        mov     esi, 301
        mov     edx, COLOR_MUTED
        call    draw_text
        jmp     present_canvas
.prompt:
        canvas_box 0, 263, CLIENT_W, 57, COLOR_PANEL
        lea     rcx, [prompt_text]
        lea     rax, [save_prompt]
        cmp     byte [edit_open], 2
        cmove   rcx, rax
        mov     edi, 16
        mov     esi, 267
        mov     edx, COLOR_TITLE
        call    draw_text
        lea     rcx, [request]
        mov     eax, 76
        call    path_display_tail
        mov     edi, 16
        mov     esi, 291
        mov     edx, COLOR_TEXT
        call    draw_text
        jmp     present_canvas

draw_dimensions:
        mov     eax, [view_width]
        lea     rdi, [rgb_dim]
        call    format_decimal
        dec     rdi
        mov     byte [rdi], 'x'
        inc     rdi
        mov     eax, [view_height]
        call    format_decimal
        canvas_box 535, 280, 89, 16, COLOR_BACK
        canvas_text 536, 280, COLOR_TEXT, rgb_dim
if defined ZSEA_VIEWER
        call    zsea_draw_zoom
end if
        ret

if defined ZSEA_VIEWER
actions dq start.open, start.previous, start.next, start.first
        dq start.last, start.zoom_out, start.zoom_in, start.actual
        dq start.fit, start.fullscreen, start.slide, start.wall
buttons dq open_button, prev_button, next_button, first_button
        dq last_button, minus_button, plus_button, actual_button
        dq scale_button, full_button, slide_button, wall_button
first_button   db 'First', 0
last_button    db 'Last', 0
minus_button   db ' -', 0
plus_button    db ' +', 0
actual_button  db '100%', 0
full_button    db 'Full', 0
else
actions dq start.open, start.previous, start.next, start.scale
        dq start.flip_h, start.flip_v, start.slide, start.wall
        dq start.rotate_left, start.rotate_right, start.save, start.crop
buttons dq open_button, prev_button, next_button, scale_button
        dq flip_h_button, flip_v_button, slide_button, wall_button
        dq ccw_button, cw_button, save_button, crop_button
end if
open_button    db 'Open', 0
prev_button    db 'Prev', 0
next_button    db 'Next', 0
scale_button   db 'Fit', 0
flip_h_button  db 'HFlip', 0
flip_v_button  db 'VFlip', 0
slide_button   db 'Slide', 0
wall_button    db 'Wall', 0
ccw_button     db 'CCW', 0
cw_button      db 'CW', 0
save_button    db 'Save', 0
crop_button    db 'Crop', 0
empty_text     db 'Open an image file (JPEG, PNG, GIF, BMP or others).', 0
prompt_text    db 'Image path (Enter to open, Esc to cancel)', 0
open_error     db 'Could not open this image.', 0
read_error     db 'Could not read the image pixels.', 0
no_neighbor    db 'No other supported images in this directory.', 0
wall_saved     db 'Desktop background saved.', 0
wall_error     db 'Could not apply or save the desktop background.', 0
fullscreen_error db 'Could not show the image full screen.', 0
if defined ZSEA_VIEWER
help           db 'PgUp/PgDn Browse   0 Fit   +/- Zoom   S Sort   O Options', 0
sliding        db 'Slideshow active. Press Esc or Space to stop.', 0
else
help           db 'Drag to select  C Crop  F2 Save  L/R Rotate  F11 Fullscreen', 0
pan_help       db 'Arrows Pan  PgUp/PgDn Browse  F Fit/1:1  F2 Save  L/R Rotate', 0
sliding        db 'Slideshow active. Press S to stop.', 0
end if

include 'image.inc'
include 'pcx.inc'
include 'wbmp.inc'
include 'icon.inc'
include 'tga.inc'
include 'pnm.inc'
include 'render.inc'
include '../sortdir/bind.inc'
include '../sortdir/utf8.inc'
include 'browse.inc'
include 'png.inc'
include 'raster-load.inc'
INFLATE_ZLIB = 1
include '../common/inflate.inc'
include 'gif.inc'
include 'gif-lzw.inc'
include 'timing.inc'
include 'spectrum.inc'
include 'edit.inc'
include 'export.inc'
include 'crop.inc'
if defined ZSEA_VIEWER
include '../zsea/info.inc'
include '../zsea/sort.inc'
include '../zsea/options.inc'
include '../zsea/wallpaper.inc'
include '../zsea/bilinear.inc'
include '../zsea/settings.inc'
include '../zsea/zoom.inc'
end if
TEXT_UNICODE_UTF8 = 1
include '../common/path-display.inc'
include '../common/canvas.inc'

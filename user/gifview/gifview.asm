; Native port of programs/other/outdated/gifview/gifview.asm.
; Use the stock input line, image origin and frame delays with KIV's
; bounded GIF87a/GIF89a reader, LZW dictionary and disposal compositor.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 700
WINDOW_CLIENT_HEIGHT = 500-24
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
TEXT_UNICODE_UTF8 = 1
LINE_EDIT_UTF8 = 1
FILE_LIMIT = 0x100000
MAX_DIMENSION = 8192
VIEW_X = 5
VIEW_Y = 25
VIEW_W = CLIENT_W - VIEW_X
VIEW_H = CLIENT_H - VIEW_Y
include '../common/window.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/image-record.inc'
include '../common/clipboard.inc'
include '../common/open-dialog.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
colors rb SC_BASE_SIZE
gif_storage
gif_lzw_storage
current rb IMAGE_RECORD_BYTES
pending rb IMAGE_RECORD_BYTES
file_header rb 13
png_active_fd rd 1
png_pos rq 1
png_end rq 1
png_file_end rq 1
cache_y rd 1
scanline rb MAX_DIMENSION*3
gif_deadline rq 1
status_text rq 1
message rq 1
pan_x rd 1
pan_y rd 1
filename rb PROCESS_PATH_BYTES
fn_input rb PROCESS_PATH_BYTES
name_view rb PROCESS_PATH_BYTES
input_len rd 1
cursor rd 1
first_col rd 1
field_column rd 1
entered db ?
select_all db ?
control_down db ?
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
dialog_arg rb 288
dialog_path rb PROCESS_PIPE_BYTES
dialog_reader rq 1
dialog_pid rq 1
dialog_filter rb 256
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rbx,rdi
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or CLIENT_H shl 16
        mov     edx,50 or 50 shl 16
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,FILE_LIMIT*2
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        lea     rbp,[current]
        mov     [rbp+image_offset],rax
        add     rax,FILE_LIMIT
        mov     qword [pending+image_offset],rax
        mov     dword [dialog_filter],'gif'
        call    palette
        mov     rsi,rbx
        cmp     byte [rsi],0
        jne     set_path
        lea     rsi,[default_file]
set_path:
        lea     rdi,[fn_input]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        lea     rsi,[fn_input]
        call    field_from_string
openfile:
        mov     byte [entered],0
        mov     qword [message],0
        call    read_gif
red:
        call    draw_window
still:
        ; Absolute deadlines keep animation running while editing a
        ; filename, opening Files or receiving repeated pointer events.
        mov     rsi,EVENT_FOREVER
        mov     eax,[rbp+image_gif_delay]
        test    eax,eax
        jz      .dialog
        push    rax
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        pop     rax
        cmp     qword [gif_deadline],0
        jne     .deadline
        add     rax,rdx
        mov     [gif_deadline],rax
.deadline:
        mov     rsi,[gif_deadline]
        sub     rsi,rdx
        ja      .dialog
        call    gif_advance
        jmp     red
.dialog:
        cmp     qword [dialog_pid],0
        je      .wait
        cmp     rsi,5
        jbe     .wait
        mov     esi,5
.wait:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     .refresh
        test    eax,EVENT_POINTER
        jnz     .click
        test    eax,EVENT_KEY
        jnz     key
        cmp     qword [dialog_pid],0
        je      still
        call    poll_file_dialog
        test    eax,eax
        jz      still
        lea     rsi,[dialog_path]
        jmp     set_path
.refresh:
        call    palette
        jmp     red
.click:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        sub     eax,5
        cmp     eax,16
        jae     still
        sub     ecx,5
        cmp     ecx,680
        jae     still
        cmp     byte [entered],0
        je      begin_entry
        shr     ecx,3
        lea     rdi,[fn_input]
        call    http_field_position
        mov     [cursor],ecx
        mov     byte [select_all],0
        jmp     red

key:
        mov     eax,SYS_READ_KEY
        syscall
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,1dh
        jne     .normal
        test    dl,80h
        setz    [control_down]
        jmp     still
.normal:
        test    dl,80h
        jnz     still
        cmp     dl,3dh
        je      .browse
        cmp     byte [entered],0
        je      .view
        cmp     dl,1
        je      .cancel
        cmp     al,13
        je      openfile
        lea     rdi,[fn_input]
        mov     r9d,PROCESS_PATH_BYTES-1
        call    http_field_key
        jmp     red
.cancel:
        lea     rsi,[filename]
        lea     rdi,[fn_input]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        lea     rsi,[fn_input]
        call    field_from_string
        mov     byte [entered],0
        mov     qword [message],0
        jmp     red
.browse:
        call    open_file_dialog
        test    rax,rax
        jns     still
        lea     rax,[dialog_error]
        mov     [message],rax
        jmp     red
.view:
        cmp     dl,1
        je      quit
        cmp     al,13
        je      begin_entry
        cmp     dl,4bh
        je      .left
        cmp     dl,4dh
        je      .right
        cmp     dl,48h
        je      .up
        cmp     dl,50h
        jne     still
        add     dword [pan_y],32
        jmp     red
.up:
        sub     dword [pan_y],32
        jmp     red
.left:
        sub     dword [pan_x],32
        jmp     red
.right:
        add     dword [pan_x],32
        jmp     red
begin_entry:
        mov     byte [entered],1
        lea     rsi,[fn_input]
        call    field_from_string
        jmp     red
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

include 'image.inc'
include 'draw.inc'
include '../common/canvas.inc'
include '../common/fileio.inc'
include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'

title db 'GIF  VIEWER'
.end:
default_file db '/sys/meos.gif',0
hint db 'Press Enter to type a GIF path or F3 to browse.',0
dialog_error db 'Could not open Files.',0
read_error db 'Cannot read this GIF.',0
size_error db 'GIF input exceeds 1 MiB.',0

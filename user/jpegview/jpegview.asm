; Jpegview 0.18, programs/other/outdated/jpegview/jpegview.asm.
; Keep the original bottom controls, directory order and background commands.
; The decoder and file picker are shared with other native desktop tools.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 300-24
FILE_DIALOG_LONG = 1
TEXT_UNICODE_UTF8 = 1
LINE_EDIT_UTF8 = 1
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
MAX_DIMENSION = 8192
VIEW_X = 2
VIEW_Y = 2
BAR = CLIENT_H-18
VIEW_W = CLIENT_W-4
VIEW_H = BAR-4
include '../common/dirent.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
include '../common/open-dialog.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
colors rb SC_BASE_SIZE
button_style rd 1
decoded rb 40
pixels rq 1
pixel_bytes rq 1
image_width rd 1
image_height rd 1
background_mode rd 1
dir_fd rd 1
prefix_len rd 1
record rb UTF8_DIRENT_LONG_SIZE
alias_name rb 13
candidate rb PROCESS_PATH_BYTES
deadline rq 1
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
ipc_inbox = ($ + 7) and -8
rb ipc_inbox-$+IPC_MAX_BYTES
ipc_reply rb IPC_MAX_BYTES-IPC_HEADER-IPC_DATA
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rbx,rdi
        mov     dword [dir_fd],-1
        mov     dword [background_mode],BACKGROUND_STRETCH
        cmp     byte [rbx],1
        je      ipc_service
        cmp     dword [rbx],'BOOT'
        je      boot_background
        cmp     word [rbx],'CO'
        jne     .command
        cmp     byte [rbx+2],'L'
        je      solid_color
.command:
        cmp     word [rbx],'\T'
        je      .tile
        cmp     word [rbx],'\S'
        jne     .interactive
        jmp     .path
.tile:
        mov     dword [background_mode],BACKGROUND_TILE
.path:
        add     rbx,2
.skip:
        cmp     byte [rbx],' '
        jne     boot_background.from_path
        inc     rbx
        jmp     .skip
.interactive:
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or CLIENT_H shl 16
        mov     edx,100 or 100 shl 16
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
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
        call    stop_show
        lea     rdi,[fn_input]
        call    read_jpeg
        jnc     red
        lea     rax,[read_error]
        cmp     qword [pixels],0
        jne     .error
        lea     rax,[hint]
.error:
        mov     [message],rax
red:
        call    draw_window
still:
        mov     rsi,EVENT_FOREVER
        cmp     dword [dir_fd],-1
        je      .dialog
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[deadline]
        sub     rsi,rdx
        ja      .dialog
        call    display_next
        jmp     red
.dialog:
        cmp     qword [dialog_pid],0
        je      .wait
        cmp     rsi,5
        jbe     .wait
        mov     esi,5
.wait:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_AUX_POINTER or EVENT_REDRAW
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     .refresh
        test    eax,EVENT_POINTER or EVENT_AUX_POINTER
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
        test    edx,POLL_PRESS or POLL_RIGHT_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        sub     eax,BAR
        cmp     eax,16
        jae     still
        cmp     ecx,342
        jae     .background
        cmp     ecx,58
        jb      slideshow
        sub     ecx,61
        jnc     .entry
        xor     ecx,ecx
.entry:
        cmp     byte [entered],0
        je      begin_entry
        shr     ecx,3
        lea     rdi,[fn_input]
        call    http_field_position
        mov     [cursor],ecx
        mov     byte [select_all],0
        jmp     red

.background:
        mov     eax,BACKGROUND_STRETCH
        test    edx,POLL_RIGHT_PRESS
        jz      .mode
        mov     eax,BACKGROUND_TILE
.mode:
        mov     [background_mode],eax
        call    set_background
        lea     rcx,[wall_error]
        test    rax,rax
        js      .result
        xor     ecx,ecx
.result:
        mov     [message],rcx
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
        call    stop_show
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
        call    stop_show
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
include 'background.inc'
include 'ipc.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include '../common/button.inc'
include '../common/text6.inc'
include 'draw.inc'
include '../common/canvas.inc'
include '../common/fileio.inc'
include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'

title db 'Jpegview 0.18'
.end:
default_file db '/sys/jpegview.jpg',0
hint db 'Enter: path   F3: browse   BGR: stretch/right tile',0
dialog_error db 'Could not open Files.',0
read_error db 'Cannot read this JPEG.',0
wall_error db 'Could not set the background.',0
slide_text db 'SLIDESHOW',0
stop_text db 'STOP',0
bgr_text db 'BGR',0
font6 file '../../kernel/desktop/assets/classic-font.raw'

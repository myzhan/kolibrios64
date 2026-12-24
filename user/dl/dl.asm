; Native Download Manager, based on programs/cmm/downloader.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 526
WINDOW_CLIENT_HEIGHT = 195
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/notify.inc'
include '../common/network.inc'
include '../common/screen.inc'
FILE_DIALOG_LONG = 1
TEXT_UNICODE_UTF8 = 1
LINE_EDIT_UTF8 = 1
HTTP_UNICODE_KEYS = 1
include '../common/clipboard.inc'
include '../common/http-api.inc'
include '../common/webview-download.inc'
include '../common/file-association-state.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
http_client_storage
webview_download_receiver
input_len rd 1
cursor rd 1
first_col rd 1
select_all db 1
autoclose db 1
silent db 1
speed_test db 1
speed_ticks rq 1
open_after db 1
image_action db 1
explicit_path rb PROCESS_PATH_BYTES
save_dir rb PROCESS_PATH_BYTES
leaf_name rb HTTP_LEAF_BYTES
name_view rb PROCESS_PATH_BYTES
stat_buf rb 64
attempt rd 1
start_ticks rq 1
progress_text rb 96
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb PROCESS_PIPE_BYTES
dialog_reader rq 1
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
control_down db 1
field_column rd 1
association_storage
align 16
CMM_DATA = $
assert $ <= 0x1007ef000
end virtual
start:
        cld
        and     rsp,-16
        call    cmm_entry
        xor     edi,edi
        jmp     dl_exit

include 'core.inc'
include 'bindings.inc'

; Unz creates the directory using the archive stem and validates member paths.
unpack_zip:
        lea     rsi, [destination]
        call    native_file_handler
        lea     rdi, [assoc_unz]
        cmp     rax, rdi
        jne     .done
        lea     rdi, [dialog_path]
        mov     dword [rdi], '-h "'
        add     rdi, 4
        lea     rsi, [destination]
        mov     ecx, PROCESS_PIPE_BYTES-6
        call    copy_bounded_text
        cmp     byte [rsi+rax], 0
        jne     .done
        mov     word [rdi+rax], '"'
        lea     rsi, [assoc_unz]
        lea     rdx, [dialog_path]
        jmp     spawn
.done:
        ret

open_result:
        lea     rsi, [destination]
        call    association_open
        test    rax, rax
        jns     .opened
        lea     rsi, [files]
        lea     rdx, [destination]
        jmp     spawn
.opened:
        ret
spawn:
        xor     edi, edi
        mov     eax, 10
        syscall
        ret

include 'storage.inc'
include '../common/http-fields.inc'
include 'view.inc'
include '../common/path-display.inc'
http_url_changed:
        lea     rsi, [url]
        jmp     field_from_string
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include '../common/line-edit.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/open-dialog.inc'
HTTP_HANDOFF_EDITOR = 1
include '../common/http-handoff.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'

speed_url db 'http://kolibrios.org/speedtest/100MB.zip',0
speed_title db 'Network Speed'
.end:
caption db 'Download Manager'
.end:
default_dir db '/Downloads',0
http_prefix db 'http://',0
files db '/PROGRAMS/FILES.BIN',0
ready_text db 'Ready to download ^_^',0
downloading db 'Downloading...',0
completed db 'Download completed succesfully.',0
http_error db 'Download interrupted, nothing saved.',0
file_error db 'Could not create the destination file.',0
disk_full db 'Could not write to disk.',0
dns_error db 'Host name lookup failed.',0

argument_error db 'Download address or destination is too long.',0

include 'notify.inc'

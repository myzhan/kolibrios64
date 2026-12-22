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
webview_download_header
relay_reader rq 1
relay_ptr rq 1
relay_left rd 1
relay_state rd 1
relay_budget rd 1
relay_leaf rb HTTP_LEAF_BYTES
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
assert $ <= 0x1007ef000
end virtual
start:
        cld
        call    load_http_proxy
        mov     r12, rdi
        lea     rdi, [save_dir]
        lea     rsi, [default_dir]
        mov     ecx, PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        cmp     dword [r12],'-tes'
        jne     .normal
        cmp     byte [r12+4],'t'
        jne     .normal
        cmp     byte [r12+5],0
        je      .stock_test
        cmp     byte [r12+5],' '
        jne     .normal
        add     r12,6
        cmp     byte [r12],0
        jne     .test
.stock_test:
        lea     r12,[speed_url]
.test:
        mov     byte [speed_test],1
        jmp     .argument
.normal:
        cmp     dword [r12],'-wv '
        jne     .legacy
        lea     rsi,[r12+4]
        xor     r13d,r13d
        call    relay_argument
        setc    r13b
        jmp     .place
.legacy:
        cmp     word [r12], '-i'
        jne     .autoclose
        cmp     byte [r12+2], ' '
        jne     .autoclose
        mov     byte [silent], 1
        mov     byte [autoclose], 1
        add     r12, 3
        jmp     .argument
.autoclose:
        cmp     word [r12], '-e'
        jne     .argument
        ; Image requests never unpack archives or dispatch by extension.
        cmp     word [r12+2],'i '
        je      .image
        cmp     word [r12+2],'s '
        jne     .ordinary_argument
.image:
        mov     al,[r12+2]
        mov     [image_action],al
        mov     byte [autoclose],1
        add     r12,4
        jmp     .argument
.ordinary_argument:
        cmp     word [r12+2], 'o '
        jne     .exit_flag
        mov     byte [open_after], 1
        inc     r12
.exit_flag:
        cmp     byte [r12+2], ' '
        jne     .argument
        mov     byte [autoclose], 1
        add     r12, 3
.argument:
        xor     r13d,r13d
        lea     rdi,[url]
        mov     rsi,r12
        mov     ecx,URL_MAX
.copy_url:
        lodsb
        test    al,al
        jz      .end_url
        cmp     al,'|'
        je      .destination
        test    ecx,ecx
        jz      .argument_limit
        stosb
        dec     ecx
        jmp     .copy_url
.end_url:
        mov     [rdi],al
        jmp     .place
.destination:
        mov     byte [rdi],0
        lea     rdi,[explicit_path]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        je      .place
.argument_limit:
        mov     byte [url],0
        mov     byte [explicit_path],0
        mov     r13b,1
.place:
        cmp     byte [silent], 0
        je      .window
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_SCREEN_WINDOW
        mov     esi, 1
        syscall
        jmp     .ready
.window:
        cmp     byte [speed_test],0
        je      .download
        set_native_caption speed_title
        jmp     .position
.download:
        set_native_caption caption
.position:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 180 or (160 shl 16)
        xor     r10d, r10d
        syscall
.ready:
        test    r13b,r13b
        jz      .valid
        lea     rax,[argument_error]
        mov     [message],rax
        mov     dword [phase],FAILED
        jmp     .result
.valid:
        cmp     qword [relay_reader],0
        je      .manual
        call    relay_begin
        jmp     .draw
.manual:
        cmp     byte [url], 0
        je      .new
        lea     rsi, [url]
        call    field_from_string
        jmp     .start
.new:
        mov     byte [explicit_path],0
        lea     rsi, [http_prefix]
        lea     rdi, [url]
        mov     ecx, 7
        call    copy_bounded_text
.reset:
        mov     dword [relay_kind],0
        lea     rsi, [url]
        call    field_from_string
        mov     dword [phase], IDLE
        lea     rax, [ready_text]
        mov     [message], rax
.draw:
        cmp     byte [silent], 0
        jne     .wait
        call    paint
.wait:
        cmp     qword [dialog_pid], 0
        je      .event
        call    poll_file_dialog
        test    eax, eax
        jz      .event
        lea     rsi, [dialog_path]
        lea     rdi, [save_dir]
        mov     ecx, PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        mov     byte [explicit_path], 0
        jmp     .draw
.event:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        jne     .poll
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .sleep
.poll:
        mov     esi, 2
        mov     rdx,[relay_reader]
        test    rdx,rdx
        jnz     .pipe
        cmp     dword [phase],RECEIVING
        jne     .sleep
        xor     r9d,r9d               ; default TCP stream, including handoffs
        or      edi,EVENT_STREAM_READ
        jmp     .sleep
.pipe:
        or      edi,EVENT_PIPE_READ
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .tick                 ; ownership transfer can still be pending
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .tick
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .tick
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 44
        ja      .buttons
        cmp     eax, 19
        jb      .tick
        cmp     dword [phase], RESOLVE
        jae     .tick
        sub     ecx, 15
        cmp     ecx, 496
        jae     .tick
        shr     ecx, 3
        lea     rdi,[url]
        call    http_field_position
        mov     [cursor], ecx
        mov     byte [select_all], 0
        jmp     .draw
.buttons:
        cmp     eax, 102
        jb      .tick
        cmp     eax, 127
        jae     .options
        cmp     byte [speed_test],0
        jne     .main_button
        cmp     dword [phase], COMPLETE
        jne     .main_button
        lea     edx, [rcx-15]
        cmp     edx, 149
        jb      .open
        lea     edx, [rcx-189]
        cmp     edx, 149
        jb      .folder
.main_button:
        mov     edx, 189
        cmp     byte [speed_test],0
        jne     .primary
        cmp     dword [phase], COMPLETE
        jne     .primary
        mov     edx, 363
.primary:
        sub     ecx, edx
        cmp     ecx, 149
        jae     .tick
        cmp     dword [phase], COMPLETE
        jne     .pending
        cmp     byte [speed_test],0
        jne     .start
        jmp     .new
.pending:
        cmp     dword [phase], RESOLVE
        jb      .start
        cmp     dword [phase], FAILED
        je      .start
        jmp     .cancel
.options:
        cmp     byte [speed_test],0
        jne     .tick
        cmp     eax, 145
        jb      .tick
        cmp     eax, 168
        jb      .browse
        cmp     dword [phase], IDLE
        jne     .tick
        xor     byte [autoclose], 1
        jmp     .draw
.browse:
        cmp     byte [speed_test],0
        jne     .tick
        cmp     dword [phase], IDLE
        jne     .tick
        mov     byte [control_down],0
        call    open_folder_dialog
        jmp     .wait
.folder:
        lea     rsi, [destination]
        lea     rdi, [dialog_path]
        mov     ecx, PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        lea     rdi, [dialog_path]
        add     rdi, rax
        std
        mov     ecx, eax
        inc     ecx
        mov     al, '/'
        repne scasb
        cld
        jne     .wait
        inc     rdi
        lea     rax, [dialog_path]
        cmp     rdi, rax
        je      .root
        cmp     byte [rdi-1], ':'
        jne     .trim
.root:
        inc     rdi
.trim:
        mov     byte [rdi], 0
        lea     rsi, [files]
        lea     rdx, [dialog_path]
        call    spawn
        jmp     .wait
.open:
        call    open_result
        jmp     .wait
.key:
        call    http_read_key
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        je      .tick
        test    dl, 0x80
        jnz     .tick
        cmp     dl, 1
        jne     .editor
        cmp     dword [phase], IDLE
        je      quit
        cmp     dword [phase], COMPLETE
        jae     quit
.cancel:
        call    relay_close
        call    release_download
        jmp     .reset
.editor:
        cmp     dword [phase], COMPLETE
        je      .completed_key
        cmp     dword [phase], FAILED
        je      .edit
        cmp     dword [phase], IDLE
        jne     .tick
.edit:
        cmp     dl, 0x3d
        je      .browse
        cmp     dl, 0x1c
        je      .start
        mov     dword [phase], IDLE
        lea     rdi, [url]
        mov     r9d, URL_MAX
        call    http_field_key
        jmp     .draw
.completed_key:
        cmp     dl, 0x1c
        jne     .new_key
        cmp     byte [speed_test],0
        jne     .start
        jmp     .open
.new_key:
        cmp     dl, 0x31
        je      .new
        jmp     .wait
.start:
        mov     dword [relay_kind],0
        call    parse_url
        jc      .bad
        call    refresh_deadline
        mov     [start_ticks], rdx
        call    begin_download
        jmp     .result
.bad:
        lea     rsi,[url]
        call    link_http_scheme
        cmp     eax,2
        jne     .invalid
        cmp     byte [proxy_address],0
        jne     .invalid
        lea     rax,[proxy_missing]
        call    fail_download
        jmp     .result
.invalid:
        call    download_http_error
        jmp     .result
.tick:
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .wait
        cmp     qword [relay_reader],0
        je      .socket
        call    relay_pump
        jmp     .result
.socket:
        ; Drain a bounded burst before redrawing progress. Keep
        ; polling input between bursts even on a continuously ready socket.
        mov     ebp,32
.receive:
        mov     r15,[total_read]
        push    rbp
        push    r15
        call    advance_download
        pop     r15
        pop     rbp
        cmp     dword [phase],RECEIVING
        jne     .result
        cmp     r15,[total_read]
        je      .result
        dec     ebp
        jnz     .receive
.result:
        cmp     dword [phase], FAILED
        jne     .success
        cmp     byte [silent], 0
        jne     quit_failed
        jmp     .draw
.success:
        cmp     dword [phase], COMPLETE
        jne     .draw
        cmp     byte [speed_test],0
        jne     .draw
        cmp     dword [relay_kind],2
        je      .view_image
        cmp     dword [relay_kind],1
        je      .draw                 ; no automatic dispatch or extraction
        cmp     byte [image_action],0
        je      .ordinary
        cmp     byte [image_action],'i'
        jne     .auto_exit
.view_image:
        lea     rsi,[assoc_kiv]
        lea     rdx,[destination]
        call    spawn
        cmp     dword [relay_kind],2
        je      quit
        jmp     .auto_exit
.ordinary:
        call    unpack_zip
        cmp     byte [open_after], 0
        je      .auto_exit
        call    open_result
.auto_exit:
        cmp     byte [autoclose], 0
        je      .draw
quit:
        xor     edi, edi
        jmp     terminate
quit_failed:
        mov     edi, 1
terminate:
        push    rdi
        call    release_download
        pop     rdi
        xor     eax, eax
        syscall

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
include 'transfer.inc'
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

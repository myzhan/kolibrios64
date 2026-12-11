; Native Download Manager, based on programs/cmm/downloader.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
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
include '../common/http-api.inc'
HTTP_CUSTOM_FILE_BEGIN = 1
HTTP_CUSTOM_FILE_COMMIT = 1
include '../common/file-association-state.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
http_client_storage
input_len rd 1
cursor rd 1
first_col rd 1
select_all db 1
autoclose db 1
silent db 1
open_after db 1
explicit_path rb 128
save_dir rb 128
leaf_name rb 128
path_view rb 60
name_view rb 62
stat_buf rb 64
attempt rd 1
start_ticks rq 1
progress_text rb 96
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
association_storage
end virtual
start:
        cld
        mov     r12, rdi
        lea     rdi, [save_dir]
        lea     rsi, [default_dir]
        mov     ecx, 127
        call    copy_bounded_text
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
        mov     ecx,127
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
        set_native_caption caption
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
        cmp     byte [url], 0
        je      .new
        lea     rsi, [url]
        call    field_from_string
        jmp     .start
.new:
        lea     rsi, [http_prefix]
        lea     rdi, [url]
        mov     ecx, 7
        call    copy_bounded_text
.reset:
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
        mov     ecx, 127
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
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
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
        add     ecx, [first_col]
        cmp     ecx, [input_len]
        cmova   ecx, [input_len]
        mov     [cursor], ecx
        mov     byte [select_all], 0
        jmp     .draw
.buttons:
        cmp     eax, 102
        jb      .tick
        cmp     eax, 127
        jae     .options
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
        cmp     dword [phase], COMPLETE
        jne     .primary
        mov     edx, 363
.primary:
        sub     ecx, edx
        cmp     ecx, 149
        jae     .tick
        cmp     dword [phase], COMPLETE
        je      .new
        cmp     dword [phase], RESOLVE
        jb      .start
        cmp     dword [phase], FAILED
        je      .start
        jmp     .cancel
.options:
        cmp     eax, 145
        jb      .tick
        cmp     eax, 168
        jb      .browse
        cmp     dword [phase], IDLE
        jne     .tick
        xor     byte [autoclose], 1
        jmp     .draw
.browse:
        cmp     dword [phase], IDLE
        jne     .tick
        call    open_folder_dialog
        jmp     .wait
.folder:
        lea     rsi, [destination]
        lea     rdi, [dialog_path]
        mov     ecx, 127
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
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .tick
        cmp     dl, 1
        jne     .editor
        cmp     dword [phase], IDLE
        je      quit
        cmp     dword [phase], COMPLETE
        jae     quit
.cancel:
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
        call    line_edit_key
        jmp     .draw
.completed_key:
        cmp     dl, 0x1c
        je      .open
        cmp     dl, 0x31
        je      .new
        jmp     .wait
.start:
        call    parse_url
        jc      .bad
        call    refresh_deadline
        mov     [start_ticks], rdx
        call    begin_download
        jmp     .result
.bad:
        call    download_http_error
        jmp     .result
.tick:
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .wait
        call    advance_download
.result:
        cmp     dword [phase], FAILED
        jne     .success
        cmp     byte [silent], 0
        jne     quit_failed
        jmp     .draw
.success:
        cmp     dword [phase], COMPLETE
        jne     .draw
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
        mov     ecx, 122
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
include 'view.inc'
http_url_changed:
        lea     rsi, [url]
        jmp     field_from_string
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/http-file.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include '../common/line-edit.inc'
include '../common/open-dialog.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'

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

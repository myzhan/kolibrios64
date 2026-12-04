; Stock HTTPGet for native KolibriOS. Download to a staged FAT32 stream.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 416
WINDOW_CLIENT_HEIGHT = 90
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'
include '../common/screen.inc'
include '../common/http-api.inc'
include '../common/file-association-state.inc'
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
http_client_storage
name_view rb 50
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
selected_name rb 128
input_len rd 1
cursor rd 1
first_col rd 1
select_all db 1
association_storage
end virtual

start:
        cld
        mov     rsi, rdi
        lea     rdi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        mov     [input_len], eax
        mov     [cursor], eax
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 50 or (350 shl 16)
        xor     r10d, r10d
        syscall
        lea     rax, [empty]
        mov     [message], rax
        cmp     dword [input_len], 0
        jne     .choose
.draw:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        je      .timeout
        mov     esi, 5
        jmp     .sleep
.timeout:
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .sleep
        mov     esi, 1
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .tick
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .tick
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 31
        ja      .button
        cmp     eax, 9
        jb      .tick
        cmp     dword [phase], SAVE_AS
        ja      .tick
        sub     ecx, 5
        cmp     ecx, 400
        jae     .tick
        shr     ecx, 3
        add     ecx, [first_col]
        cmp     ecx, [input_len]
        cmova   ecx, [input_len]
        jmp     .position
.button:
        sub     eax, 50
        cmp     eax, 25
        jae     .tick
        cmp     dword [phase], SAVE_AS
        jne     .primary
        lea     edx, [rcx-231]
        cmp     edx, 76
        jb      .browse
.primary:
        sub     ecx, 320
        cmp     ecx, 76
        jb      .action
.tick:
        cmp     qword [dialog_pid], 0
        je      .network
        call    poll_file_dialog
        test    eax, eax
        jz      .wait
        call    apply_folder
        jmp     .draw
.network:
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .wait
        call    advance_download
        jmp     .draw
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .tick
        cmp     dl, 1
        je      .escape
        cmp     dl, 0x3d
        jne     .enter
        cmp     dword [phase], SAVE_AS
        jne     .tick
.browse:
        call    open_folder_dialog
        jmp     .wait
.enter:
        cmp     al, 13
        je      .action
        cmp     dword [phase], SAVE_AS
        jbe     .edit
        cmp     dword [phase], COMPLETE
        jb      .tick
        cmp     al, 32
        jb      .wait
        call    reset_url_field
.edit:
        lea     rdi, [url]
        mov     r9d, URL_MAX
        cmp     dword [phase], SAVE_AS
        jne     .field
        lea     rdi, [destination]
        mov     r9d, 127
.field:
        call    line_edit_key
        jmp     .draw
.position:
        mov     [cursor], ecx
        mov     byte [select_all], 0
        jmp     .draw
.action:
        mov     eax, [phase]
        test    eax, eax
        jz      .choose
        cmp     eax, SAVE_AS
        je      .begin
        cmp     eax, COMPLETE
        je      .open
        cmp     eax, FAILED
        je      .exit
        jmp     .cancel
.choose:
        call    parse_url
        jc      .bad_url
        lea     rsi, [suggested_path]
        lea     rdi, [destination]
        mov     ecx, 127
        call    copy_bounded_text
        mov     dword [phase], SAVE_AS
        lea     rsi, [destination]
        call    field_from_string
        lea     rax, [save_prompt]
        mov     [message], rax
        jmp     .draw
.bad_url:
        lea     rax, [url_error]
        mov     [message], rax
        jmp     .draw
.begin:
        lea     rsi, [url]
        call    field_from_string
        call    begin_download
        jmp     .draw
.open:
        lea     rsi, [destination]
        call    association_open
        test    rax, rax
        jns     .opened
        lea     rsi, [files]
        lea     rdx, [destination]
        mov     eax, 10
        xor     edi, edi
        syscall
.opened:
        jmp     .wait
.escape:
        cmp     dword [phase], IDLE
        je      .exit
        cmp     dword [phase], COMPLETE
        jae     .exit
.cancel:
        call    release_download
        call    reset_url_field
        jmp     .draw
.exit:
        call    release_download
        xor     eax, eax
        syscall

reset_url_field:
        push    rax
        push    rdx
        mov     dword [phase], IDLE
        lea     rax, [empty]
        mov     [message], rax
        lea     rsi, [url]
        call    field_from_string
        pop     rdx
        pop     rax
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        canvas_box 5,10,400,22,0x808080
        canvas_box 6,11,398,20,0xffffff
        lea     rsi, [url]
        cmp     dword [phase], SAVE_AS
        jne     .field
        lea     rsi, [destination]
.field:
        mov     eax, [cursor]
        mov     edx, [first_col]
        cmp     edx, eax
        cmova   edx, eax
        mov     ecx, eax
        sub     ecx, edx
        cmp     ecx, 49
        jbe     .visible
        lea     edx, [rax-49]
.visible:
        mov     [first_col], edx
        add     rsi, rdx
        lea     rdi, [name_view]
        mov     ecx, 49
        call    copy_bounded_text
        canvas_text 9,13,0,name_view
        cmp     dword [phase], SAVE_AS
        ja      .progress
        mov     edi, [cursor]
        sub     edi, [first_col]
        lea     edi, [rdi*8+9]
        mov     esi, 12
        mov     edx, 1
        mov     r8d, 17
        xor     ecx, ecx
        call    fill_box
.progress:
        cmp     dword [phase], SAVE_AS
        jne     .primary
        canvas_box 231,50,76,25,0xbdbdbd
        canvas_text 238,55,0,browse_label
.primary:
        canvas_box 320,50,76,25,0xbdbdbd
        mov     eax, [phase]
        lea     rcx, [buttons]
        mov     rcx, [rcx+rax*8]
        mov     edi, 326
        mov     esi, 55
        xor     edx, edx
        call    draw_text
        mov     rcx, [message]
        mov     edi, 10
        mov     esi, 70
        xor     edx, edx
        call    draw_text
        cmp     dword [phase], RESOLVE
        jb      .show
        canvas_box 10,50,300,14,0xffffff
        mov     edx, 300
        mov     ecx, 0x00c800
        cmp     dword [phase], COMPLETE
        je      .bar
        cmp     byte [has_length], 0
        je      .show
        mov     rcx, [expected]
        test    rcx, rcx
        jz      .show
        mov     rax, [total_read]
        mov     edx, 300
        mul     rdx
        div     rcx
        mov     edx, eax
        mov     ecx, 0x0080d0
.bar:
        test    edx, edx
        jz      .show
        mov     edi, 10
        mov     esi, 50
        mov     r8d, 14
        call    fill_box
.show:
        jmp     present_canvas

apply_folder:
        lea     rsi, [destination]
        mov     rbx, rsi
.basename:
        lodsb
        test    al, al
        jz      .length
        cmp     al, '/'
        cmove   rbx, rsi
        jmp     .basename
.length:
        sub     rsi, rbx
        mov     r12, rsi                 ; basename size including terminator
        lea     rsi, [dialog_path]
        lea     rdi, [selected_name]
        mov     ecx, 127
        call    copy_bounded_text
        add     rdi, rax
        cmp     byte [rdi-1], '/'
        je      .check
        mov     byte [rdi], '/'
        inc     rdi
.check:
        lea     rax, [rdi+r12]
        lea     rdx, [selected_name+128]
        cmp     rax, rdx
        ja      .out
        mov     rsi, rbx
        mov     ecx, r12d
        rep movsb
        lea     rsi, [selected_name]
        lea     rdi, [destination]
        mov     ecx, 127
        call    copy_bounded_text
        lea     rsi, [destination]
        call    field_from_string
.out:
        ret

include '../common/line-edit.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include '../common/open-dialog.inc'
http_url_changed:
        lea     rsi, [url]
        jmp     field_from_string
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/http-file.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'

caption db 'HTTPGet'
.end:
empty db 0
save_prompt db 'Save as (Enter to download)',0
url_error db 'Enter an http:// address.',0
downloading db 'Downloading..',0
completed db 'Download completed',0
http_error db 'HTTP error!',0
file_error db 'Could not create the local file!',0
disk_full db 'Disk full or write failed!',0
dns_error db 'Host name lookup failed.',0
files db '/PROGRAMS/FILES.BIN',0
download_button db 'Download',0
browse_label db 'Browse',0
save_button db 'Save',0
cancel_button db 'Cancel',0
open_button db 'Open',0
exit_button db 'Exit',0
align 8
buttons dq download_button,save_button,cancel_button,cancel_button,cancel_button,open_button,exit_button

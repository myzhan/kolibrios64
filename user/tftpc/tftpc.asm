; Native TFTP client for KolibriOS.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'

TFTP_PORT = 69
TFTP_RRQ = 0x0100
TFTP_WRQ = 0x0200
TFTP_DATA = 0x0300
TFTP_ACK = 0x0400
TFTP_ERROR = 0x0500
BLOCK_BYTES = 512
TFTP_DALLY = 3
FILE_PATH_SIZE = 128
NET_WAIT_TICKS = 6
RETRY_DELAY = EVENT_TICKS_PER_SECOND
RETRY_LIMIT = 5
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_ABORT = 9

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
server         rb 16
remote         rb FILE_PATH_SIZE
local_path     rb FILE_PATH_SIZE
field_text     rb 64
number_text    rb 21
outgoing       rb BLOCK_BYTES + 4
incoming       rb NET_UDP_PAYLOAD
lengths        rd 3
transferred    rq 1
next_send      rq 1
linger_until   rq 1
message        rq 1
server_ipv4    rd 1
active_field   rd 1
file_fd        rd 1
send_size      rd 1
attempts       rd 1
peer_port      dw 1
block          dw 1
phase          db 1
upload         db 1
upload_last    db 1
staged         db 1
socket_open    db 1
send_initial   db 1
ascii_mode     db 1
pending_cr     db 1
encoded_size   rd 1
encoded        rb 3 * BLOCK_BYTES
end virtual

start:
        cld
        lea     rsi, [default_server]
        lea     rdi, [server]
        mov     ecx, default_server_end - default_server
        rep movsb
        mov     dword [lengths], default_server_end - default_server - 1
        lea     rsi, [default_local]
        lea     rdi, [local_path]
        mov     ecx, default_local_end - default_local
        rep movsb
        mov     dword [lengths + 8], default_local_end - default_local - 1
        mov     dword [file_fd], -1
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_tftp
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [phase], 0
        je      .sleep
        mov     esi, NET_WAIT_TICKS
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        call    transfer_tick
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        cmp     byte [phase], 0
        jne     .wait
        movzx   ebx, ax
        shr     eax, 16
        sub     eax, 44
        cmp     eax, 3 * 35
        jae     .buttons
        xor     edx, edx
        mov     ecx, 35
        div     ecx
        mov     [active_field], eax
        jmp     .paint
.buttons:
        sub     eax, 157 - 44
        cmp     eax, 31
        jae     .wait
        sub     ebx, 24
        cmp     ebx, 112
        jb      .transfer
        cmp     ebx, 129
        jb      .wait
        cmp     ebx, 301
        jb      .direction
        sub     ebx, 342 - 24
        cmp     ebx, 172
        jb      .mode
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .escape
        cmp     byte [phase], 0
        jne     .wait
        cmp     edx, 0x1c
        je      .transfer
        cmp     edx, 0x3f
        je      .direction
        cmp     edx, 0x40              ; F6
        je      .mode
        cmp     edx, 0x0f
        je      .field
        mov     ebx, [active_field]
        lea     r9, [field_buffers]
        mov     r8, [r9 + rbx * 8]
        lea     r9, [lengths]
        lea     r9, [r9 + rbx * 4]
        mov     ecx, [r9]
        cmp     edx, 0x153
        je      .clear
        cmp     edx, 0x0e
        je      .backspace
        mov     edi, FILE_PATH_SIZE - 1
        test    ebx, ebx
        jnz     .character
        mov     edi, 15
.character:
        cmp     ecx, edi
        jae     .wait
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     [r8 + rcx], al
        inc     ecx
        jmp     .edited
.backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
        jmp     .edited
.clear:
        xor     ecx, ecx
.edited:
        mov     byte [r8 + rcx], 0
        mov     [r9], ecx
        lea     rax, [ready]
        jmp     .status
.field:
        inc     dword [active_field]
        cmp     dword [active_field], 3
        jb      .paint
        mov     dword [active_field], 0
        jmp     .paint
.mode:
        xor     byte [ascii_mode], 1
        jmp     .paint
.direction:
        xor     byte [upload], 1
        jmp     .paint
.transfer:
        call    start_transfer
        jmp     .paint
.escape:
        cmp     byte [phase], 0
        je      .exit
        cmp     byte [phase], TFTP_DALLY
        je      .completed
        call    close_transfer
        lea     rax, [cancelled]
        jmp     .status
.completed:
        call    close_transfer
        lea     rax, [done]
.status:
        mov     [message], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

start_transfer:
        mov     qword [transferred], 0
        cmp     byte [remote], 0
        je      .bad_fields
        cmp     byte [local_path], 0
        je      .bad_fields
        lea     rsi, [server]
        call    parse_ipv4_text
        jc      .bad_fields
        mov     [server_ipv4], eax
        mov     edi, SYSTEM_NET_UDP_OPEN
        xor     esi, esi
        call    system_call
        test    rax, rax
        js      .network_error
        mov     byte [socket_open], 1
        cmp     byte [upload], 0
        jne     .open_local
        mov     edi, STREAM_BEGIN
        lea     rsi, [local_path]
        xor     edx, edx
        call    mutate
        test    rax, rax
        jnz     .file_error
        mov     byte [staged], 1
        mov     byte [phase], 1
        mov     word [block], 1
        mov     eax, TFTP_RRQ
        jmp     .request
.open_local:
        lea     rdi, [local_path]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .file_error
        mov     [file_fd], eax
        mov     byte [phase], 2
        mov     word [block], 0
        mov     eax, TFTP_WRQ
.request:
        mov     byte [upload_last], 0
        mov     byte [pending_cr], 0
        mov     dword [encoded_size], 0
        mov     byte [send_initial], 1
        mov     word [peer_port], 0
        lea     rdi, [outgoing]
        stosw
        lea     rsi, [remote]
        mov     ecx, [lengths + 4]
        inc     ecx
        rep movsb
        ; Port of programs/network/tftpc/tftpc.asm request mode field.
        cmp     byte [ascii_mode], 0
        jne     .ascii
        lea     rsi, [octet]
        movsd
        movsb
        jmp     .terminate
.ascii:
        lea     rsi, [netascii]
        movsd
        movsd
.terminate:
        xor     eax, eax
        stosb
        lea     rax, [outgoing]
        sub     rdi, rax
        mov     [send_size], edi
        call    arm_send
        lea     rax, [transferring]
        jmp     .status
.bad_fields:
        lea     rax, [invalid_fields]
        jmp     .status
.network_error:
        lea     rax, [unavailable]
        jmp     .status
.file_error:
        call    close_transfer
        lea     rax, [file_failure]
.status:
        mov     [message], rax
        ret

transfer_tick:
        mov     edi, SYSTEM_NET_UDP_RECV
        lea     rsi, [incoming]
        mov     edx, NET_UDP_PAYLOAD
        call    system_call
        cmp     rax, 4
        jl      .send_when_due
        cmp     rax, BLOCK_BYTES + 4
        ja      .send_when_due
        cmp     edx, [server_ipv4]
        jne     .send_when_due
        movzx   ecx, word [peer_port]
        test    ecx, ecx
        jz      .source
        cmp     r8d, ecx
        jne     .send_when_due
.source:
        test    r8d, r8d
        jz      .send_when_due
        mov     r14d, r8d
        mov     ebx, eax
        cmp     word [incoming], TFTP_ERROR
        je      .server_error
        cmp     byte [phase], 2
        je      .upload
        cmp     word [incoming], TFTP_DATA
        jne     .send_when_due
        mov     ax, [block]
        xchg    al, ah
        cmp     word [incoming + 2], ax
        je      .download
        cmp     word [peer_port], 0
        je      .send_when_due
        cmp     word [outgoing], TFTP_ACK
        jne     .send_when_due
        mov     ax, word [outgoing + 2]
        cmp     word [incoming + 2], ax
        jne     .send_when_due
        mov     qword [next_send], 0    ; duplicate DATA: resend ACK, never append
        jmp     .send_when_due
.download:
        cmp     byte [phase], TFTP_DALLY
        je      .send_when_due
        mov     [peer_port], r14w
        mov     byte [send_initial], 0
        lea     rsi, [incoming + 4]
        lea     edx, [rbx - 4]
        cmp     byte [ascii_mode], 0
        je      .append
        call    decode_netascii
        jc      .invalid_ascii
        test    edx, edx
        jz      .appended
.append:
        mov     edi, STREAM_APPEND
        call    mutate
        test    rax, rax
        jnz     .file_failure
.appended:
        lea     eax, [rbx - 4]
        add     [transferred], rax
        inc     word [block]
        mov     word [outgoing], TFTP_ACK
        mov     ax, word [incoming + 2]
        mov     word [outgoing + 2], ax
        mov     dword [send_size], 4
        call    arm_send
        cmp     ebx, BLOCK_BYTES + 4
        je      .send_when_due
        mov     edi, STREAM_COMMIT
        call    mutate
        test    rax, rax
        jnz     .file_failure
        mov     byte [staged], 0
        mov     byte [phase], TFTP_DALLY
        call    sample_time
        lea     rax, [rdx + 2 * RETRY_DELAY]
        mov     [linger_until], rax
        jmp     .send_when_due
.upload:
        cmp     ebx, 4
        jne     .send_when_due
        cmp     word [incoming], TFTP_ACK
        jne     .send_when_due
        mov     ax, [block]
        xchg    al, ah
        cmp     word [incoming + 2], ax
        jne     .send_when_due
        mov     [peer_port], r14w
        mov     byte [send_initial], 0
        cmp     byte [upload_last], 0
        jne     .complete
        cmp     byte [ascii_mode], 0
        je      .octet
        call    read_netascii
        jmp     .read
.octet:
        mov     edi, [file_fd]
        lea     rsi, [outgoing + 4]
        mov     edx, BLOCK_BYTES
        mov     eax, SYS_READ
        syscall
.read:
        test    rax, rax
        js      .file_failure
        add     [transferred], rax
        cmp     eax, BLOCK_BYTES
        setb    [upload_last]
        add     eax, 4
        mov     [send_size], eax
        inc     word [block]
        mov     word [outgoing], TFTP_DATA
        mov     ax, [block]
        xchg    al, ah
        mov     word [outgoing + 2], ax
        call    arm_send
.send_when_due:
        call    sample_time
        cmp     byte [phase], TFTP_DALLY
        jne     .timeout
        cmp     rdx, [linger_until]
        jae     .complete
        jmp     .due
.timeout:
        cmp     dword [attempts], RETRY_LIMIT
        jb      .due
        cmp     rdx, [next_send]
        jae     .expired
        ret
.due:
        cmp     rdx, [next_send]
        jb      .out
        mov     r13, rdx
        movzx   r8d, word [peer_port]
        cmp     byte [send_initial], 0
        je      .send
        mov     r8d, TFTP_PORT
.send:
        mov     edi, SYSTEM_NET_UDP_SEND
        lea     rsi, [outgoing]
        mov     edx, [send_size]
        mov     r10d, [server_ipv4]
        call    system_call
        test    rax, rax
        jns     .sent
        cmp     eax, NET_UDP_AGAIN
        je      .retry_soon
        jmp     .network_failure
.retry_soon:
        lea     rax, [r13 + NET_WAIT_TICKS]
        mov     [next_send], rax
        ret
.sent:
        inc     dword [attempts]
        lea     rax, [r13 + RETRY_DELAY]
        cmp     byte [phase], TFTP_DALLY
        cmove   rax, [linger_until]
        mov     [next_send], rax
.out:
        ret
.complete:
        call    close_transfer
        lea     rax, [done]
        jmp     .status
.expired:
        call    close_transfer
        lea     rax, [timed_out]
        jmp     .status
.network_failure:
        call    close_transfer
        lea     rax, [unavailable]
        jmp     .status
.invalid_ascii:
        call    close_transfer
        lea     rax, [invalid_ascii]
        jmp     .status
.server_error:
        call    close_transfer
        lea     rax, [remote_failure]
        jmp     .status
.file_failure:
        call    close_transfer
        lea     rax, [file_failure]
.status:
        mov     [message], rax
        ret

include 'netascii.inc'

arm_send:
        mov     dword [attempts], 0
        mov     qword [next_send], 0
        ret

close_transfer:
        cmp     byte [staged], 0
        je      .file
        mov     edi, STREAM_ABORT
        call    mutate
        mov     byte [staged], 0
.file:
        mov     edi, [file_fd]
        test    edi, edi
        js      .socket
        mov     eax, SYS_CLOSE
        syscall
        mov     dword [file_fd], -1
.socket:
        cmp     byte [socket_open], 0
        je      .done
        mov     edi, SYSTEM_NET_UDP_CLOSE
        call    system_call
        mov     byte [socket_open], 0
.done:
        mov     byte [phase], 0
        ret

sample_time:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret

system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

paint_tftp:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        xor     ebx, ebx
        mov     r12d, 44
.field:
        lea     rax, [field_labels]
        mov     rcx, [rax + rbx * 8]
        mov     edi, 24
        lea     esi, [r12 + 5]
        mov     edx, COLOR_MUTED
        call    draw_text
        mov     ecx, COLOR_PANEL
        mov     eax, COLOR_SELECTED
        cmp     ebx, [active_field]
        cmove   ecx, eax
        canvas_box 139, r12d, 477, 26, ecx
        lea     rax, [field_buffers]
        mov     rsi, [rax + rbx * 8]
        lea     rax, [lengths]
        mov     eax, [rax + rbx * 4]
        sub     eax, 58
        jnc     .offset
        xor     eax, eax
.offset:
        add     rsi, rax
        lea     rdi, [field_text]
        mov     ecx, 58
        call    copy_bounded_text
        lea     esi, [r12 + 5]
        canvas_text 146, esi, COLOR_TEXT, field_text
        inc     ebx
        add     r12d, 35
        cmp     ebx, 3
        jb      .field
        canvas_box 24, 157, 112, 31, COLOR_SELECTED
        canvas_text 39, 164, COLOR_TEXT, transfer_button
        canvas_box 153, 157, 172, 31, COLOR_SELECTED
        mov     edi, 162
        mov     esi, 164
        mov     edx, COLOR_TEXT
        lea     rcx, [download_label]
        lea     rax, [upload_label]
        cmp     byte [upload], 0
        cmovne  rcx, rax
        call    draw_text
        canvas_box 342, 157, 172, 31, COLOR_SELECTED
        mov     edi, 351
        mov     esi, 164
        mov     edx, COLOR_TEXT
        lea     rcx, [octet_label]
        lea     rax, [ascii_label]
        cmp     byte [ascii_mode], 0
        cmovne  rcx, rax
        call    draw_text
        mov     edi, 24
        mov     esi, 209
        mov     edx, COLOR_TITLE
        mov     rcx, [message]
        call    draw_text
        mov     rax, [transferred]
        lea     rdi, [number_text]
        call    format_decimal
        canvas_text 24, 234, COLOR_TEXT, number_text
        canvas_text 226, 234, COLOR_MUTED, count_label
        canvas_text 24, 281, COLOR_MUTED, help
        jmp     present_canvas

heading         db 'TFTP', 0
server_label    db 'Server IPv4', 0
remote_label    db 'Remote file', 0
local_label     db 'Local path', 0
transfer_button db 'Transfer', 0
download_label  db 'Download (F5)', 0
upload_label    db 'Upload (F5)', 0
octet           db 'octet'
netascii        db 'netascii'
octet_label     db 'Octet (F6)', 0
ascii_label     db 'NetASCII (F6)', 0
invalid_ascii   db 'Invalid NetASCII line ending.', 0
count_label     db 'bytes transferred', 0
help            db 'Tab switches fields. Enter starts. Esc cancels.', 0
ready           db 'Ready', 0
transferring    db 'Transferring...', 0
done            db 'Transfer complete.', 0
cancelled       db 'Transfer cancelled.', 0
timed_out       db 'Transfer timed out.', 0
invalid_fields  db 'Enter a server address and both file names.', 0
unavailable     db 'Could not use the network endpoint.', 0
file_failure    db 'Could not read or save the local file.', 0
remote_failure  db 'The server rejected the transfer.', 0
default_server  db '10.0.2.2', 0
default_server_end:
default_local   db '/TRANSFER.BIN', 0
default_local_end:
align 8
field_labels    dq server_label, remote_label, local_label
field_buffers   dq server, remote, local_path
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'

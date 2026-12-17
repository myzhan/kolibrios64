; Native port of programs/network/pasta/pasta.asm (KolibriOS team,
; 2014-2017, GPL). Usage: pasta [-u http://host/path] [file]
; The last text clipboard item is used when no file is supplied.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 162
TEXT_UNICODE_UTF8 = 1
MAX_INPUT = 32768
HTTP_POST_FORMS = 1
include '../common/window.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
include '../common/notify.inc'
include '../common/clipboard.inc'
include '../common/http-api.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
HTTP_REQUEST_EXTRA = MAX_INPUT*3+256
http_client_storage
plain rb MAX_INPUT
body rb 8+MAX_INPUT*3
source rq 1
byte_count rb 24
preview rb 71
notice rb NOTICE_REQ_TEXT+NOTICE_TEXT_MAX
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rbx,rdi
        lea     rdi,[url]
        lea     rsi,[default_url]
        cmp     word [rbx],'-u'
        jne     .default
        cmp     byte [rbx+2],' '
        jne     .default
        lea     rsi,[rbx+3]
        mov     ecx,70
.endpoint:
        lodsb
        test    al,al
        jz      .last
        cmp     al,' '
        je      .last
        cmp     al,'#'
        je      invalid_url
        stosb
        loop    .endpoint
        jmp     invalid_url
.last:
        cmp     al,0
        jne     .arg
        dec     rsi
.arg:
        mov     rbx,rsi
        mov     byte [rdi],0
        jmp     .validate
.default:
        mov     ecx,URL_MAX
        call    copy_bounded_text
.validate:
        call    parse_url
        jc      invalid_url
        cmp     byte [rbx],0
        je      .clipboard
        mov     [source],rbx
        mov     rdi,rbx
        lea     rsi,[plain]
        mov     edx,MAX_INPUT
        call    load_bounded
        test    rax,rax
        jle     bad_source
        jmp     .snapshot
.clipboard:
        lea     rax,[clip_title]
        mov     [source],rax
        mov     edi,SYSTEM_CLIP_COUNT
        call    system_call
        test    rax,rax
        jle     bad_source
        lea     rsi,[rax-1]
        mov     r8,rdx
        lea     rdx,[plain]
        mov     r10d,MAX_INPUT
        call    clipboard_read_snapshot
        test    rax,rax
        jle     bad_source
        cmp     edx,CLIPBOARD_TEXT
        jne     bad_source
        lea     rsi,[plain]
        lea     rdi,[body]
        mov     r10d,MAX_INPUT
        mov     r8d,CLIP_UTF8
        call    clipboard_convert
        jc      bad_source
.snapshot:
        mov     ebx,eax
        lea     rdi,[byte_count]
        call    format_decimal
        lea     rsi,[plain]
        lea     rdi,[preview]
        mov     ecx,70
        cmp     ebx,ecx
        cmovb   ecx,ebx
.preview:
        lodsb
        cmp     al,32
        jae     .store
        mov     al,' '
.store:
        stosb
        loop    .preview
        ; Do not split a UTF-8 scalar at the edge of the preview.
        cmp     ebx,70
        jbe     .terminate
.boundary:
        mov     al,[rsi]
        and     al,0xc0
        cmp     al,0x80
        jne     .terminate
        dec     rdi
        dec     rsi
        lea     rax,[preview]
        cmp     rdi,rax
        ja      .boundary
.terminate:
        mov     byte [rdi],0
        call    make_post
        jc      bad_source
        lea     rax,[warning]
        mov     [message],rax
        jmp     show
invalid_url:
        lea     rax,[invalid]
        jmp     reject
bad_source:
        lea     rax,[unreadable]
reject:
        mov     [message],rax
        mov     dword [phase],FAILED
show:
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,160 or (260 shl 16)
        xor     r10d,r10d
        call    system_call
        call    paint
.wait:
        mov     edi,EVENT_KEY or EVENT_POINTER
        mov     rsi,EVENT_FOREVER
        cmp     dword [phase],RESOLVE
        jb      .sleep
        cmp     dword [phase],RECEIVING
        ja      .sleep
        mov     esi,1
.sleep:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        jmp     .tick
.pointer:
        test    eax,EVENT_POINTER
        jz      .tick
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .tick
        movzx   ecx,ax
        shr     eax,16
        sub     eax,125
        cmp     eax,25
        jae     .tick
        sub     ecx,484
        cmp     ecx,100
        jb      quit
        add     ecx,112
        cmp     ecx,100
        jae     .tick
        cmp     dword [phase],IDLE
        jne     .tick
        call    begin_download
.redraw:
        call    paint
        jmp     .wait
.tick:
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        ja      .wait
        call    advance_download
        cmp     dword [phase],COMPLETE
        jb      .wait
        jne     .redraw
        call    notify
        jmp     .redraw
quit:
        call    release_download
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        cmp     qword [source],0
        je      .status
        mov     edi,16
        mov     esi,10
        xor     edx,edx
        mov     rcx,[source]
        call    draw_text
        canvas_text 16,32,0x303030,preview
        canvas_text 16,55,0,byte_count
        canvas_text 66,55,0,bytes
        canvas_text 16,77,0,url
.status:
        mov     edi,16
        mov     esi,100
        xor     edx,edx
        mov     rcx,[message]
        call    draw_text
        cmp     dword [phase],IDLE
        jne     .close
        canvas_box 372,125,100,25,0xbdbdbd
        canvas_text 394,129,0,publish
.close:
        canvas_box 484,125,100,25,0xbdbdbd
        canvas_text 514,129,0,close_label
        jmp     present_canvas

include 'post.inc'
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/canvas.inc'

caption db 'Pasta!'
.end:
default_url db 'http://dpaste.com/api/v2/',0
clip_title db 'Clipboard text',0
bytes db 'bytes',0
publish db 'Publish',0
close_label db 'Close',0
warning db 'Publish this text publicly over unencrypted HTTP?',0
unreadable db 'Need clipboard text or a UTF-8 text file (1 to 32768 bytes).',0
invalid db 'Use pasta [-u http://host/path] [file] with a URL under 70 bytes.',0
downloading db 'Sending...',0
completed db 'Paste link copied to clipboard.',0
disk_full db 'Clipboard full. Could not copy the paste link.',0
file_error db 'Expected HTTP 201 with a valid Location link.',0
http_error db 'Paste failed. Check the HTTP endpoint.',0
dns_error db 'Host name lookup failed.',0

; Weather 1.6e. Native window, SysV adapters and icon decoder.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 304
WINDOW_CLIENT_HEIGHT = 248
TEXT_UNICODE_UTF8 = 1
TEXT_DYNAMIC_STRIDE = 1
include '../common/process.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'
include '../common/screen.inc'
include '../common/http-api.inc'
include '../common/image-record.inc'
MAX_DIMENSION = 128
PNG_MEMORY_SOURCE = 1
INFLATE_ZLIB = 1
virtual at 0x100600000
http_client_storage
icon_record rb IMAGE_RECORD_BYTES
scanline rb MAX_DIMENSION*8+1
cache_y rd 1
png_storage
inflate_storage
align 16
weather_bss = $
end virtual

start:
        cld
        and     rsp,-16
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,64 or (96 shl 16)
        xor     r10d,r10d
        call    system_call
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        call    system_call
        call    weather_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

; Keep the raw event and HTTP constants used in events.c in sync.
assert EVENT_KEY = 1 & EVENT_POINTER = 2 & EVENT_WINDOW_CLOSE = 16 & EVENT_REDRAW = 2048
assert IDLE = 0 & COMPLETE = 5 & FAILED = 6 & URL_MAX+1 = 4096
assert EVENT_TICKS_PER_SECOND = 100 & SC_BASE_SIZE = 40

weather_wait:
        mov     rsi,rdi
        mov     edi,EVENT_MASK or EVENT_REDRAW or EVENT_WINDOW_CLOSE
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

weather_colors:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        jmp     system_call

; The shared HTTP routines use the native assembly calling convention.
; Preserve the SysV nonvolatile registers and expose carry as a C bool.
macro weather_http wrapper*, target*
        wrapper:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,8
        call    target
        if target eq parse_url
                setnc   al
                movzx   eax,al
        end if
        add     rsp,8
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
end macro

weather_http weather_parse_url,parse_url
weather_http weather_begin,begin_download
weather_http weather_advance,advance_download
weather_http weather_release,release_download
weather_http weather_proxy,load_http_proxy

; Keep a user-moved window in place unless widening would move the
; right edge off screen. WINDOW_CHANGE preserves layer and focus. Defer
; resizing a minimized or maximized window until the next redraw.
resize_weather:
        push    rbx
        push    r12
        mov     ebx,edi
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .reject
        mov     ecx,[frame_w]
        or      ecx,CLIENT_H shl 16
        cmp     edx,ecx
        jne     .reject
        movzx   r12d,ax
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   eax,ax
        sub     eax,ebx
        jnc     .clamp
        xor     eax,eax
.clamp:
        cmp     r12d,eax
        cmova   r12d,eax
        mov     r10,0xffff0000ffff0000
        shl     rbx,32
        or      r10,rbx
        or      r10,r12
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_CHANGE
        xor     edx,edx
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        setz    al
        movzx   eax,al
        jmp     .done
.reject:
        xor     eax,eax
.done:
        pop     r12
        pop     rbx
        ret

http_output_begin:
        mov     dword [wire_size],0
http_output_abort:
http_output_commit:
http_url_changed:
        xor     eax,eax
        ret
http_output_write:
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        mov     rdi,rsi
        mov     rsi,rdx
        call    weather_write
        leave
        ret

decode_icon:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        lea     rbp,[icon_record]
        mov     eax,[wire_size]
        mov     [rbp+image_size],rax
        mov     dword [rbp+image_fd],-2
        mov     eax,[colors+SC_WORK]
        mov     [rbp+image_png_matte],eax
        call    png_reset
        test    eax,eax
        jnz     .bad
        lea     rdi,[pixels]
        mov     esi,1
        call    png_decode_raster
        test    eax,eax
        jnz     .bad
        mov     eax,[rbp+image_height]
        shl     eax,16
        or      eax,[rbp+image_width]
        jmp     .out
.bad:
        xor     eax,eax
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
seek_image:
        mov     rax,rsi
        ret
png_read_input:
        mov     rdi,rsi
        lea     rsi,[wire]
        add     rsi,[png_file_end]
        mov     rcx,rdx
        mov     rax,rdx
        rep movsb
        ret

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     rcx,rdx
        mov     eax,esi
        mov     rdx,rdi
        rep stosb
        mov     rax,rdx
        ret
strlen:
        xor     eax,eax
.loop:
        cmp     byte [rdi+rax],0
        je      .out
        inc     eax
        jmp     .loop
.out:
        ret

caption db 'Weather 1.6e'
.end:
downloading:
completed:
disk_full:
file_error:
dns_error:
http_error db 0

font = video_font
include '../common/native-calls.inc'
include 'core.inc'
include '../kiv/png.inc'
include '../common/inflate.inc'
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/decimal.inc'
include '../common/text.inc'
include '../common/utf8.inc'
file 'upstream/json/LICENSE'

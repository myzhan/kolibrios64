; Weather 1.6e. Native entry, asynchronous transport and icon decoder.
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
wake_at rq 1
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
.refresh:
        call    release_download
        call    load_http_proxy
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        call    system_call
        call    refresh_weather
.request:
        test    eax,eax
        jz      .idle
        lea     rsi,[weather_url]
        lea     rdi,[url]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     dword [status_code],0
        call    parse_url
        jc      .failed
        call    begin_download
        jmp     .draw
.failed:
        mov     dword [phase],FAILED
        jmp     .result
.idle:
        mov     dword [phase],IDLE
        call    ticks
        mov     eax,[interval_ticks]
        add     rax,rdx
        mov     [wake_at],rax
.draw:
        call    paint_weather
        call    present_canvas
.wait:
        mov     esi,1
        cmp     dword [phase],IDLE
        jne     .sleep
        mov     rsi,EVENT_FOREVER
        cmp     dword [interval_ticks],0
        je      .sleep
        call    ticks
        mov     rsi,[wake_at]
        sub     rsi,rdx
        jbe     .refresh
.sleep:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jnz     .click
        test    eax,EVENT_REDRAW
        jnz     .draw
.advance:
        cmp     dword [phase],IDLE
        je      .wait
        cmp     dword [phase],COMPLETE
        jae     .result
        call    advance_download
        cmp     dword [phase],COMPLETE
        jb      .wait
.result:
        xor     edi,edi
        cmp     dword [phase],COMPLETE
        sete    dil
        mov     esi,[status_code]
        call    received
        jmp     .request
.click:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .advance
        movzx   ecx,ax
        sub     ecx,[refresh_left]
        cmp     ecx,120
        jae     .advance
        shr     eax,16
        sub     eax,192
        cmp     eax,30
        jb      .refresh
        jmp     .advance
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,0x3f                 ; F5
        je      .refresh
        cmp     al,13
        je      .refresh
        cmp     al,27
        jne     .advance
        call    release_download
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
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

present_canvas:
        lea     rdi,[frame]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,[frame_w]
        mov     r8d,CLIENT_H
        mov     eax,SYS_BLIT
        syscall
        ret

ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

http_output_begin:
        mov     dword [wire_size],0
http_output_abort:
http_output_commit:
http_url_changed:
        xor     eax,eax
        ret
http_output_write:
        mov     eax,[wire_size]
        lea     rcx,[rax+rdx]
        cmp     rcx,65536
        ja      .full
        mov     [wire_size],ecx
        lea     rdi,[wire]
        add     rdi,rax
        mov     rcx,rdx
        rep movsb
        xor     eax,eax
        ret
.full:
        mov     rax,-10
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
file 'json-LICENSE'

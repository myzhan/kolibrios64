; Native port of programs/other/outdated/mv/mv.asm (MeView 0.65).
; lisovin@26.ru, Ivan Poddubny, Diamond, Mario79. Each helper owns a
; window. [rsp] in the event loop is the thread's immutable dialog ID.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 600
LINE_EDIT_UTF8 = 1
TEXT_UNICODE_UTF8 = 1
include '../common/window.inc'
include '../common/process.inc'
include '../common/console.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
SYS_READ = 5
SYS_SEEK = 7
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
pixels rq 1
row_start rq 1
row_dst rq 1
row_bytes rd 1
status rq 1
wnd_width rd 1
wnd_height rd 1
left_col rd 1
top_row rd 1
file_size rd 1
width rd 1
height rd 1
depth rd 1
bgrmode rd 1
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 64
dialog_path rb PROCESS_PATH_BYTES
path rb PROCESS_PATH_BYTES
edit_path rb PROCESS_PATH_BYTES
view rb 128
loaded_name rb 128
input_len rd 1
cursor rd 1
first_col rd 1
select_all rb 1
align 8
drawing_lock rd 1
opened rd 1
window_tid rq 5
drawing_panel rd 1
if $ > 0x1007ef000
        err
end if
end virtual

start:
        cld
        push    0
        push    rdi
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     [window_tid],rax
        pop     rdi
        mov     dword [bgrmode],BACKGROUND_TILE
        mov     rsi,rdi
        cmp     byte [rsi],0
        je      .empty
        mov     eax,[rsi]
        and     eax,0xdfdfdfdf
        cmp     eax,'BOOT'
        jne     .switch
        cmp     byte [rsi+4],0
        jne     .switch
        lea     rsi,[default_name]
        jmp     .apply
.switch:
        cmp     byte [rsi],'\'
        jne     .file
        mov     al,[rsi+1]
        and     al,0xdf
        cmp     al,'T'
        je      .path
        cmp     al,'S'
        jne     fail
        mov     dword [bgrmode],BACKGROUND_STRETCH
.path:
        add     rsi,2
        cmp     byte [rsi],' '
        jne     fail
.skip:
        inc     rsi
        cmp     byte [rsi],' '
        je      .skip
.apply:
        call    set_path
        call    load_image
        test    rax,rax
        jnz     fail
        call    background
        test    rax,rax
        jnz     fail
        jmp     quit
.empty:
        lea     rsi,[default_name]
        call    set_path
        jmp     place
.file:
        call    set_path
        jmp     open_image

set_path:
        lea     rdi,[path]
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        ret
free_block:
        test    rsi,rsi
        jz      .done
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
.done:
        ret
load_image:
        lea     rsi,[path]
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .missing
        mov     r8,rax
        lea     r9,[rax+rdx]
        lea     rax,[bad_file]
        cmp     rdx,54
        jb      .free
        call    convert
        test    rax,rax
        jnz     .free
        ; Snapshot the successful image name, even if the file dialog
        ; later selects an invalid path. Keep whole UTF-8 characters.
        push    r8
        lea     rdi,[path]
        xor     ecx,ecx
        mov     edx,29
.name:
        cmp     byte [rdi+rcx],0
        je      .copy_name
        call    line_next
        cmp     ecx,127
        ja      .invalid_name
        dec     edx
        jnz     .name
        jmp     .copy_name
.invalid_name:
        xor     ecx,ecx
.copy_name:
        mov     rsi,rdi
        lea     rdi,[loaded_name]
        rep movsb
        mov     byte [rdi],0
        pop     r8
        xor     eax,eax
.free:
        push    rax
        mov     rsi,r8
        call    free_block
        pop     rax
        ret
.missing:
        lea     rax,[missing]
        ret
background:
        ; Follow KIV's apply_wallpaper for oversized images. Keep the first
        ; logical desktop for tile and sample the whole image for stretch.
        mov     r12d,[width]
        mov     r13d,[height]
        mov     r14d,r12d
        mov     r15d,r13d
        mov     ecx,BACKGROUND_MAX_WIDTH
        cmp     r12d,ecx
        cmova   r12d,ecx
        mov     ecx,BACKGROUND_MAX_HEIGHT
        cmp     r13d,ecx
        cmova   r13d,ecx
        xor     ebx,ebx
        mov     rsi,[pixels]
        cmp     r12d,r14d
        jne     .resize
        cmp     r13d,r15d
        je      .publish
.resize:
        mov     esi,r12d
        imul    esi,r13d
        shl     esi,2
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_BLOCK_ALLOC
        syscall
        test    rax,rax
        js      .failed
        mov     rbx,rax
        mov     rdi,rax
        cmp     dword [bgrmode],BACKGROUND_TILE
        jne     .stretch
        mov     rsi,[pixels]
        mov     edx,r13d
.tile:
        mov     r8,rsi
        mov     ecx,r12d
        rep movsd
        lea     rsi,[r8+r14*4]
        dec     edx
        jnz     .tile
        jmp     .resized
.stretch:
        xor     r8d,r8d
.row:
        mov     eax,r8d
        imul    eax,r15d
        xor     edx,edx
        div     r13d
        imul    eax,r14d
        mov     rsi,[pixels]
        lea     rsi,[rsi+rax*4]
        xor     ecx,ecx
.pixel:
        mov     eax,ecx
        imul    eax,r14d
        xor     edx,edx
        div     r12d
        mov     eax,[rsi+rax*4]
        stosd
        inc     ecx
        cmp     ecx,r12d
        jb      .pixel
        inc     r8d
        cmp     r8d,r13d
        jb      .row
.resized:
        mov     rsi,rbx
.publish:
        mov     edx,r13d
        shl     edx,16
        or      edx,r12d
        mov     r10d,[bgrmode]
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_BACKGROUND
        syscall
        push    rax
        mov     rsi,rbx
        call    free_block
        pop     rax
        test    rax,rax
        jns     .ok
.failed:
        lea     rax,[rejected]
        ret
.ok:
        xor     eax,eax
        ret
fail:
        mov     edi,1
        jmp     exit
quit:
        xor     edi,edi
exit:
        mov     eax,SYS_EXIT
        syscall

; The four windows retain independent kernel surfaces. Only one thread
; uses the conversion buffer and shared software canvas at a time.
lock_image:
        push    rax
        push    rdi
        push    rsi
.try:
        lock bts dword [drawing_lock],0
        jnc     .done
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        jmp     .try
.done:
        pop     rsi
        pop     rdi
        pop     rax
        ret
unlock_image:
        mov     dword [drawing_lock],0
        ret

open_image:
        call    lock_image
        call    load_image
        mov     [status],rax
        call    unlock_image
        mov     edx,3
        call    request_redraw
place:
        mov     eax,[width]
        add     eax,10
        mov     ecx,210
        cmp     eax,ecx
        cmovb   eax,ecx
        mov     ecx,CLIENT_W
        cmp     eax,ecx
        cmova   eax,ecx
        mov     edx,[height]
        add     edx,36
        mov     ecx,52
        cmp     edx,ecx
        cmovb   edx,ecx
        mov     ecx,CLIENT_H
        cmp     edx,ecx
        cmova   edx,ecx
        cmp     [wnd_width],eax
        jne     .request
        cmp     [wnd_height],edx
        je      redraw
.request:
        mov     ecx,[wnd_width]
        mov     [wnd_width],eax
        mov     [wnd_height],edx
        mov     edx,80 or (80 shl 16)
        test    ecx,ecx
        jz      .place
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        mov     edx,80 or (80 shl 16)
        cmp     rax,24 shl 16
        jl      .place
        lea     edx,[rax-24*65536]
.place:
        mov     esi,[wnd_height]
        shl     esi,16
        or      esi,[wnd_width]
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      fail
        set_native_caption title
redraw:
        call    lock_image
        mov     eax,[rsp]
        mov     [drawing_panel],eax
        call    draw_window
        call    unlock_image
still:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW or EVENT_SCROLL or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      fail
        test    eax,EVENT_WINDOW_CLOSE
        jnz     close_panel
        test    eax,EVENT_POINTER
        jnz     button
        test    eax,EVENT_SCROLL
        jnz     wheel
        test    eax,EVENT_KEY
        jz      redraw
        mov     eax,SYS_READ_KEY
        syscall
        ; A focus-loss event may leave no queued key.
        test    edx,edx
        jz      still
        test    dl,0x80
        jnz     still
        cmp     dword [rsp],0
        je      .normal
        cmp     dl,1
        je      close_panel
        cmp     dword [rsp],3
        je      close_panel
        cmp     dword [rsp],4
        je      .mode
        cmp     dl,0x1c
        je      accept_path
        cmp     dl,0x3c
        je      browse
        lea     rdi,[edit_path]
        mov     r9d,PROCESS_PATH_BYTES-1
        call    line_edit_key
        jmp     redraw
.mode:
        cmp     dl,0x1c
        je      apply
        cmp     dl,0x48
        je      .flip
        cmp     dl,0x50
        jne     still
.flip:
        xor     dword [bgrmode],BACKGROUND_TILE xor BACKGROUND_STRETCH
        jmp     redraw
.normal:
        cmp     dl,1
        je      quit
        cmp     dl,0x48
        je      .up
        cmp     dl,0x50
        je      .down
        cmp     dl,0x4b
        je      .left
        cmp     dl,0x4d
        je      .right
        movzx   eax,dl
        dec     eax
        jmp     action
.up:
        sub     dword [top_row],32
        jmp     clamp
.down:
        add     dword [top_row],32
        jmp     clamp
.left:
        sub     dword [left_col],32
        jmp     clamp
.right:
        add     dword [left_col],32
        jmp     clamp
wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        cmp     dword [rsp],0
        jne     still
        shl     eax,5
        sub     [top_row],eax
clamp:
        xor     ecx,ecx
        mov     eax,[width]
        sub     eax,CLIENT_W-10
        cmp     eax,[left_col]
        cmovg   eax,[left_col]
        test    eax,eax
        cmovs   eax,ecx
        mov     [left_col],eax
        mov     eax,[height]
        sub     eax,CLIENT_H-36
        cmp     eax,[top_row]
        cmovg   eax,[top_row]
        test    eax,eax
        cmovs   eax,ecx
        mov     [top_row],eax
        jmp     redraw

button:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        cmp     dword [rsp],0
        je      .toolbar
        add     ecx,5
        add     eax,30
        jmp     .panel
.toolbar:
        cmp     eax,5
        jb      still
        cmp     eax,25
        jae     .panel
        sub     ecx,10
        cmp     ecx,192
        jae     still
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,48
        div     ecx
        cmp     edx,46
        jae     still
        inc     eax
        jmp     action
.panel:
        cmp     dword [rsp],3
        je      still
        cmp     dword [rsp],1
        jne     .background
        sub     eax,77
        cmp     eax,20
        jae     still
        sub     ecx,15
        cmp     ecx,86
        jb      browse
        sub     ecx,186
        cmp     ecx,79
        jb      accept_path
        jmp     still
.background:
        cmp     dword [rsp],4
        jne     still
        sub     ecx,70
        cmp     ecx,60
        jae     still
        sub     eax,52
        cmp     eax,15
        jb      .tile
        cmp     eax,30
        jb      .stretch
        cmp     eax,50
        jb      apply
        jmp     still
.tile:
        mov     dword [bgrmode],BACKGROUND_TILE
        jmp     redraw
.stretch:
        mov     dword [bgrmode],BACKGROUND_STRETCH
        jmp     redraw
action:
        dec     eax
        cmp     eax,3
        ja      still
        inc     eax
        mov     qword [status],0
        cmp     eax,2
        je      open_image
        cmp     eax,1
        je      .launch
        cmp     qword [pixels],0
        jne     .launch
        lea     rax,[required]
        mov     [status],rax
        jmp     redraw
.launch:
        lock bts [opened],eax
        jc      activate_dialog
        mov     r14d,eax
        mov     edx,eax
        lea     rsi,[dialog_thread]
        mov     edi,PROCESS_THREAD_CREATE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     redraw
        lock btr [opened],r14d
        lea     rax,[no_window]
        mov     [status],rax
        jmp     redraw

activate_dialog:
        lea     rdx,[window_tid]
        mov     rdx,[rdx+rax*8]
        test    rdx,rdx
        jz      redraw
        mov     esi,WINDOW_ACTIVATE
        call    control_window
        jmp     redraw
request_redraw:
        lea     rax,[window_tid]
        mov     rdx,[rax+rdx*8]
        test    rdx,rdx
        jz      .done
        mov     esi,WINDOW_REQUEST_REDRAW
        jmp     control_window
.done:
        ret
control_window:
        mov     edi,SYSTEM_WINDOW_CONTROL
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        ret

dialog_thread:
        cld
        push    rdi
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ATTACH
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      dialog_failed
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,[rsp]
        lea     rsi,[dialog_widths]
        mov     esi,[rsi+rax*4]
        or      esi,80 shl 16
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      dialog_failed
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     rdx,[rsp]
        lea     rsi,[window_tid]
        mov     [rsi+rdx*8],rax
        cmp     dword [rsp],1
        je      file_panel
        cmp     dword [rsp],3
        je      .info
        set_native_caption background_title
        jmp     redraw
.info:
        set_native_caption info_title
        jmp     redraw
dialog_failed:
        lea     rax,[no_window]
        mov     [status],rax
        jmp     notify_main
apply:
        call    lock_image
        call    background
        mov     [status],rax
        call    unlock_image
notify_main:
        xor     edx,edx
        call    request_redraw
close_panel:
        mov     eax,[rsp]
        test    eax,eax
        jz      quit
        lea     rdx,[window_tid]
        mov     qword [rdx+rax*8],0
        lock btr [opened],eax
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2
file_panel:
        set_native_caption file_title
        lea     rsi,[path]
.edit:
        lea     rdi,[edit_path]
        push    rsi
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        pop     rsi
        call    field_from_string
        jmp     redraw
accept_path:
        call    lock_image
        lea     rsi,[edit_path]
        call    set_path
        call    unlock_image
        jmp     close_panel
browse:
        call    open_file_dialog
        test    rax,rax
        js      still
        xor     ebx,ebx
.poll:
        call    poll_file_dialog
        or      ebx,eax
        cmp     qword [dialog_pid],0
        je      .reaped
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.reaped:
        test    ebx,ebx
        jz      redraw
        lea     rsi,[dialog_path]
        jmp     file_panel.edit

include 'convert.inc'
include 'draw.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include '../common/line-edit.inc'
include '../common/open-dialog.inc'
include '../common/utf8.inc'
dialog_filter db 'bmp',0
default_name db '/sys/bgr.bmp',0
title db 'MeView v.0.4'
.end:
required db 'Open a BMP first.',0
missing db 'Cannot read file.',0
bad_file db 'Invalid or unsupported BMP.',0
rejected db 'Background rejected.',0
font6 file '../../kernel/desktop/assets/classic-font.raw'

dialog_widths dd 0,300,0,330,200
file_title db 'MeView - File'
.end:
info_title db 'MeView - File info'
.end:
background_title db 'MeView - Background'
.end:
no_window db 'No free window slot.',0

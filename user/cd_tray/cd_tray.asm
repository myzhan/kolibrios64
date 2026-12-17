; ATAPI Device Tray Control, using the native optical control syscall.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 180
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/disk.inc'
SYS_SYSTEM = 13

LEFT = 24
COLUMN = 96
BUTTON_W = 84
BUTTON_H = 24
LOAD_Y = 49
EJECT_Y = 87

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
drives dd 1
selected dd 1
status dq 1
label_buffer db 8 dup ?
button_style rd 1
end virtual
include '../common/button.inc'


start:
        cld
        set_native_caption caption
.refresh:
        mov     esi,OPTICAL_TRAY_LIST
        call    tray_call
        mov     [drives],eax
        test    eax,eax
        jz      .paint
        mov     ecx,[selected]
        bt      eax,ecx
        jc      .paint
        bsf     eax,eax
        mov     [selected],eax
.paint:
        call    read_button_style
        call    clear_canvas
        cmp     dword [drives],0
        jne     .columns
        canvas_text LEFT, 20, COLOR_TEXT, missing
        jmp     .footer
.columns:
        xor     r12d,r12d
        mov     r13d,LEFT
.column:
        bt      [drives],r12d
        jnc     .advance
        cmp     [selected],r12d
        jne     .label
        canvas_box r13d, 16, BUTTON_W, BUTTON_H, COLOR_SELECTED
.label:
        mov     dword [label_buffer],'Driv'
        mov     word [label_buffer+4],'e '
        lea     eax,[r12+'0']
        mov     word [label_buffer+6],ax
        lea     r14d,[r13+13]
        canvas_text r14d, 20, COLOR_TEXT, label_buffer
        canvas_button r13d, LOAD_Y, BUTTON_W, BUTTON_H, COLOR_PANEL
        canvas_text r14d, LOAD_Y+4, COLOR_TEXT, load_label
        canvas_button r13d, EJECT_Y, BUTTON_W, BUTTON_H, COLOR_PANEL
        canvas_text r14d, EJECT_Y+4, COLOR_TEXT, eject_label
.advance:
        add     r13d,COLUMN
        inc     r12d
        cmp     r12d,DISK_MAX_MEDIA
        jb      .column
.footer:
        canvas_text LEFT, 126, COLOR_MUTED, keys
        mov     rcx,[status]
        test    rcx,rcx
        jz      .present
        mov     edi,LEFT
        mov     esi,152
        mov     edx,COLOR_TITLE
        call    draw_text
.present:
        call    present_canvas
.wait:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        syscall
        test    eax,EVENT_REDRAW
        jnz     .paint
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .wait
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        mov     ecx,eax
        shr     ecx,16
        movzx   eax,ax
        sub     eax,LEFT
        cmp     eax,DISK_MAX_MEDIA*COLUMN
        jae     .wait
        xor     edx,edx
        mov     esi,COLUMN
        div     esi
        cmp     edx,BUTTON_W
        jae     .wait
        bt      [drives],eax
        jnc     .wait
        mov     esi,OPTICAL_TRAY_LOAD
        sub     ecx,LOAD_Y
        cmp     ecx,BUTTON_H
        jb      .clicked
        mov     esi,OPTICAL_TRAY_EJECT
        sub     ecx,EJECT_Y-LOAD_Y
        cmp     ecx,BUTTON_H
        jae     .wait
.clicked:
        mov     [selected],eax
        jmp     .command
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
        cmp     edx,0x3f               ; F5 refresh
        je      .refresh
        cmp     dword [drives],0
        je      .wait
        cmp     edx,0x14b
        je      .left
        cmp     edx,0x14d
        je      .right
        mov     esi,OPTICAL_TRAY_LOAD
        cmp     edx,0x3c
        je      .command
        mov     esi,OPTICAL_TRAY_EJECT
        cmp     edx,0x153
        jne     .wait
.command:
        mov     ebx,esi
        mov     edx,[selected]
        call    tray_call
        lea     rdx,[failed]
        test    rax,rax
        jnz     .show
        lea     rdx,[ejected]
        cmp     ebx,OPTICAL_TRAY_EJECT
        je      .show
        lea     rdx,[loaded]
.show:
        mov     [status],rdx
        jmp     .refresh
.left:
        mov     eax,[selected]
.prev:
        dec     eax
        js      .wait
        bt      [drives],eax
        jnc     .prev
        jmp     .select
.right:
        mov     eax,[selected]
.next:
        inc     eax
        cmp     eax,DISK_MAX_MEDIA
        jae     .wait
        bt      [drives],eax
        jnc     .next
.select:
        mov     [selected],eax
        mov     qword [status],0
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

tray_call:
        mov     edi,SYSTEM_OPTICAL_TRAY
        mov     eax,SYS_SYSTEM
        syscall
        ret

caption db 'ATAPI Device Tray Control'
.end:
load_label db 'Load',0
eject_label db 'Eject',0
keys db 'Left/Right Drive   F2 Load   Del Eject   F5 Refresh   Esc',0
missing db 'No ATAPI drives found.',0
loaded db 'Load completed.',0
ejected db 'Eject completed.',0
failed db 'The drive did not complete the tray command.',0

include '../common/canvas.inc'

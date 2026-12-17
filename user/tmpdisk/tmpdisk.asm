; Native temporary volume control panel.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/process.inc'
include '../common/tmpdisk.inc'

SYS_SYSTEM = 13
SYS_PROCESS = 10
ROWS_Y = 38
ROW_HEIGHT = 19

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
selected    rd 1
present     rd 1
edit_value  rd 1
edit_digits rd 1
mode        db 1              ; 0 list, 1 create input, 2 remove confirmation
status      rq 1
row_text    rb 44
size_text   rb 12
path        rb 8
button_style rd 1
end virtual
include '../common/button.inc'


entry:
        cld
        set_native_caption caption
.paint:
        call    update_volumes
        call    read_button_style
        call    clear_canvas
        canvas_text 24, 12, COLOR_TITLE, heading
        canvas_text 437, 12, COLOR_MUTED, images_hint
        xor     r12d,r12d
.row:
        mov     esi,r12d
        imul    esi,ROW_HEIGHT
        add     esi,ROWS_Y
        cmp     r12d,[selected]
        jne     .label
        canvas_box 24, esi, 592, ROW_HEIGHT, COLOR_SELECTED
.label:
        mov     dword [row_text], '/tmp'
        mov     eax,r12d
        add     al,'0'
        mov     ah,'/'
        mov     word [row_text+4],ax
        mov     byte [row_text+6],0
        mov     edi,36
        mov     esi,r12d
        imul    esi,ROW_HEIGHT
        add     esi,ROWS_Y+2
        mov     edx,COLOR_TEXT
        lea     rcx,[row_text]
        call    draw_text
        bt      [present],r12d
        jnc     .empty
        mov     esi,TMPDISK_INFO
        mov     edx,r12d
        call    tmpdisk_call
        lea     rdi,[size_text]
        call    format_decimal
        lea     rcx,[size_text]
        jmp     .capacity
.empty:
        lea     rcx,[unused]
.capacity:
        mov     edi,176
        mov     esi,r12d
        imul    esi,ROW_HEIGHT
        add     esi,ROWS_Y+2
        mov     edx,COLOR_TEXT
        call    draw_text
        bt      [present],r12d
        jnc     .next
        mov     esi,r12d
        imul    esi,ROW_HEIGHT
        add     esi,ROWS_Y+2
        canvas_text 241, esi, COLOR_MUTED, units
.next:
        inc     r12d
        cmp     r12d,10
        jb      .row

        cmp     byte [mode],1
        je      .size
        cmp     byte [mode],2
        je      .confirm
        canvas_button 24, 244, 170, 24, COLOR_PANEL
        canvas_button 210, 244, 170, 24, COLOR_PANEL
        canvas_button 396, 244, 170, 24, COLOR_PANEL
        canvas_text 34, 248, COLOR_TEXT, create_button
        canvas_text 220, 248, COLOR_TEXT, open_button
        canvas_text 406, 248, COLOR_TEXT, remove_button
        jmp     .status
.size:
        canvas_text 30, 246, COLOR_TEXT, size_prompt
        mov     eax,[edit_value]
        lea     rdi,[size_text]
        call    format_decimal
        canvas_text 275, 246, COLOR_TEXT, size_text
        canvas_text 30, 269, COLOR_MUTED, size_actions
        jmp     .status
.confirm:
        canvas_text 30, 246, COLOR_TEXT, remove_prompt
.status:
        mov     rcx,[status]
        test    rcx,rcx
        jz      .flip
        mov     edi,30
        mov     esi,293
        mov     edx,COLOR_TITLE
        call    draw_text
.flip:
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
        jnz     .click
        jmp     .wait
.key:
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,0x80
        jnz     .wait
        cmp     byte [mode],1
        je      .size_key
        cmp     byte [mode],2
        je      .remove_key
        cmp     edx,1
        je      .exit
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        je      .down
        cmp     edx,0x3c
        je      .create_prompt
        cmp     edx,0x153
        je      .remove
        cmp     edx,0x1c
        je      .open
        cmp     edx,0x3f
        je      .paint
        cmp     edx,0x41
        je      .images
        jmp     .wait
.up:
        cmp     dword [selected],0
        je      .wait
        dec     dword [selected]
        jmp     .changed
.down:
        cmp     dword [selected],9
        je      .wait
        inc     dword [selected]
.changed:
        mov     qword [status],0
        jmp     .paint
.click:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        cmp     byte [mode],0
        jne     .wait
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,244
        jae     .buttons
        sub     eax,ROWS_Y
        cmp     eax,10*ROW_HEIGHT
        jae     .wait
        cmp     ecx,24
        jb      .wait
        cmp     ecx,616
        jae     .wait
        xor     edx,edx
        mov     esi,ROW_HEIGHT
        div     esi
        mov     [selected],eax
        jmp     .changed
.buttons:
        cmp     eax,268
        jae     .wait
        cmp     ecx,24
        jb      .wait
        cmp     ecx,194
        jb      .create_prompt
        cmp     ecx,210
        jb      .wait
        cmp     ecx,380
        jb      .open
        cmp     ecx,396
        jb      .wait
        cmp     ecx,566
        jb      .remove
        jmp     .wait
.create_prompt:
        call    selected_exists
        jc      .in_use
        mov     dword [edit_value],64
        mov     dword [edit_digits],-1   ; first typed digit replaces the default
        mov     byte [mode],1
        jmp     .changed
.size_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .create
        cmp     edx,0x0e
        je      .backspace
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,9
        ja      .wait
        cmp     dword [edit_digits],4
        jae     .first_digit
        imul    ecx,[edit_value],10
        add     eax,ecx
        inc     dword [edit_digits]
        mov     [edit_value],eax
        jmp     .paint
.first_digit:
        cmp     dword [edit_digits],-1
        jne     .wait
        mov     [edit_value],eax
        mov     dword [edit_digits],1
        jmp     .paint
.backspace:
        cmp     dword [edit_digits],0
        je      .wait
        cmp     dword [edit_digits],-1
        je      .clear_size
        mov     eax,[edit_value]
        xor     edx,edx
        mov     ecx,10
        div     ecx
        mov     [edit_value],eax
        dec     dword [edit_digits]
        jmp     .paint
.clear_size:
        mov     dword [edit_digits],0
        mov     dword [edit_value],0
        jmp     .paint
.create:
        mov     r10d,[edit_value]
        cmp     r10d,33
        jb      .size_error
        cmp     r10d,1024
        ja      .size_error
        mov     esi,TMPDISK_CREATE
        mov     edx,[selected]
        call    tmpdisk_call
        test    rax,rax
        jnz     .error
        lea     rax,[created]
        jmp     .done
.size_error:
        lea     rax,[bad_size]
        mov     [status],rax
        jmp     .paint
.remove:
        call    selected_exists
        jnc     .unavailable
        mov     byte [mode],2
        jmp     .changed
.remove_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        jne     .wait
        mov     esi,TMPDISK_REMOVE
        mov     edx,[selected]
        call    tmpdisk_call
        test    rax,rax
        jz      .removed
        cmp     rax,-12
        jne     .error
        lea     rax,[busy]
        jmp     .done
.removed:
        lea     rax,[removed]
        jmp     .done
.open:
        call    selected_exists
        jnc     .unavailable
        mov     dword [path],'/tmp'
        mov     eax,[selected]
        add     eax,'0' or ('/' shl 8)
        mov     dword [path+4],eax
        lea     rsi,[files]
        lea     rdx,[path]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .error
        jmp     .changed
.images:
        lea     rsi,[virtdisk]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .error
        jmp     .changed
.in_use:
        lea     rax,[occupied]
        jmp     .done
.unavailable:
        lea     rax,[absent]
        jmp     .done
.error:
        lea     rax,[failure]
.done:
        mov     byte [mode],0
        mov     [status],rax
        jmp     .paint
.cancel:
        mov     byte [mode],0
        jmp     .changed
.exit:
        mov     eax,SYS_EXIT
        xor     edi,edi
        syscall

update_volumes:
        xor     esi,esi
        call    tmpdisk_call
        mov     [present],eax
        ret

selected_exists:
        call    update_volumes
        mov     ecx,[selected]
        bt      eax,ecx
        ret

tmpdisk_call:
        mov     edi,SYSTEM_TMPDISK
        mov     eax,SYS_SYSTEM
        syscall
        ret

caption db 'Virtual disks'
.end:
heading db 'Temporary FAT32 volumes',0
images_hint db 'F7 Disk images',0
unused db 'Available slot',0
units db 'MiB',0
create_button db 'F2 Create',0
open_button db 'Enter Open',0
remove_button db 'Del Remove',0
size_prompt db 'Size in MiB (33-1024)',0
size_actions db 'Enter Create   Esc Cancel',0
remove_prompt db 'Remove temporary volume and its files?  Enter Yes  Esc No',0
created db 'Volume created.',0
removed db 'Volume removed.',0
bad_size db 'Enter a size between 33 and 1024 MiB.',0
busy db 'Close files and finish writes on this volume first.',0
occupied db 'This disk slot is already in use.',0
absent db 'This disk slot is empty.',0
failure db 'Could not complete the operation.',0
files db '/PROGRAMS/FILES.BIN',0
virtdisk db '/PROGRAMS/VIRTDISK.BIN',0

include '../common/canvas.inc'

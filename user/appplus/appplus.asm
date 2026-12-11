; Native APP+ distribution selector, following the English stock app_plus form.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 570
WINDOW_CLIENT_HEIGHT = 300
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
FILE_DIALOG_LONG = 1
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 32
dialog_path rb PROCESS_PIPE_BYTES
dir_stat rb 64
volume_count rd 1
selected rd 1
message rq 1
physical rb 24
end virtual

start:
        cld
        cmp     byte [rdi],0
        je      .check
        mov     rsi,rdi
        call    bind_directory
        jmp     .exit
.check:
        lea     rdi,[aux_root]
        lea     rsi,[dir_stat]
        mov     eax,8
        syscall
        test    eax,eax
        jnz     .scan
        test    byte [dir_stat+8],10h
        jnz     .open
.scan:
        ; Discover the stock folder on other mounted FAT32 volumes.
        mov     eax,12
        syscall
        cmp     eax,1
        jbe     .show
        mov     [volume_count],eax
        lea     rsi,[drive_path]
        lea     rdi,[physical]
        mov     ecx,drive_path.end-drive_path
        rep movsb
.next_drive:
        lea     rsi,[physical]
        call    bind_directory
        test    rax,rax
        jz      .open
        inc     byte [physical]
        movzx   eax,byte [physical]
        sub     eax,'0'
        cmp     eax,[volume_count]
        jb      .next_drive
.show:
        set_native_caption warning
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,227 or (100 shl 16)
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.draw:
        call    paint
.wait:
        cmp     qword [dialog_pid],0
        je      .events
        call    poll_file_dialog
        test    eax,eax
        jz      .events
        lea     rsi,[dialog_path]
        call    bind_directory
        test    rax,rax
        jz      .open
        lea     rax,[invalid_dir]
        mov     [message],rax
        jmp     .draw
.events:
        mov     edi,EVENT_MASK
        mov     rsi,EVENT_FOREVER
        cmp     qword [dialog_pid],0
        je      .sleep
        mov     esi,4
.sleep:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
        cmp     edx,15
        jne     .enter
        xor     dword [selected],1
        jmp     .draw
.enter:
        cmp     edx,28
        jne     .wait
        cmp     dword [selected],1
        je      .open
.choose:
        call    open_folder_dialog
        test    rax,rax
        jns     .wait
        lea     rax,[picker_error]
        mov     [message],rax
        jmp     .draw
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,28
        cmp     eax,217
        jb      .wait
        cmp     eax,243
        jae     .second
        cmp     ecx,246
        jb      .choose
        jmp     .wait
.second:
        sub     eax,253
        cmp     eax,26
        jae     .wait
        cmp     ecx,426
        jae     .wait
.open:
        lea     rdi,[ini]
        lea     rsi,[dir_stat]
        mov     eax,8
        syscall
        test    eax,eax
        jnz     .missing
        mov     eax,10
        xor     edi,edi
        lea     rsi,[panel]
        lea     rdx,[ini]
        syscall
        test    rax,rax
        jns     .exit
        lea     rax,[launch_error]
        jmp     .report
.missing:
        lea     rax,[config_error]
.report:
        mov     [message],rax
        jmp     .show
.exit:  xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

bind_directory:
        mov     edi,SYSTEM_SET_AUX_DIR
        mov     eax,SYS_SYSTEM
        syscall
        ret
paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xf0f0f0
        canvas_text 55,25,0xb92234,title
        canvas_text 28,67,0x202020,desc_1
        canvas_text 28,107,0x202020,desc_2
        canvas_text 28,127,0x202020,desc_3
        canvas_text 28,147,0x202020,desc_4
        canvas_text 28,167,0x202020,desc_5
        lea     rsi,[icon]
        lea     rdi,[frame+(24*CLIENT_W+28)*4]
        mov     edx,18
.icon_row:
        mov     ecx,18
        rep movsd
        add     rdi,(CLIENT_W-18)*4
        dec     edx
        jnz     .icon_row
        canvas_box 28,217,246,26,0x888888
        canvas_box 28,253,426,26,0x888888
        mov     eax,0xd8d8d8
        mov     ebx,0xb5d7f1
        cmp     dword [selected],0
        cmove   eax,ebx
        canvas_box 29,218,244,24,eax
        mov     eax,0xd8d8d8
        cmp     dword [selected],1
        cmove   eax,ebx
        canvas_box 29,254,424,24,eax
        canvas_text 38,223,0x202020,choose
        canvas_text 38,259,0x202020,anyway
        mov     rcx,[message]
        test    rcx,rcx
        jz      present_canvas
        mov     edi,28
        mov     esi,191
        mov     edx,0xb92234
        call    draw_text
        jmp     present_canvas
warning db 'Warning!'
.end:
title db 'KolibriOS is running in floppy mode',0
desc_1 db "A lot of apps aren't available.",0
desc_2 db 'The reason is that additional system directory is not mounted.',0
desc_3 db "But you can find and set it manually. Its name is 'kolibrios'.",0
desc_4 db 'You can also download latest-dirstr.7z via WebView and find',0
desc_5 db 'it inside.',0
choose db 'Choose /kolibrios/ folder...',0
anyway db "Open APP+ anyway (some programs won't be available)",0
invalid_dir db 'Could not use the selected directory.',0
picker_error db 'Could not open the folder chooser.',0
config_error db 'Could not read /settings/app_plus.ini.',0
launch_error db 'Could not start System Panel.',0
ini db '/settings/app_plus.ini',0
panel db '/PROGRAMS/SYSPANEL.BIN',0
aux_root db '/kolibrios',0
drive_path db '1:/kolibrios',0
.end:
icon file 'warning.bgrx'
include '../common/canvas.inc'
include '../common/open-dialog.inc'

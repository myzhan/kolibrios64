; Desktop configuration, based on the original DeskCfg Docky page.
WINDOW_CLIENT_WIDTH = 304
WINDOW_CLIENT_HEIGHT = 272
DEMO_X = 128
DEMO_Y = 128
include '../common/rgb-demo.inc'
include '../common/dock.inc'

POSITION_Y = 29
TOP_Y = 52
SIDE_Y = 79
BOTTOM_Y = 106
FULL_Y = 158
CONTROL_Y = 204
BUTTON_H = 22

virtual at RGB_DATA_END
settings rb DOCK_WIDE_BYTES
status dq 1
preferred rd 1
button_style rd 1
end virtual
include '../common/button.inc'


main:
        set_native_caption title
.refresh:
        call    read_settings
        test    eax,eax
        jnz     quit
.paint:
        call    paint
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_REDRAW
        jnz     .paint
        test    al,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      quit
        cmp     edx,0x1c
        je      .start
        cmp     edx,0x153
        je      .stop
        cmp     edx,0x39
        je      .full
        cmp     edx,0x148
        je      .top
        cmp     edx,0x14b
        je      .left
        cmp     edx,0x150
        je      .bottom
        cmp     edx,0x14d
        je      .right
        jmp     .wait
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        cmp     rax,-1
        je      .wait
        test    edx,POLL_PRESS
        jz      .wait
        mov     ecx,eax
        shr     ecx,16
        movzx   eax,ax
        lea     edx,[rcx-TOP_Y]
        cmp     edx,BUTTON_H
        jb      .top_hit
        sub     edx,SIDE_Y-TOP_Y
        cmp     edx,BUTTON_H
        jb      .side_hit
        sub     edx,BOTTOM_Y-SIDE_Y
        cmp     edx,BUTTON_H
        jb      .bottom_hit
        sub     edx,FULL_Y-BOTTOM_Y
        cmp     edx,BUTTON_H
        jb      .full_hit
        sub     edx,CONTROL_Y-FULL_Y
        cmp     edx,BUTTON_H
        jae     .wait
        lea     edx,[rax-16]
        cmp     edx,106
        jb      .stop
        sub     eax,148
        cmp     eax,140
        jb      .start
        jmp     .wait
.top_hit:
        sub     eax,100
        cmp     eax,104
        jb      .top
        jmp     .wait
.side_hit:
        lea     edx,[rax-24]
        cmp     edx,100
        jb      .left
        sub     eax,180
        cmp     eax,100
        jb      .right
        jmp     .wait
.bottom_hit:
        sub     eax,100
        cmp     eax,104
        jb      .bottom
        jmp     .wait
.full_hit:
        sub     eax,16
        cmp     eax,272
        jb      .full
        jmp     .wait
.top:
        mov     edx,DOCK_TOP
        jmp     .edge
.left:
        mov     edx,DOCK_LEFT
        jmp     .edge
.bottom:
        mov     edx,DOCK_BOTTOM
        jmp     .edge
.right:
        mov     edx,DOCK_RIGHT
.edge:
        mov     esi,DOCK_CONTROL_EDGE
        jmp     .save
.full:
        mov     esi,DOCK_CONTROL_FULL
        jmp     .save
.start:
        mov     esi,DOCK_CONTROL_START
        jmp     .save
.stop:
        mov     esi,DOCK_CONTROL_STOP
.save:
        call    dock_settings
        test    eax,eax
        jnz     .save_failed
        mov     qword [status],0
        jmp     .refresh
.save_failed:
        lea     rax,[save_failed]
        mov     [status],rax
        jmp     .refresh

read_settings:
        mov     esi,DOCK_READ_WIDE
        lea     rdx,[settings]
        call    dock_settings
        test    eax,eax
        jnz     .out
        mov     ecx,dword [settings+DOCK_EDGE]
        test    ecx,ecx
        jnz     .ready
        mov     ecx,dword [settings+DOCK_FLAGS]
        shr     ecx,DOCK_SAVED_EDGE_SHIFT
        test    ecx,ecx
        jnz     .ready
        mov     ecx,DOCK_DEFAULT_EDGE
.ready:
        mov     [preferred],ecx
.out:
        ret

dock_settings:
        mov     edi,SYSTEM_DOCK
        mov     eax,SYS_SYSTEM
        syscall
        ret

macro edge_button x,y,w,edge,caption
        mov     r11d,COLOR_PANEL
        mov     ebx,COLOR_SELECTED
        cmp     dword [preferred],edge
        cmove   r11d,ebx
        canvas_button x,y,w,BUTTON_H,r11d
        canvas_text x+8,y+3,COLOR_TEXT,caption
end macro

paint:
        call    read_button_style
        call    clear_canvas
        canvas_text 16,POSITION_Y,COLOR_TITLE,position_label
        edge_button 100,TOP_Y,104,DOCK_TOP,top_label
        edge_button 24,SIDE_Y,100,DOCK_LEFT,left_label
        edge_button 180,SIDE_Y,100,DOCK_RIGHT,right_label
        edge_button 100,BOTTOM_Y,104,DOCK_BOTTOM,bottom_label
        canvas_button 16,FULL_Y,272,BUTTON_H,COLOR_PANEL
        mov     edi,24
        mov     esi,FULL_Y+3
        mov     edx,COLOR_TEXT
        lea     rcx,[full_off]
        lea     rax,[full_on]
        test    dword [settings+DOCK_FLAGS],DOCK_FULL
        cmovnz  rcx,rax
        call    draw_text
        canvas_button 16,CONTROL_Y,106,BUTTON_H,COLOR_PANEL
        canvas_button 148,CONTROL_Y,140,BUTTON_H,COLOR_SELECTED
        canvas_text 24,CONTROL_Y+3,COLOR_TEXT,stop_label
        canvas_text 156,CONTROL_Y+3,COLOR_TEXT,start_label
        mov     rcx,[status]
        test    rcx,rcx
        jnz     .status
        lea     rcx,[stopped_label]
        lea     rax,[running_label]
        cmp     dword [settings+DOCK_EDGE],DOCK_DISABLED
        cmovne  rcx,rax
.status:
        mov     edi,16
        mov     esi,244
        mov     edx,COLOR_MUTED
        call    draw_text
        jmp     present_canvas

title db 'Desktop configuration',0
title.end = $ - 1
position_label db 'Docky position',0
top_label db 'Top',0
left_label db 'Left',0
bottom_label db 'Bottom',0
right_label db 'Right',0
full_off db '[ ] Full size mode',0
full_on db '[x] Full size mode',0
stop_label db 'Stop Docky',0
start_label db 'Start/Restart',0
stopped_label db 'Docky stopped',0
running_label db 'Docky running',0
save_failed db 'Could not save Docky settings.',0

; SPDX-License-Identifier: GPL-2.0-only
; SPDX-FileCopyrightText: 2025 KolibriOS Team
; Native port of programs/other/pipet/pipet.asm by Burer, after Leency.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 221
WINDOW_CLIENT_HEIGHT = 112
include '../common/window.inc'
include '../common/events.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'

SIDE = 7
CELL = 12
GRID_X = 118
GRID_Y = 14
CENTER = SIDE*SIDE/2

virtual at 0x100600000
frame           rd CLIENT_W*CLIENT_H
press_token     rq 1
colors          rd SC_BASE_SIZE/4
pixels          rd SIDE*SIDE
sample          rd SIDE*SIDE
selected        rd 1
active          rb 1
highlight       rb 1
hex_text        rb 7
rgb_text        rb 12
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_SET_LAYER
        xor     edx,edx
        mov     r10d,WINDOW_LAYER_TOP
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        call    activate
        call    get_pixels

redraw:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        mov     byte [highlight],0
paint:
        call    draw_window
still:
        mov     rsi,EVENT_FOREVER
        cmp     byte [active],0
        je      .wait
        mov     esi,2                   ; track the pointer outside our client
.wait:
        mov     edi,EVENT_MASK or EVENT_WINDOW_CLOSE or EVENT_REDRAW
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     quit
        test    eax,EVENT_REDRAW
        jnz     redraw
        test    eax,EVENT_POINTER
        jnz     mouse
        test    eax,EVENT_KEY
        jnz     key
        call    get_pixels
        jne     paint
        jmp     still

key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,0x19                ; P
        je      pick
        cmp     edx,0x13                ; R
        je      copy_rgb
        cmp     edx,0x2e                ; C
        je      copy_hex
        cmp     edx,1
        jne     still
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

mouse:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        ; A client click acts on the displayed sample, including grid clicks.
        mov     byte [active],0
        movzx   ecx,ax
        shr     eax,16
        cmp     ecx,GRID_X
        jae     .grid
        sub     ecx,9
        cmp     ecx,98
        jae     still
        sub     eax,13
        cmp     eax,22
        jae     .codes
        cmp     ecx,22
        jb      pick
        jmp     still
.codes:
        sub     eax,32
        cmp     eax,22
        jb      copy_hex
        sub     eax,32
        cmp     eax,22
        jb      copy_rgb
        jmp     still
.grid:
        sub     ecx,GRID_X
        sub     eax,GRID_Y
        cmp     ecx,SIDE*CELL
        jae     still
        cmp     eax,SIDE*CELL
        jae     still
        mov     esi,CELL
        xor     edx,edx
        div     esi
        imul    edi,eax,SIDE
        mov     eax,ecx
        xor     edx,edx
        div     esi
        add     eax,edi
        mov     [selected],eax
        jmp     paint

activate:
        mov     byte [active],1
        mov     dword [selected],CENTER
        mov     qword [press_token],-1
        ret

pick:
        call    activate
        call    get_pixels              ; ignore the press that activated Pipet
        canvas_box 117,13,86,86,0xffffff
        canvas_text 144,49,0,msg_pick
        call    feedback
        mov     byte [highlight],1
        call    get_pixels
        jmp     paint

copy_hex:
        lea     rsi,[hex_text]
        mov     edx,6
        mov     ebx,44
        jmp     copy
copy_rgb:
        lea     rsi,[rgb_text]
        mov     edx,11
        mov     ebx,76
copy:
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        mov     r10d,CLIP_CP866
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      still
        inc     ebx
        canvas_box 9,ebx,98,22,0xffffff
        add     ebx,4
        canvas_text 9,ebx,0,msg_copy
        call    feedback
        jmp     paint

feedback:
        call    present_canvas
        mov     edi,PROC_SLEEP
        mov     esi,EVENT_TICKS_PER_SECOND/2
        mov     eax,SYS_PROCESS
        syscall
        ret

; The kernel clamps the square and excludes the cursor. A new global
; left press samples its recorded coordinates even after a quick release.
; Return ZF clear only when the displayed pixels changed.
get_pixels:
        mov     edi,SYSTEM_SCREEN_PICK
        lea     rsi,[sample]
        mov     r10d,SIDE
        mov     rdx,[press_token]
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,SIDE*SIDE*4
        jne     .unchanged
        xchg    rdx,[press_token]
        cmp     rdx,-1
        je      .compare
        cmp     rdx,[press_token]
        je      .compare
        mov     byte [active],0
.compare:
        lea     rsi,[sample]
        lea     rdi,[pixels]
        mov     ecx,SIDE*SIDE
        repe cmpsd
        je      .unchanged
        lea     rsi,[sample]
        lea     rdi,[pixels]
        mov     ecx,SIDE*SIDE
        rep movsd
        ret
.unchanged:
        xor     eax,eax
        ret

; EAX = 00RRGGBB. Keep the clipboard separators out of the colored labels.
format_color:
        mov     esi,eax
        lea     rdi,[hex_text+6]
        mov     byte [rdi],0
        lea     r8,[digits]
        mov     ecx,6
.hex:
        mov     edx,eax
        and     edx,15
        mov     dl,[r8+rdx]
        dec     rdi
        mov     [rdi],dl
        shr     eax,4
        loop    .hex
        lea     rdi,[rgb_text+11]
        mov     byte [rdi],0
        mov     r8d,10
        mov     r9d,3
.channel:
        movzx   eax,sil
        mov     ecx,3
.decimal:
        xor     edx,edx
        div     r8d
        add     dl,'0'
        dec     rdi
        mov     [rdi],dl
        loop    .decimal
        shr     esi,8
        dec     r9d
        jz      .done
        dec     rdi
        mov     byte [rdi],','
        jmp     .channel
.done:
        ret

macro inset x,y,w,h
        canvas_box x,y,w,h,[colors+SC_WORK_GRAPH]
        canvas_box x,y,w-1,h-1,[colors+SC_WORK_DARK]
        canvas_box x+1,y+1,w-2,h-2,0xffffff
end macro

draw_window:
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        inset 8,12,24,24
        inset 40,12,68,24
        inset 8,44,100,24
        inset 8,76,100,24
        inset 116,12,88,88
        cmp     byte [highlight],0
        je      .icon
        canvas_box 9,13,22,22,[colors+SC_WORK_LIGHT]
.icon:
        lea     rsi,[pipet_icon]
        lea     rdi,[frame+15*STRIDE+11*4]
        mov     edx,18
.row:
        mov     ecx,18
.pixel:
        lodsd
        test    eax,0xff000000
        jnz     .transparent
        mov     [rdi],eax
.transparent:
        add     rdi,4
        loop    .pixel
        add     rdi,STRIDE-18*4
        dec     edx
        jnz     .row

        lea     r12,[pixels]
        mov     eax,[selected]
        mov     ebx,[r12+rax*4]
        and     ebx,0xffffff
        canvas_box 42,14,64,20,ebx
        mov     eax,ebx
        call    format_color
        canvas_text 34,49,0,hex_text
        mov     byte [rgb_text+3],0
        mov     byte [rgb_text+7],0
        canvas_text 14,81,0xff0000,rgb_text
        canvas_text 46,81,0x008000,rgb_text+4
        canvas_text 78,81,0x0000ff,rgb_text+8
        mov     byte [rgb_text+3],','
        mov     byte [rgb_text+7],','

        xor     r13d,r13d
        mov     r15d,GRID_Y
.grid_row:
        mov     r14d,GRID_X
.cell:
        mov     ebx,[r12+r13*4]
        and     ebx,0xffffff
        cmp     r13d,[selected]
        jne     .plain
        canvas_box r14d,r15d,CELL,CELL,0xff0000
        lea     edi,[r14+2]
        lea     esi,[r15+2]
        canvas_box edi,esi,CELL-4,CELL-4,ebx
        jmp     .next
.plain:
        canvas_box r14d,r15d,CELL,CELL,ebx
.next:
        inc     r13d
        add     r14d,CELL
        cmp     r14d,GRID_X+SIDE*CELL
        jb      .cell
        add     r15d,CELL
        cmp     r13d,SIDE*SIDE
        jb      .grid_row
        jmp     present_canvas

caption db 'Pipet'
.end:
msg_pick db 'Pick',0
msg_copy db '   Copied   ',0
digits db '0123456789ABCDEF'
pipet_icon file '../../kernel/desktop/assets/classic-menu.bgrx':39*18*18*4,18*18*4

include '../common/canvas.inc'

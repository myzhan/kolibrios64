; Battery Indicator v0.ALPHA by Gluk, programs/system/battery/bi.asm.
; Native ACPI slots replace 32-bit APM calls. Keep the 48x64 meter inside
; a standard K64 window so the title bar controls and slot data fit.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 208
WINDOW_CLIENT_HEIGHT = 96
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/taskbar-config.inc'
include '../common/battery.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
show_time rd 1
hidden rd 1
work_size rd 1
colors rd SC_MAX_SIZE/4
taskbar rb TASKBAR_BYTES
compact rb 16
battery_data_base = $
end virtual
include '../common/battery-view.inc'

start:
        cld
        set_native_caption title
        ; Original 66.4 registration, scan 48 decimal, modifiers 0110h.
        ; A full hotkey table must not prevent ordinary foreground use.
        mov     edi,PROCESS_HOTKEY_REGISTER
        mov     esi,0x30
        mov     edx,0x110
        mov     eax,SYS_PROCESS
        syscall
.redraw:
        call    place
        call    battery_refresh
        call    draw_window
        call    present_canvas
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     esi,10*EVENT_TICKS_PER_SECOND
        cmp     dword [hidden],0
        je      .poll
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
.poll:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      .exit
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .redraw
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,8
        cmp     ecx,48
        jae     .details
        sub     eax,16
        cmp     eax,64
        jb      .toggle
        jmp     .wait
.details:
        sub     ecx,58
        cmp     ecx,134
        jae     .wait
        cmp     eax,72
        jae     .next
        sub     eax,47
        cmp     eax,22
        jb      .toggle
        jmp     .wait
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     eax,2
        jne     .normal
        cmp     edx,0x30
        jne     .wait
        ; Only withdraw on a delivered registration. The process keeps
        ; receiving Ctrl+Alt+B even with no window or task button.
        mov     esi,[hidden]
        mov     edi,SYSTEM_WINDOW_VISIBLE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .wait
        xor     dword [hidden],1
        jnz     .wait
        mov     dword [work_size],0
        jmp     .redraw
.normal:
        cmp     dword [hidden],0
        jne     .wait
        cmp     dl,1
        je      .exit
        cmp     dl,0x40
        je      .next
        cmp     dl,0x4d
        je      .next
        cmp     dl,0x39
        je      .toggle
        cmp     dl,28
        jne     .wait
.toggle:
        xor     dword [show_time],1
        jmp     .redraw
.next:
        call    battery_next
        jmp     .redraw
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

; Use the actual lower edge of the workspace (original 48.5), including
; a disabled or top-aligned panel. Leave user moves alone between changes.
place:
        mov     edi,SYSTEM_TASKBAR
        xor     esi,esi
        lea     rdx,[taskbar]
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        shr     eax,16
        mov     ecx,dword [taskbar+TASKBAR_FLAGS]
        and     ecx,TASKBAR_ENABLED or TASKBAR_TOP
        cmp     ecx,TASKBAR_ENABLED
        jne     .bottom
        sub     eax,dword [taskbar+TASKBAR_HEIGHT]
.bottom:
        xor     ecx,ecx
        sub     edx,CLIENT_W+7
        cmovb   edx,ecx
        sub     eax,CLIENT_H+24+7
        cmovb   eax,ecx
        shl     eax,16
        or      edx,eax
        cmp     edx,[work_size]
        je      .done
        mov     [work_size],edx
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.done:
        ret

draw_window:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_MAX_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        canvas_box 24,16,16,4,0
        canvas_box 25,17,14,3,[colors+SC_FRAME]
        canvas_box 8,20,48,60,0
        canvas_box 9,21,46,58,[colors+SC_FRAME]
        canvas_box 10,22,44,44,0
        canvas_box 11,23,42,42,[colors+SC_WORK]
        mov     eax,dword [bat_record+BATTERY_PERCENT]
        cmp     eax,100
        ja      .values
        ; Gluk's eight divisions. A real zero has one bar, an unavailable
        ; reading none, and exactly 100 percent saturates at eight.
        shl     eax,3
        xor     edx,edx
        mov     ecx,100
        div     ecx
        inc     eax
        cmp     eax,8
        jbe     .count
        mov     eax,8
.count:
        mov     r12d,eax
        mov     r13d,59
.bar:
        canvas_box 13,r13d,38,4,[colors+SC_WORK_GRAPH]
        sub     r13d,5
        dec     r12d
        jnz     .bar
.values:
        canvas_text 68,6,[colors+SC_WORK_TEXT],bat_slot_text
        mov     rcx,[bat_source]
        mov     edi,128
        mov     esi,6
        mov     edx,[colors+SC_WORK_TEXT]
        call    draw_text
        mov     rcx,[bat_condition]
        mov     edi,68
        mov     esi,26
        mov     edx,[colors+SC_WORK_TEXT]
        call    draw_text
        canvas_box 66,47,134,22,[colors+SC_WORK_BUTTON]
        canvas_box 9,68,45,10,[colors+SC_WORK_BUTTON]
        lea     rcx,[bat_percentage]
        lea     rsi,[no_percent]
        cmp     dword [show_time],0
        jne     .time
        cmp     dword [bat_record+BATTERY_PERCENT],100
        cmovbe  rsi,rcx
        jmp     .value
.time:
        lea     rcx,[bat_time]
        lea     rsi,[no_time]
        mov     eax,dword [bat_record+BATTERY_MINUTES]
        cmp     eax,999999
        ja      .value
        lea     rdi,[compact]
        call    format_decimal
        mov     word [rdi-1],'m'
        lea     rsi,[compact]
        lea     rcx,[bat_time]
.value:
        push    rcx
        lea     r8,[frame+69*STRIDE+11*4]
        mov     ebx,[colors+SC_WORK_BUTTON_TEXT]
        call    draw_text6
        pop     rcx
        mov     edi,72
        mov     esi,50
        mov     edx,[colors+SC_WORK_BUTTON_TEXT]
        call    draw_text
        canvas_text 68,74,[colors+SC_WORK_TEXT],hint
        ret
title db 'Battery Indicator'
.end:
hint db 'F6 Next battery',0
no_percent db '???%',0
no_time db '??m',0
include '../common/canvas.inc'
include '../common/text6.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'

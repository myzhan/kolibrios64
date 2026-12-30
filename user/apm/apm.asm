; Advanced Power Management, native x86-64 adaptation of system/apm.
; Copyright (C) KolibriOS team 2009-2011. GNU General Public License.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 464
WINDOW_CLIENT_HEIGHT = 254
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/disk.inc'
include '../common/volumes.inc'
include '../common/battery.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
generation rq 1
message rq 1
selected rd 1
pending rd 1
button_style rd 1
available rd 1
standby_sent rd 1
power_mode rd 1
capacity rb 21
seconds rb 8
info rb DISK_INFO_SIZE
label_buf rb 8
battery_data_base = $
end virtual
include '../common/battery-view.inc'
include '../common/button.inc'

start:
        cld
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (120 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.clear:
        mov     qword [message],0
.refresh:
        mov     dword [pending],0
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        cmp     r9,[generation]
        je      .same_media
        mov     dword [standby_sent],0
.same_media:
        mov     [generation],r9
        mov     dword [available],0
        xor     ebx,ebx
.scan:
        mov     edx,ebx
        call    disk_info
        test    rax,rax
        js      .next
        test    dword [info+DISK_FLAGS],DISK_FLAG_OPTICAL
        jnz     .next
        mov     eax,dword [info+DISK_TRANSPORT]
        sub     eax,DISK_TRANSPORT_ATA
        cmp     eax,DISK_TRANSPORT_AHCI-DISK_TRANSPORT_ATA
        ja      .next
        bts     [available],ebx
.next:
        inc     ebx
        cmp     ebx,DISK_MAX_MEDIA
        jb      .scan
        mov     ecx,[selected]
        bt      [available],ecx
        jc      .paint
        bsf     ecx,[available]
        jz      .paint
        mov     [selected],ecx
.paint:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        call    battery_refresh
        canvas_text 12,8,0x564242,source_label
        mov     rcx,[bat_source]
        mov     edi,132
        mov     esi,8
        mov     edx,0x142537
        call    draw_text
        canvas_text 228,8,0x564242,system_line
        canvas_text 12,28,0x142537,bat_slot_text
        mov     rcx,[bat_condition]
        mov     edi,92
        mov     esi,28
        mov     edx,0x142537
        call    draw_text
        canvas_text 204,28,0x347636,bat_percentage
        call    battery_life
        canvas_text 384,28,0x564242,bat_key
        cmp     dword [available],0
        jne     .tabs
        canvas_text 12,78,0x564242,missing
        jmp     .footer
.tabs:
        xor     r12d,r12d
        mov     r13d,12
.tab:
        bt      [available],r12d
        jnc     .advance
        mov     ebp,0xe0e8ef
        cmp     [selected],r12d
        jne     .name
        mov     ebp,0x9cc6e3
.name:
        canvas_button r13d,52,68,24,ebp
        mov     dword [label_buf],'Disk'
        mov     byte [label_buf+4],' '
        lea     eax,[r12+'0']
        mov     word [label_buf+5],ax
        lea     r14d,[r13+10]
        canvas_text r14d,56,0x142537,label_buf
.advance:
        add     r13d,74
        inc     r12d
        cmp     r12d,DISK_MAX_MEDIA
        jb      .tab
        mov     edx,[selected]
        call    disk_info
        test    rax,rax
        js      .changed
        test    dword [info+DISK_FLAGS],DISK_FLAG_OPTICAL
        jnz     .changed
        lea     rcx,[ide]
        cmp     dword [info+DISK_TRANSPORT],DISK_TRANSPORT_ATA
        je      .transport
        lea     rcx,[sata]
        cmp     dword [info+DISK_TRANSPORT],DISK_TRANSPORT_AHCI
        jne     .changed
.transport:
        mov     edi,12
        mov     esi,85
        mov     edx,0x142537
        call    draw_text
        mov     esi,ATA_DIAG_POWER_MODE
        call    power
        mov     [power_mode],eax
        lea     rcx,[unknown]
        test    rax,rax
        js      .mode
        lea     rcx,[standby]
        cmp     eax,ATA_POWER_STANDBY
        je      .mode
        lea     rcx,[idle]
        cmp     eax,ATA_POWER_IDLE
        je      .mode
        lea     rcx,[active]
        cmp     eax,ATA_POWER_ACTIVE_OR_IDLE
        je      .mode
        lea     rcx,[unknown]
.mode:
        mov     edi,120
        mov     esi,85
        mov     edx,0x347636
        call    draw_text
        call    disk_details
        cmp     dword [pending],0
        jne     .confirm
        canvas_button 12,111,148,26,0xbbd5e6
        canvas_text 24,116,0x142537,standby_button
        canvas_button 172,111,148,26,0xbbd5e6
        canvas_text 184,116,0x142537,idle_button
        canvas_button 332,111,120,26,0xbbd5e6
        canvas_text 343,116,0x142537,refresh_button
        jmp     .footer
.confirm:
        canvas_button 12,111,148,26,0xbbd5e6
        canvas_text 24,116,0x142537,confirm
        canvas_button 172,111,148,26,0xbbd5e6
        canvas_text 184,116,0x142537,cancel
.footer:
        mov     rcx,[message]
        test    rcx,rcx
        jz      .keys
        mov     edi,12
        mov     esi,148
        mov     edx,0x142537
        call    draw_text
.keys:
        canvas_text 12,176,0x564242,keys
        call    present_canvas
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     esi,1000
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jz      .paint
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .paint
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        mov     edx,eax
        shr     edx,16
        movzx   eax,ax
        sub     eax,12
        cmp     edx,48
        jb      .next_battery
        cmp     edx,52
        jb      .wait
        cmp     edx,76
        jb      .select
        cmp     edx,217
        jb      .controls
        cmp     edx,243
        jae     .wait
        cmp     eax,172
        jb      .toggle
        jmp     .wait
.controls:
        sub     edx,111
        cmp     edx,26
        jae     .wait
        cmp     eax,148
        jb      .first
        sub     eax,160
        cmp     eax,148
        jb      .second
        sub     eax,160
        cmp     eax,120
        jb      .clear
        jmp     .wait
.select:
        cmp     eax,74*DISK_MAX_MEDIA
        jae     .wait
        xor     edx,edx
        mov     ecx,74
        div     ecx
        cmp     edx,68
        jae     .wait
        jmp     .choose
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      .escape
        cmp     dl,0x3f
        je      .clear
        cmp     dword [pending],0
        je      .normal
        cmp     dl,28
        je      .apply
        jmp     .wait
.next_battery:
        call    battery_next
        jmp     .paint
.normal:
        cmp     dl,0x3e
        je      .toggle
        cmp     dl,0x40
        je      .next_battery
        cmp     dl,0x3c
        je      .first
        cmp     dl,0x3d
        je      .second
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,DISK_MAX_MEDIA
        jae     .wait
.choose:
        bt      [available],eax
        jnc     .wait
        mov     [selected],eax
        jmp     .clear
.toggle:
        cmp     dword [pending],0
        jne     .wait
        cmp     dword [available],0
        je      .wait
        call    next_action
        jc      .second
.first:
        cmp     dword [pending],0
        jne     .apply
        mov     esi,ATA_DIAG_STANDBY
        lea     rcx,[ask_standby]
        jmp     .ask
.second:
        cmp     dword [pending],0
        jne     .clear
        mov     esi,ATA_DIAG_IDLE
        lea     rcx,[ask_idle]
.ask:
        cmp     dword [available],0
        je      .wait
        mov     [pending],esi
        mov     [message],rcx
        jmp     .paint
.apply:
        mov     esi,[pending]
        call    power
        lea     rcx,[failed]
        cmp     rax,-12
        je      .changed
        test    rax,rax
        js      .report
        mov     edx,[selected]
        cmp     dword [pending],ATA_DIAG_STANDBY
        jne     .idle_sent
        bts     [standby_sent],edx
        lea     rcx,[sent_standby]
        jmp     .report
.idle_sent:
        btr     [standby_sent],edx
        lea     rcx,[sent_idle]
.report:
        mov     [message],rcx
        jmp     .refresh
.changed:
        lea     rcx,[changed]
        jmp     .report
.escape:
        cmp     dword [pending],0
        jne     .clear
        xor     edi,edi
        xor     eax,eax
        syscall

; Original APM lets a single HDD control alternate standby and wake.
; Track successful commands independently per disk, never infer a reported
; power mode from them. Already sleeping media always offer Idle.
next_action:
        cmp     dword [power_mode],ATA_POWER_STANDBY
        jne     .last
        stc
        ret
.last:
        mov     eax,[selected]
        bt      [standby_sent],eax
        ret

disk_details:
        ; No IDENTIFY I/O here. Query the cached serial and 64-bit sector
        ; count so a user can distinguish drives without waking them.
        canvas_text 12,196,0x564242,serial_label
        canvas_text 72,196,0x142537,info+DISK_SERIAL
        mov     rax,qword [info+DISK_SECTORS]
        shr     rax,11
        lea     rdi,[capacity]
        call    format_decimal
        canvas_text 248,196,0x564242,mib_label
        canvas_text 288,196,0x142537,capacity
        cmp     dword [pending],0
        jne     .done
        canvas_button 12,217,172,26,0xbbd5e6
        call    next_action
        lea     rcx,[toggle_standby]
        lea     rdx,[toggle_idle]
        cmovc   rcx,rdx
        mov     edi,24
        mov     esi,222
        mov     edx,0x142537
        call    draw_text
        canvas_text 198,222,0x564242,toggle_label
.done:
        ret

; As in 32-bit APM, support both seconds and minutes. When the firmware
; discharge estimate truncates to zero minutes, calculate seconds using
; the unrounded charge/rate pair, with 64-bit intermediate arithmetic.
battery_life:
        cmp     dword [bat_record+BATTERY_MINUTES],0
        jne     .minutes
        mov     ecx,dword [bat_record+BATTERY_RATE]
        test    ecx,ecx
        jz      .minutes
        cmp     ecx,-1
        je      .minutes
        mov     eax,dword [bat_record+BATTERY_REMAINING]
        cmp     eax,-1
        je      .minutes
        imul    rax,3600
        xor     edx,edx
        div     rcx
        cmp     rax,60
        jae     .minutes
        lea     rdi,[seconds]
        call    format_decimal
        mov     dword [rdi-1],' sec'
        mov     byte [rdi+3],0
        canvas_text 260,28,0x347636,seconds
        ret
.minutes:
        canvas_text 260,28,0x347636,bat_time
        ret

disk_info:
        lea     rsi,[info]
        mov     edi,SYSTEM_DISK_INFO
        mov     eax,SYS_SYSTEM
        syscall
        ret
power:
        mov     edx,[selected]
        mov     r10,[generation]
        mov     edi,SYSTEM_ATA_DIAG
        mov     eax,SYS_SYSTEM
        syscall
        ret
title db 'Advanced Power Management'
.end:
source_label db 'power status:',0
system_line db 'System standby unavailable',0
bat_key db 'F6 Next',0
missing db 'No ATA hard disks found.',0
ide db 'PCI IDE',0
sata db 'SATA AHCI',0
active db 'Active or idle',0
idle db 'Idle',0
standby db 'Standby',0
unknown db 'Power mode unknown',0
standby_button db 'F2 Standby',0
idle_button db 'F3 Idle',0
refresh_button db 'F5 Refresh',0
confirm db 'Enter Confirm',0
cancel db 'Esc Cancel',0
keys db '0-5 Select disk   F5 Refresh   Esc Close',0
serial_label db 'Serial',0
mib_label db 'MiB',0
toggle_label db 'Next action for selected disk',0
toggle_standby db 'F4 Toggle: Standby',0
toggle_idle db 'F4 Toggle: Idle',0
ask_standby db 'Put the selected disk in standby?',0
ask_idle db 'Return the selected disk to idle?',0
sent_standby db 'Standby command completed.',0
sent_idle db 'Idle command completed.',0
failed db 'Power command failed or disk is read-only.',0
changed db 'Media changed. Select the disk again.',0
include '../common/canvas.inc'

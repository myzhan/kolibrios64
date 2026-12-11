; Native AMD temperature viewer.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/amd-thermal.inc'
include '../common/file-write.inc'
SYS_MUTATE = 11
if defined AMD_TEMP_TEST_LOG_INTERVAL
LOG_INTERVAL = AMD_TEMP_TEST_LOG_INTERVAL
else
LOG_INTERVAL = 60 * EVENT_TICKS_PER_SECOND
end if
LOG_POINTS = 4096
LOG_PATH_MAX = 127

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
record      rb AMD_THERMAL_SIZE
node        dd 1
expanded    db 1
node_label  rb 7
value       rb 20
ccd_label   rb 6
log_active  db 1
log_prompt  db 1
log_replace db 1
log_node    dd 1
log_count   dd 1
log_length  dd 1
log_start   dq 1
log_due     dq 1
log_status  dq 1
log_path    rb LOG_PATH_MAX+1
auto_path   rb LOG_PATH_MAX+1
log_points  rq LOG_POINTS       ; elapsed minutes and Tctl (two dwords)
log_bytes   rb 32*LOG_POINTS+64
end virtual

start:
        cld
        mov     rbx,rdi
        set_native_caption title
        mov     dword [node],0
        mov     byte [expanded],1
        mov     rsi,rbx
        call    log_arguments
.read:
        call    log_poll
        cmp     byte [log_prompt],0
        je      .sensor
        call    log_path_prompt
        jmp     .wait
.sensor:
        lea     rsi,[record]
        mov     edx,[node]
        mov     edi,SYSTEM_AMD_THERMAL
        mov     eax,SYS_SYSTEM
        syscall
        mov     r12,rax
        call    clear_canvas
        canvas_text 20, 16, COLOR_TITLE, title
        mov     dword [node_label],'Node'
        mov     eax,[node]
        shl     eax,8
        add     eax,0x3020
        mov     word [node_label+4],ax
        mov     byte [node_label+6],0
        canvas_text 20, 48, COLOR_MUTED, node_label
        canvas_text 20, 288, COLOR_MUTED, keys
        call    log_draw_status
        test    r12,r12
        jnz     .absent
        canvas_text 20, 80, COLOR_TEXT, tctl
        mov     eax,dword [record+AMD_THERMAL_TCTL]
        mov     edi,180
        mov     esi,80
        call    show_temperature
        cmp     byte [expanded],0
        je      .present
        call    render_details
        jmp     .present
.absent:
        canvas_text 20, 80, COLOR_TEXT, absent
.present:
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY
        mov     esi,200
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .read
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,0x80
        jnz     .wait
        cmp     byte [log_prompt],0
        je      .key
        call    log_path_key
        jmp     .read
.key:
        cmp     edx,1
        je      .exit
        cmp     edx,0xf
        je      .toggle
        cmp     edx,0x26               ; L
        je      .logging
        cmp     edx,0x1f               ; S
        je      .save
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,AMD_THERMAL_NODES
        jae     .wait
        mov     [node],eax
        jmp     .read
.toggle:
        xor     byte [expanded],1
        jmp     .read
.logging:
        call    log_toggle
        jmp     .read
.save:
        call    log_open_prompt
        jmp     .read
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

render_details:
        lea     r13,[details]
        mov     r14d,104
.row:
        mov     rcx,[r13]
        test    rcx,rcx
        jz      .ccds
        mov     edi,20
        mov     esi,r14d
        mov     edx,COLOR_TEXT
        call    draw_text
        mov     eax,dword [record+AMD_THERMAL_FLAGS]
        test    eax,[r13+12]
        je      .unavailable
        mov     ecx,[r13+8]
        lea     rdx,[record]
        mov     eax,[rdx+rcx]
        mov     edi,180
        mov     esi,r14d
        call    show_temperature
        jmp     .next
.unavailable:
        canvas_text 180, r14d, COLOR_MUTED, dash
.next:
        add     r13,16
        add     r14d,24
        jmp     .row
.ccds:
        mov     dword [ccd_label],'CCD '
        mov     byte [ccd_label+5],0
        xor     r13d,r13d
        mov     r14d,64
.ccd:
        cmp     r13d,AMD_THERMAL_CCD_COUNT
        je      .out
        lea     eax,[r13d+'1']
        mov     [ccd_label+4],al
        canvas_text 340, r14d, COLOR_TEXT, ccd_label
        bt      dword [record+AMD_THERMAL_CCD_MASK],r13d
        jnc     .ccd_absent
        lea     rdx,[record+AMD_THERMAL_CCD]
        mov     eax,[rdx+r13*4]
        mov     edi,420
        mov     esi,r14d
        call    show_temperature
        jmp     .next_ccd
.ccd_absent:
        canvas_text 420, r14d, COLOR_MUTED, dash
.next_ccd:
        inc     r13d
        add     r14d,24
        jmp     .ccd
.out:
        ret

; EAX = signed millidegrees. EDI/ESI = canvas position.
show_temperature:
        push    rdi
        push    rsi
        lea     rdi,[value]
        call    format_millidegrees
        mov     dword [rdi],' C'
        pop     rsi
        pop     rdi
        lea     rcx,[value]
        mov     edx,COLOR_TITLE
        jmp     draw_text

; Signed millidegrees to decimal Celsius. RDI returns at the NUL byte.
format_millidegrees:
        test    eax,eax
        jns     .divide
        mov     byte [rdi],'-'
        inc     rdi
        neg     eax
.divide:
        xor     edx,edx
        mov     ecx,1000
        div     ecx
        push    rdx
        call    format_decimal
        dec     rdi
        mov     byte [rdi],'.'
        pop     rax
        xor     edx,edx
        mov     ecx,100
        div     ecx
        add     al,'0'
        mov     [rdi+1],al
        mov     eax,edx
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        add     dl,'0'
        mov     [rdi+2],al
        mov     [rdi+3],dl
        add     rdi,4
        mov     byte [rdi],0
        ret

include 'log.inc'
include '../common/canvas.inc'

title db 'AMD Temperature'
.end:
        db 0
keys    db '0-7 Node   Tab Details   L Start/stop log   S Save   Esc Close',0
absent  db 'Temperature sensor unavailable.',0
dash    db '-',0
tctl    db 'Tctl',0
tdie    db 'Tdie',0
tmax    db 'Tmax',0
tcrit   db 'Tcrit',0
thyst   db 'Tcrit hysteresis',0
details:
        dq tdie
        dd AMD_THERMAL_TDIE,AMD_THERMAL_HAVE_DIE
        dq tmax
        dd AMD_THERMAL_MAX,AMD_THERMAL_HAVE_MAX
        dq tcrit
        dd AMD_THERMAL_CRIT,AMD_THERMAL_HAVE_CRIT
        dq thyst
        dd AMD_THERMAL_HYST,AMD_THERMAL_HAVE_CRIT
        dq 0

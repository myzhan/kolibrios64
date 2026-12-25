; python3 tools/cmm64.py user/sysmon/sysmon.cmm --emit asm -o user/sysmon/core.inc
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
TEXT_DYNAMIC_STRIDE = 1
TEXT_FRAME_POINTER = 1
FRAME_POINTER = 1
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/disk.inc'
include '../common/shared-memory.inc'
include '../common/decimal.inc'

virtual at 0x100600000
frame rq 1
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual


start:
        cld
        and     rsp,-16
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        call    cmm_entry
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

; Read the snapshot and return the additional registers in a C record.
monitor_snapshot:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_PROCESS_RUNTIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        mov     [r10+8],r8
        mov     [r10+16],r9
        push    rax
        mov     edi,SYSTEM_IDLE_CYCLES
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jns     .sample
        xor     r8d,r8d
        xor     r9d,r9d
.sample:
        mov     [r10+24],r8
        mov     [r10+32],r9
        pop     rax
        ret

; Sysmon only consumes the shared 18x18 work-area icons.
cmm_icon_region:
        push    rsi
        mov     rsi,'ICONS18W'
        xor     edx,edx
        xor     r10d,r10d
        mov     edi,PROCESS_REGION_OPEN
        mov     eax,10
        syscall
        pop     rsi
        test    rax,rax
        js      .missing
        cmp     rdx,rsi
        jae     .done
.missing:
        xor     eax,eax
.done:
        ret

monitor_volume:
        mov     r10,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        ret

monitor_memory:
        mov     r10,rdi
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        ret

monitor_wheel:
        mov     r10,rdi
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],edx
        ret

monitor_pointer:
        mov     r10,rdi
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     [r10],eax
        mov     eax,edx
        and     eax,POLL_PRESS or POLL_RIGHT_PRESS or POLL_MIDDLE_PRESS
        shr     eax,8
        ret

; Inclusive work area boundaries, packed left:right and top:bottom.
monitor_workarea:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SCREEN_WORKAREA
        syscall
        shl     rdx,32
        or      rax,rdx
        ret

; Ignore a scaled surface when storing the normal position.
monitor_origin:
        mov     r10,rdi
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rdx,r10
        mov     rcx,-1
        cmovne  rax,rcx
        ret

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret

include '../common/native-calls.inc'
cmm_call = native_call
cmm_ticks = clock_ticks
include '../common/text.inc'
font = video_font
include 'core.inc'

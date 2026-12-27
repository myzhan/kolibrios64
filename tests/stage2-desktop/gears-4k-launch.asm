; Replace Run on the private test disk. Require a native logical desktop
; before launching the GCC program from its distribution path.
use64
include '../../user/common/console.inc'
include '../../user/common/process.inc'
include '../../user/common/system.inc'
include '../../user/common/display-mode.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
start:
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,DISPLAY_LOGICAL_SET
        mov     edx,3840 or (2160 shl 16)
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        lea     rsi,[program]
        xor     edx,edx
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
program db '0:/KOLIBRIOS/3D/GEARS',0

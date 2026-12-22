; python3 tools/cmm64.py user/taskbar/taskbar.cmm --emit asm -o user/taskbar/core.inc
include '../common/cmm64.inc'

; WINDOW_GET_ACTIVE returns the foreground PID in the second result.
active_pid:
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_GET_ACTIVE
        xor     edx,edx
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .failed
        mov     rax,rdx
        ret
.failed:
        xor     eax,eax
        ret

include 'core.inc'

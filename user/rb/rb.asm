; Native desktop popup, programs/other/outdated/rb/rb.asm.
; python3 -B tools/cmm64.py user/rb/rb.cmm --emit asm -o user/rb/core.inc
include '../common/cmm64.inc'
rb_pointer:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SCREEN_POINTER
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
include 'core.inc'

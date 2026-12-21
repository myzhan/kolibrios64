; Startup and SysV wrappers for tools/cmm64.py.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,cmm_start-APP_BASE
        dq 1
include 'system.inc'
include 'screen.inc'
virtual at 0x100600000
frame rd 480000
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual

cmm_start:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
cmm_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
cmm_read_input:
        mov     eax,edi
        mov     edi,0x434c4e54
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
cmm_ticks:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_UPTIME
        syscall
        mov     rax,rdx
        ret
cmm_present:
        mov     eax,1
        lea     rdi,[frame]
        mov     esi,192
        mov     edx,224
        mov     r10d,[frame_w]
        mov     r8d,[frame_h]
        syscall
        ret
cmm_text:
TEXT_DYNAMIC_STRIDE = 1
include 'text.inc'

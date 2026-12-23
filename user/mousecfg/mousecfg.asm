; Generate with python3 tools/cmm64.py user/mousecfg/mousecfg.cmm --emit asm -o user/mousecfg/core.inc
WINDOW_CLIENT_WIDTH=450
WINDOW_CLIENT_HEIGHT=365
DEMO_X=430
DEMO_Y=150
include '../common/rgb-demo.inc'
include '../common/pointer-config.inc'
include '../common/thread-info.inc'
CMM_DATA = RGB_DATA_END

main:
        set_native_caption caption
        and     rsp,-16
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        call    cmm_entry
        jmp     quit

caption db 'Mouse testing and configuration'
.end:
frame_w dd CLIENT_W
frame_h dd CLIENT_H

; SysV bindings for calls with secondary results in RDX.
wait_input:
        push    rsi
        mov     rsi,rdi
        mov     edi,EVENT_MASK or EVENT_AUX_POINTER or EVENT_SCROLL or EVENT_HSCROLL
        mov     eax,SYS_WAIT_EVENT
        syscall
        pop     r8
        mov     [r8],rdx
        ret
read_scroll:
        test    edi,EVENT_SCROLL
        mov     edi,SYSTEM_POINTER_SCROLL
        jnz     .read
        mov     edi,SYSTEM_POINTER_HSCROLL
.read:
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret
read_scan:
        mov     eax,SYS_READ_KEY
        syscall
        movzx   eax,dl
        ret
poll_client:
        push    rdi
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        pop     r8
        mov     [r8],edx
        ret
pointer_owner:
        mov     esi,edi
        mov     rdx,-1
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     eax,SYS_SYSTEM
        syscall
        ret

; MouseMul and Mad Mouse withdraw the window after claiming the service.
; A minimized application with a matching name is not a resident helper.
hidden_helper:
        sub     rsp,THREAD_INFO_SIZE
        mov     r10,rsp
        mov     rdx,-1
        mov     rsi,rdi
        mov     edi,SYSTEM_THREAD_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .no
        cmp     dword [rsp+THREAD_INFO_WINDOW],THREAD_WINDOW_NONE
        jne     .no
        ; Both stock services park their only thread in WaitEvent(0,-1).
        cmp     dword [rsp+THREAD_INFO_STATE],THREAD_STATE_EVENT
        jne     .no
        cmp     dword [rsp+THREAD_INFO_EVENTS],0
        sete    al
        jmp     .out
.no:
        xor     eax,eax
.out:
        add     rsp,THREAD_INFO_SIZE
        ret

request_close:
        mov     rsi,rdi
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
        ret

pointer_setting:
        mov     rdx,rsi
        mov     esi,edi
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     eax,SYS_SYSTEM
        syscall
        ret
write_ini:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        xor     edi,edi
        mov     eax,11                  ; MUT_WRITE
        syscall
        ret

include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/mouse-ini.inc'
include 'core.inc'

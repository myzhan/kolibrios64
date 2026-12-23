; SPDX-License-Identifier: NOASSERTION
; 3D TEXTURED ENGINE, Pavlushin Evgeni, 2004-05.
WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 600
DEMO_X = 0
DEMO_Y = 0
include '../common/rgb-demo.inc'

main:
        and     rsp,-16
        set_native_caption caption
        call    engine
        xor     edi,edi
        jmp     quit

etx_ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rax,rdx
        ret
etx_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        cmp     eax,SYS_READ_KEY
        jne     .ordinary
        syscall
        mov     eax,edx
        ret
.ordinary:
        syscall
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
caption db '3D TEXTURED ENGINE'
.end:
align 16
scene_data file 'scene.idx'
include 'core.inc'

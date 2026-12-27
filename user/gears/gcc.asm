; K64APP01 entry and SysV bridge for the C port of the Mesa gears demo.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

start:
        cld
        fninit
        and     rsp, -16
        call    gears_main
        mov     edi, eax
        xor     eax, eax
        syscall
        ud2

; Result in RAX:RDX, including timestamps and raw scan codes.
native_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        mov     r8, r9
        syscall
        ret

native_sincos:
        sub     rsp, 8
        movss   [rsp], xmm0
        fld     dword [rsp]
        fsincos
        fstp    dword [rdi]
        fstp    dword [rsi]
        add     rsp, 8
        ret

clear_words:
        mov     ecx, esi
        xor     eax, eax
        rep stosd
        ret

draw_mesh:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12, rdi
        mov     r13, rsi
        call    raster.draw_gear
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

GCC_GEARS = 1
MESH_BANDS = 1
RGB_DATA_END = 0x100600000
VIEW_W = 400
VIEW_H = 400
include 'layout.inc'
window_depth = depth_buffer
font6 = raster.font6
mesh = raster.mesh
palette = raster.palette
include 'gcc.inc'

; The shared rasterizer takes the base of each buffer with LEA. These
; two preserved registers let it target any dynamically allocated surface.
namespace raster
define frame r12
define depth_buffer r13
include 'render.inc'
end namespace

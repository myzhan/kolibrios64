; K64LIB02 native TinyGL. Adapted from Fabrice Bellard's TinyGL, see LICENCE.
use64
; Force RIP-relative references even for small image offsets. All metadata
; and pointer initializers store RVAs. Only the loader assigns the real VA.
MODULE_ORIGIN = 0x100000000
org MODULE_ORIGIN
include '../common/library.inc'
include 'exports.inc'
exit:
        xor     eax,eax
        syscall
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
tgl_sqrt:
        sqrtsd  xmm0,xmm0
        ret
tgl_fabs:
        movq    rax,xmm0
        btr     rax,63
        movq    xmm0,rax
        ret
tgl_sin:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fsin
        jmp     return_double
tgl_cos:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fcos
        jmp     return_double
tgl_tan:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fptan
        fstp    st0
        jmp     return_double
tgl_floor:
        sub     rsp,16
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fnstcw  [rsp+8]
        mov     ax,[rsp+8]
        and     ax,0xf3ff
        or      ax,0x400
        mov     [rsp+10],ax
        fldcw   [rsp+10]
        frndint
        fldcw   [rsp+8]
        add     rsp,8
return_double:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,8
        ret
; Only nonnegative specular coefficients are passed by TinyGL.
tgl_powf:
        xorps   xmm2,xmm2
        ucomiss xmm1,xmm2
        je      .one
        ucomiss xmm0,xmm2
        je      .zero
        sub     rsp,8
        movss   [rsp],xmm0
        movss   [rsp+4],xmm1
        fld     dword [rsp+4]
        fld     dword [rsp]
        fyl2x
        fld     st0
        frndint
        fxch    st1
        fsub    st0,st1
        f2xm1
        fld1
        faddp   st1,st0
        fscale
        fstp    st1
        fstp    dword [rsp]
        movss   xmm0,[rsp]
        add     rsp,8
.zero:  ret
.one:   mov     eax,0x3f800000
        movd    xmm0,eax
        ret
include 'tinygl.inc'
assert module_end-MODULE_ORIGIN <= LIBRARY_MAX_BYTES

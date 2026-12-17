; Native x86-64 implementation of develop/libraries/vector/vectors.asm.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V3_MAGIC
        dd image_end-base,14,image_end-base,image_end-base+4096,0,code_start-base
        dd 0,0
        dd vect_buf_create-base,vect_buf_create_name-base
        dd vect_buf_set_active-base,vect_buf_set_active_name-base
        dd vect_buf_clear-base,vect_buf_clear_name-base
        dd vect_buf_draw-base,vect_buf_draw_name-base
        dd vect_buf_delete-base,vect_buf_delete_name-base
        dd vect_line-base,vect_line_name-base
        dd vect_c_bezier-base,vect_c_bezier_name-base
        dd vect_conv_cont-base,vect_conv_cont_name-base
        dd vect_draw_cont-base,vect_draw_cont_name-base
        dd vect_opred2i-base,vect_opred2i_name-base
        dd vect_line_len4i-base,vect_line_len4i_name-base
        dd vect_draw_text-base,vect_draw_text_name-base
        dd vect_o_len-base,vect_o_len_name-base
        dd vect_o_ang-base,vect_o_ang_name-base
vect_buf_create_name db 'vect_buf_create',0
vect_buf_set_active_name db 'vect_buf_set_active',0
vect_buf_clear_name db 'vect_buf_clear',0
vect_buf_draw_name db 'vect_buf_draw',0
vect_buf_delete_name db 'vect_buf_delete',0
vect_line_name db 'vect_line',0
vect_c_bezier_name db 'vect_c_bezier',0
vect_conv_cont_name db 'vect_conv_cont',0
vect_draw_cont_name db 'vect_draw_cont',0
vect_opred2i_name db 'vect_opred2i',0
vect_line_len4i_name db 'vect_line_len4i',0
vect_draw_text_name db 'vect_draw_text',0
vect_o_len_name db 'vect_o_len',0
vect_o_ang_name db 'vect_o_ang',0
code_start:
include '../inputbox/native.inc'
include '../common/screen.inc'
show_buffer:
        mov r10d,edx
        mov edx,esi
        mov rsi,rdi
        mov edi,SYSTEM_PUT_IMAGE
        mov eax,SYS_SYSTEM
        mov r9d,24
        syscall
        ret
; vectors.asm opred2i and acos, retaining single-precision polar data.
; Avoid FINIT in a callable library and balance the x87 stack on each path.
vect_opred2i:
        push rdi
        fild word [rsp]
        fmul st0,st0
        fild word [rsp+2]
        fmul st0,st0
        faddp st1,st0
        fsqrt
        fstp dword [vect_o_len]
        cmp dword [vect_o_len],0
        jne .angle
        mov dword [vect_o_ang],0
        jmp .done
.angle:
        fild word [rsp]
        fdiv dword [vect_o_len]
        fld1
        fadd st0,st1
        fld1
        fsub st0,st2
        fmulp st1,st0
        fsqrt
        fxch st1
        fpatan
        cmp word [rsp+2],0
        jge .store
        fldpi
        fadd st0,st0
        fsubrp st1,st0
.store:
        fstp dword [vect_o_ang]
.done:
        pop rdi
        ret
vect_line_len4i:
        push rsi
        push rdi
        fild word [rsp]
        fisub word [rsp+8]
        fmul st0,st0
        fild word [rsp+2]
        fisub word [rsp+10]
        fmul st0,st0
        faddp st1,st0
        fsqrt
        fstp dword [vect_o_len]
        movss xmm0,[vect_o_len]
        add rsp,16
        ret
; RDI Transform, RSI (angle, length) float pair, result packed X:Y.
project_point:
        push rax
        fld dword [rsi]
        fadd dword [rdi+8]
        fsincos
        fmul dword [rsi+4]
        fmul dword [rdi+12]
        fadd dword [rdi]
        fistp word [rsp+2]
        fmul dword [rsi+4]
        fmul dword [rdi+12]
        fadd dword [rdi+4]
        fistp word [rsp]
        pop rax
        ret
direction:
        fld dword [rdi+8]
        fsincos
        fstp dword [rsi]
        fstp dword [rsi+4]
        ret
rounded:
        cvtss2si eax,xmm0
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES

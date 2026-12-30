; Stateless K64LIB02. The C code owns all image and codec operations.
use64
include '../../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,(exports_end-exports)/8
        dd image_end-base,image_end-base,0,entry-base
exports:
iterate name, is_img,count,decode,encode,draw,create,destroy,to_rgb2,flip,rotate,convert,scale,crop,get_scaled_size
        dd bridge_#name-base, label_#name-base
end iterate
exports_end:
iterate name, is_img,count,decode,encode,draw,create,destroy,to_rgb2,flip,rotate,convert,scale,crop,get_scaled_size
        label_#name db 'img_',`name,0
end iterate
align 16
entry:
; Same SysV to K64 syscall bridge as the KTCC application startup.
k64_call:
        mov r10,r8
        xor r8d,r8d
        xor r9d,r9d
        jmp invoke
k64_call6:
        mov r10,r8
        mov r8,r9
        mov r9,[rsp+8]
invoke:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        syscall
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov rcx,rdx
        mov eax,esi
        rep stosb
        mov rax,r8
        ret
include 'core.inc'
; K64LIB02 requires a page-aligned end of RX even without a writable tail.
times ((-($-base)) and 4095) db 0
image_end:
assert image_end - base <= LIBRARY_MAX_BYTES

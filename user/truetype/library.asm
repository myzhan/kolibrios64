; Native KolibriOS truetype.obj exports, plus a release function for pictures.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,10,image_end-base,image_end-base,0,code_start-base
        dd START-base,start_name-base
        dd version-base,major_name-base
        dd version_min-base,minor_name-base
        dd truetype-base,picture_name-base
        dd get_length-base,length_name-base
        dd get_width-base,width_name-base
        dd text_out-base,text_name-base
        dd text_out_mem-base,mem_name-base
        dd init_font-base,init_name-base
        dd free_picture-base,free_name-base
start_name db 'START',0
major_name db 'version',0
minor_name db 'version_min',0
picture_name db 'truetype',0
length_name db 'get_length',0
width_name db 'get_width',0
text_name db 'text_out',0
mem_name db 'text_out_mem',0
init_name db 'init_font',0
free_name db 'free_picture',0
align 16
code_start:
native_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        syscall
        ret
sqrtf:
        sqrtss xmm0,xmm0
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
include 'library.inc'
db 'stb_truetype 1.02, Sean Barrett / RAD Game Tools (public domain)',0
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

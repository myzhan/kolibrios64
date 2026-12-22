; python3 tools/cmm64.py user/the_bus/the_bus.cmm --emit asm -o user/the_bus/core.inc
include '../common/cmm64.inc'
include '../common/notify.inc'
include '../common/image-record.inc'
include '../common/kolibri-random.inc'
include 'core.inc'

PNG_MEMORY_SOURCE = 1
INFLATE_ZLIB = 1
MAX_DIMENSION = 615
; Fixed 516x382 client. Keep only the current background in the canvas arena.
virtual at frame+516*382*4
background rd 516*384
sprites rd 78*615
seed rd 1
source_ptr rq 1
record rb IMAGE_RECORD_BYTES
scanline rb MAX_DIMENSION*8+1
cache_y rd 1
png_storage
inflate_storage
assert $ <= 0x1007ef000
end virtual

random_below_n:
        mov     ecx,edi
        jmp     random_below

copy_background:
        lea     rdi,[frame]
        lea     rsi,[background]
        mov     ecx,516*382/2
        rep movsq
        ret

show_notice:
        lea     rsi,[controls]
        lea     rax,[about]
        cmp     edi,2
        cmove   rsi,rax
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
        ret

controls dd .end-.text,1,NOTICE_TITLE,0,0
.text db 'The Bus',10,'Control keys:',10,'Left, Right, Space',10,'Press P key for pause'
.end:
about dd .end-.text,1,NOTICE_TITLE,0,0
.text db 'The Bus',10,'Version v1.01',10,'Author: Leency',10,'Menu image from Freepik.com'
.end:

; Each entry supplies the embedded PNG range and its exact output dimensions.
pictures:
        dq menu_png,road_png-menu_png,background
        dd 516,382
        dq road_png,objects_png-road_png,background
        dd 516,384
        dq objects_png,pictures_end-objects_png,sprites
        dd 78,615
menu_png file 'menu.png'
road_png file 'road.png'
objects_png file 'objects.png'
pictures_end:

load_picture:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        lea     rbx,[pictures]
        shl     edi,5
        add     rbx,rdi
        lea     rbp,[record]
        mov     rax,[rbx]
        mov     [source_ptr],rax
        mov     rax,[rbx+8]
        mov     [rbp+image_size],rax
        mov     dword [rbp+image_fd],-2
        mov     dword [rbp+image_png_matte],0x6D879B
        call    png_reset
        test    eax,eax
        jnz     .bad
        mov     eax,[rbx+24]
        cmp     [rbp+image_width],eax
        jne     .bad
        mov     eax,[rbx+28]
        cmp     [rbp+image_height],eax
        jne     .bad
        mov     rdi,[rbx+16]
        mov     esi,1
        call    png_decode_raster
        test    eax,eax
        jnz     .bad
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
.bad:
        mov     edi,1
        xor     eax,eax
        syscall
        ud2

seek_image:
        mov     rax,rsi
        ret
png_read_input:
        mov     rdi,rsi
        mov     rsi,[source_ptr]
        add     rsi,[png_file_end]
        mov     rcx,rdx
        mov     rax,rdx
        rep movsb
        ret

include '../kiv/png.inc'
include '../common/inflate.inc'

use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include 'imports.inc'
entry:
        cld
        and rsp,-16
        call examples_main
        mov edi,eax
        xor eax,eax
        syscall
include '../inputbox/native.inc'
read_key:
        mov eax,2
        syscall
        mov eax,edx
        ret
pointer:
        mov edi,0x434c4e54
        mov eax,3
        syscall
        mov eax,eax
        shl rdx,32
        or rax,rdx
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
example_bss = 0x100600000
include 'examples.inc'
photo:
        file 'foto.jpg'
photo_end:
mask_png:
        file 'img0.png'
mask_end:
picture:
        file 'img1.png'
picture_end:
fontbmp:
        file 'font8x9.bmp'
sample_text:
        include 'text.inc'
align 8
vaz2106:
        file '../voxel/models/vaz2106.vox'
assert $-vaz2106=26744

; x86-64 port of programs/develop/libraries/exif/exif.asm
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,6,image_end-base,image_end-base,0,code_start-base
        dd exif_get_app1-base,app1_name-base
        dd exif_get_app2-base,app2_name-base
        dd exif_get_tag-base,tag_name-base
        dd exif_get_tag_id-base,tag_id_name-base
        dd exif_get_child-base,child_name-base
        dd exif_get_thumbnail-base,thumbnail_name-base
app1_name db 'exif_get_app1',0
app2_name db 'exif_get_app2',0
tag_name db 'exif_get_tag',0
tag_id_name db 'exif_get_tag_id',0
child_name db 'exif_get_child',0
thumbnail_name db 'exif_get_thumbnail',0
align 16
code_start:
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
tags file 'tags.raw'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

; K64LIB02 exports retain the order of KolibriOS's dr_flac.obj.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,7,image_end-base,image_end-base+4096,0,code_start-base
        dd lib_init-base,init_name-base
        dd version-base,version_name-base
        dd flac_close-base,close_name-base
        dd flac_open-base,open_name-base
        dd flac_open_relaxed-base,relaxed_name-base
        dd flac_read-base,read_name-base
        dd flac_seek-base,seek_name-base
init_name db 'lib_init',0
version_name db 'version',0
close_name db 'close',0
open_name db 'open',0
relaxed_name db 'open_relaxed',0
read_name db 'read_pcm_frames_s16',0
seek_name db 'seek_to_pcm_frame',0

code_start:
align 4
version dd 0x00010001
lib_init:
        mov     eax,1
        ret
include '../inputbox/native.inc'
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
memcmp:
        xor     eax,eax
        mov     rcx,rdx
        repe cmpsb
        je      .done
        movzx   eax,byte [rdi-1]
        movzx   edx,byte [rsi-1]
        sub     eax,edx
.done:
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES

; Native wword, based on programs/develop/libraries/wword/wword.asm
; by Aleksandr Bogomaz (Albom), based on doc2txt by Ivan Roshchin.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,3,image_end-base,image_end-base,0,code_start-base
        dd version-base,version_name-base
        dd convert-base,convert_name-base
        dd convert_ex-base,ex_name-base
version_name db 'version',0
convert_name db 'convert',0
ex_name db 'convert_ex',0
code_start:
version:
        mov     eax,10
        ret
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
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
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

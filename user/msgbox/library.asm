; Native x86-64 port of programs/develop/libraries/msgbox/msgbox.asm
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,4,image_end-base,image_end-base+4096,0,code_start-base
        dd mb_create-base,create_name-base
        dd mb_reinit-base,reinit_name-base
        dd mb_setfunctions-base,callbacks_name-base
        dd mb_create_with_callbacks-base,combined_name-base
combined_name db 'mb_create_with_callbacks',0
create_name db 'mb_create',0
reinit_name db 'mb_reinit',0
callbacks_name db 'mb_setfunctions',0
code_start:
include '../inputbox/native.inc'
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES

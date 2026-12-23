use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V3_MAGIC
        dd image_end-base,(exports_end-exports)/8,image_end-base,memory_end-base,0,metadata_end-base
        dd 1,2
exports:
        dd mpg123_init-base,name_init-base
        dd mpg123_exit-base,name_exit-base
        dd mpg123_new-base,name_new-base
        dd mpg123_delete-base,name_delete-base
        dd mpg123_open_feed-base,name_open_feed-base
        dd mpg123_feed-base,name_feed-base
        dd mpg123_decode_frame-base,name_decode_frame-base
        dd mpg123_decode-base,name_decode-base
        dd mpg123_read-base,name_read-base
        dd mpg123_getformat-base,name_getformat-base
        dd mpg123_close-base,name_close-base
        dd mpg123_strerror-base,name_strerror-base
        dd mpg123_plain_strerror-base,name_plain_strerror-base
        dd mpg123_errcode-base,name_errcode-base
        dd mpg123_safe_buffer-base,name_safe_buffer-base
        dd mpg123_outblock-base,name_outblock-base
        dd mpg123_open-base,name_open-base
        dd mpg123_tell-base,name_tell-base
        dd mpg123_seek-base,name_seek-base
        dd mpg123_length-base,name_length-base
exports_end:
        dd dependency-base
        dd init_slot-base,0,init_symbol-base
        dd decode_slot-base,0,decode_symbol-base
dependency db '/LIB/MINIMP3.K64',0
init_symbol db 'init',0
decode_symbol db 'decode',0
name_init db 'mpg123_init',0
name_exit db 'mpg123_exit',0
name_new db 'mpg123_new',0
name_delete db 'mpg123_delete',0
name_open_feed db 'mpg123_open_feed',0
name_feed db 'mpg123_feed',0
name_decode_frame db 'mpg123_decode_frame',0
name_decode db 'mpg123_decode',0
name_read db 'mpg123_read',0
name_getformat db 'mpg123_getformat',0
name_close db 'mpg123_close',0
name_strerror db 'mpg123_strerror',0
name_plain_strerror db 'mpg123_plain_strerror',0
name_errcode db 'mpg123_errcode',0
name_safe_buffer db 'mpg123_safe_buffer',0
name_outblock db 'mpg123_outblock',0
name_open db 'mpg123_open',0
name_tell db 'mpg123_tell',0
name_seek db 'mpg123_seek',0
name_length db 'mpg123_length',0
metadata_end:
        align 8
init_slot dq 0
decode_slot dq 0
mp3dec_init:
        jmp qword [init_slot]
mp3dec_decode_frame:
        jmp qword [decode_slot]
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
include '../inputbox/native.inc'
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert memory_end-base <= LIBRARY_MAX_BYTES

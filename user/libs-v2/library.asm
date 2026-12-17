; K64LIB03 dependencies are resolved before the registry is published.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V3_MAGIC
        dd image_end-base,3,image_end-base,image_end-base+4096,0,code_start-base
        dd 1,3
        dd load_module-base,load_name-base
        dd get-base,get_name-base
        dd close_all-base,close_name-base
        dd array_path-base
        dd get_slot-base,0,array_get-base
        dd set_slot-base,0,array_set-base
        dd free_slot-base,0,array_release-base
load_name db 'library.load',0
get_name db 'library.get',0
close_name db 'library.close_all',0
array_path db '/LIB/ARRAY.K64',0
array_get db 'array.key_string_get',0
array_set db 'array.key_string_set',0
array_release db 'array.array_free',0
code_start:
align 8
get_slot dq 0
set_slot dq 0
free_slot dq 0
key_string_get:
        jmp qword [get_slot]
key_string_set:
        jmp qword [set_slot]
array_free:
        jmp qword [free_slot]
include '../inputbox/native.inc'
export_name:
        mov r10,rdx
        mov rdx,rsi
        mov rsi,rdi
        mov edi,PROCESS_LIBRARY_EXPORT_NAME
        mov r8d,LIBRARY_NAME_BYTES
        mov eax,10
        syscall
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES

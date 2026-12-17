; Original Libs v2 ARRAY export order and names, native SysV ABI.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,12,image_end-base,image_end-base,0,code_start-base
        dd buffer_size-base,buffer_name-base
        dd hash_string-base,hash_string_name-base
        dd hash_binary-base,hash_binary_name-base
        dd hash_integer-base,hash_integer_name-base
        dd key_string_set-base,key_string_set_name-base
        dd key_binary_set-base,key_binary_set_name-base
        dd key_integer_set-base,key_integer_set_name-base
        dd key_string_get-base,key_string_get_name-base
        dd key_binary_get-base,key_binary_get_name-base
        dd key_integer_get-base,key_integer_get_name-base
        dd array_count-base,array_count_name-base
        dd array_free-base,array_free_name-base
buffer_name db 'array.buffer',0
hash_string_name db 'array.hash_string',0
hash_binary_name db 'array.hash_binary',0
hash_integer_name db 'array.hash_integer',0
key_string_set_name db 'array.key_string_set',0
key_binary_set_name db 'array.key_binary_set',0
key_integer_set_name db 'array.key_integer_set',0
key_string_get_name db 'array.key_string_get',0
key_binary_get_name db 'array.key_binary_get',0
key_integer_get_name db 'array.key_integer_get',0
array_count_name db 'array.array_count',0
array_free_name db 'array.array_free',0
code_start:
align 4
buffer_size dd 255
include '../inputbox/native.inc'
include 'array.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

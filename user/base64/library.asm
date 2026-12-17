; Native K64LIB02 version of programs/develop/libraries/base64, Albom 2010.
use64
include '../common/library.inc'
; Force PIC addressing for the alphabet. The loader chooses the actual base.
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,2,image_end-base,image_end-base,0,code_start-base
        dd base64_encode-base,encode_name-base
        dd base64_decode-base,decode_name-base
encode_name db 'base64_encode',0
decode_name db 'base64_decode',0
code_start:
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

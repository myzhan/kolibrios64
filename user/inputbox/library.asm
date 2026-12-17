; Native 64-bit InputBox dialog.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,1,image_end-base,image_end-base+4096,0,code_start-base
        dd InputBox-base,input_name-base
input_name db 'InputBox',0
code_start:
include 'native.inc'
include '../common/clipboard.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/text-input.inc'
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES

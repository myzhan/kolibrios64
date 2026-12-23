use64
include '../common/library.inc'
base = 0x100400000
org base
include 'exports.inc'
include '../inputbox/native.inc'
client_size:
        mov     eax,13
        mov     edi,40
        syscall
        test    rax,rax
        js      .bad
        mov     eax,edx
        ret
.bad:   xor     eax,eax
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+8192 <= LIBRARY_MAX_BYTES

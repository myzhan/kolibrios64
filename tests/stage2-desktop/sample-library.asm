use64
org 0
include '../../user/common/library.inc'

        dq LIBRARY_MAGIC
        dd image_end, 2
        dd echo_value, read_constant

echo_value:
        lea     eax, [rdi + 37]
        ret

        times 4096 - $ db 0
read_constant:
        mov     eax, [rip + constant - .return]
.return:
        ret
constant dd 0x64001234
image_end:

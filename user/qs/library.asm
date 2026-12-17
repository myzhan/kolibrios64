; Port of programs/develop/libraries/qs (Albom). Preserve EXPORTS order.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,8,image_end-base,image_end-base,0,code_start-base
irp fn,qsi,qss,qsc,qsui,qsus,qsuc,qsf,qsd
        dd fn-base,fn#_name-base
end irp
irp fn,qsi,qss,qsc,qsui,qsus,qsuc,qsf,qsd
        fn#_name db `fn,0
end irp
code_start:
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

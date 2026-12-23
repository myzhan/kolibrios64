use64
include '../common/library.inc'
base=0x100400000
org base
dq LIBRARY_V2_MAGIC
dd image_end-base,20,image_end-base,image_end-base,0,code_start-base
dd crc32_init-base,n0-base
dd crc32_update-base,n1-base
dd crc32_finish-base,n2-base
dd crc32_oneshot-base,n3-base
dd md5_init-base,n4-base
dd md5_update-base,n5-base
dd md5_finish-base,n6-base
dd md5_oneshot-base,n7-base
dd sha256_init-base,n8-base
dd sha256_update-base,n9-base
dd sha256_finish-base,n10-base
dd sha256_oneshot-base,n11-base
dd sha2_256_init-base,n12-base
dd sha2_256_update-base,n13-base
dd sha2_256_finish-base,n14-base
dd sha2_256_oneshot-base,n15-base
dd sha2_224_init-base,n16-base
dd sha2_224_update-base,n17-base
dd sha2_224_finish-base,n18-base
dd sha2_224_oneshot-base,n19-base
n0 db 'crc32_init',0
n1 db 'crc32_update',0
n2 db 'crc32_finish',0
n3 db 'crc32_oneshot',0
n4 db 'md5_init',0
n5 db 'md5_update',0
n6 db 'md5_finish',0
n7 db 'md5_oneshot',0
n8 db 'sha256_init',0
n9 db 'sha256_update',0
n10 db 'sha256_finish',0
n11 db 'sha256_oneshot',0
n12 db 'sha2_256_init',0
n13 db 'sha2_256_update',0
n14 db 'sha2_256_finish',0
n15 db 'sha2_256_oneshot',0
n16 db 'sha2_224_init',0
n17 db 'sha2_224_update',0
n18 db 'sha2_224_finish',0
n19 db 'sha2_224_oneshot',0
code_start:
include 'library.inc'
times ((-$+base) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

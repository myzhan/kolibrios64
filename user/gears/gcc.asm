; /KOLIBRIOS/3D/GEARS. KTCC compiles upstream/main.c, upstream/fps.c
; and k64/kosgl.c using gears.rsp. The other gears.asm is the asm_fork.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'

gears_image:
        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER, program.start-gears_image
        dq PROCESS_IMAGE_LONG_ARGUMENTS or PROCESS_IMAGE_IMPORTS
        dd 1, gears_import_count, gears_names_end-gears_image, 0
        assert $-gears_image = PROCESS_IMAGE_IMPORT_HEADER
KTCC_GUI_CLIENT = 1
include 'gcc.inc'
assert $-program = kt_source+kt_count

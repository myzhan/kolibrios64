; Native PROC_LIB. Original opendial.mac and colrdial.mac by Marat
; Zakiyanov (Mario79), 2009-2013. See LICENSE for redistribution terms.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,10,image_end-base,image_end-base,0,code_start-base
        dd lib_init-base,init_name-base
        dd version-base,version_name-base
        dd OpenDialog_init-base,open_init_name-base
        dd OpenDialog_start-base,open_name-base
        dd OpenDialog_set_file_name-base,file_name-base
        dd OpenDialog_set_file_ext-base,ext_name-base
        dd OpenDialog_version-base,open_version_name-base
        dd ColorDialog_init-base,color_init_name-base
        dd ColorDialog_start-base,color_name-base
        dd ColorDialog_version-base,color_version_name-base
init_name db 'lib_init',0
version_name db 'version',0
open_init_name db 'OpenDialog_init',0
open_name db 'OpenDialog_start',0
file_name db 'OpenDialog_set_file_name',0
ext_name db 'OpenDialog_set_file_ext',0
open_version_name db 'Version_OpenDialog',0
color_init_name db 'ColorDialog_init',0
color_name db 'ColorDialog_start',0
color_version_name db 'Version_ColorDialog',0
code_start:
align 4
version dd 1
OpenDialog_version dd 0x00010001
ColorDialog_version dd 0x00010001
include '../common/pipe.inc'
include '../inputbox/native.inc'
read_reply:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     r10d,PROCESS_PIPE_BYTES
        mov     r8d,PROCESS_PIPE_NONBLOCK
        mov     edi,PROCESS_PIPE_READ
        mov     eax,10
        syscall
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

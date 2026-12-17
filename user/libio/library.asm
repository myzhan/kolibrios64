; SPDX-License-Identifier: LGPL-2.1-or-later
; Native x86-64 port of Libs-Dev LibIO.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,15,image_end-base,image_end-base,0,code_start-base
        dd lib_init-base,lib_init_name-base
        dd version-base,version_name-base
        dd file_find_first-base,file_find_first_name-base
        dd file_find_next-base,file_find_next_name-base
        dd file_find_close-base,file_find_close_name-base
        dd file_size-base,file_size_name-base
        dd file_open-base,file_open_name-base
        dd file_read-base,file_read_name-base
        dd file_write-base,file_write_name-base
        dd file_seek-base,file_seek_name-base
        dd file_tell-base,file_tell_name-base
        dd file_iseof-base,file_iseof_name-base
        dd file_seteof-base,file_seteof_name-base
        dd file_truncate-base,file_truncate_name-base
        dd file_close-base,file_close_name-base
lib_init_name db 'lib_init',0
version_name db 'version',0
file_find_first_name db 'file_find_first',0
file_find_next_name db 'file_find_next',0
file_find_close_name db 'file_find_close',0
file_size_name db 'file_size',0
file_open_name db 'file_open',0
file_read_name db 'file_read',0
file_write_name db 'file_write',0
file_seek_name db 'file_seek',0
file_tell_name db 'file_tell',0
file_iseof_name db 'file_iseof',0
file_seteof_name db 'file_seteof',0
file_truncate_name db 'file_truncate',0
file_close_name db 'file_close',0
code_start:
; R9 (the sixth C argument) passes the native read/write position directly.
include '../inputbox/native.inc'
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

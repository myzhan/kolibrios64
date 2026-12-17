; K64 PIC build of programs/develop/libraries/iconv.
; GNU LIBICONV tables: Copyright (C) 1999-2001, 2004, 2008, 2016
; Free Software Foundation, Inc. LGPL-2.1-or-later, see generate.py.
use64
include '../common/library.inc'
; Keep internal addresses above 4 GiB at assembly time to force RIP-relative
; references, irrespective of where the process loader maps this library.
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,4,image_end-base,image_end-base,0,code_start-base
        dd iconv_open-base,open_name-base
        dd iconv-base,convert_name-base
        dd iconv_strict-base,strict_name-base
        dd version-base,version_name-base
open_name db 'iconv_open',0
convert_name db 'iconv',0
strict_name db 'iconv_strict',0
version_name db 'version',0
code_start:
version dd 0x00010001
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

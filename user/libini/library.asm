; SPDX-License-Identifier: LGPL-2.1-or-later
; Libs-Dev LibINI, mike.dld 2006-2008, native x86-64 ABI.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,12,image_end-base,image_end-base,0,code_start-base
        dd lib_init-base,lib_init_name-base
        dd version-base,version_name-base
        dd ini_enum_sections-base,ini_enum_sections_name-base
        dd ini_enum_keys-base,ini_enum_keys_name-base
        dd ini_get_str-base,ini_get_str_name-base
        dd ini_get_int-base,ini_get_int_name-base
        dd ini_get_color-base,ini_get_color_name-base
        dd ini_set_str-base,ini_set_str_name-base
        dd ini_set_int-base,ini_set_int_name-base
        dd ini_set_color-base,ini_set_color_name-base
        dd ini_get_shortcut-base,ini_get_shortcut_name-base
        dd ini_del_section-base,ini_del_section_name-base
lib_init_name db 'lib_init',0
version_name db 'version',0
ini_enum_sections_name db 'ini_enum_sections',0
ini_enum_keys_name db 'ini_enum_keys',0
ini_get_str_name db 'ini_get_str',0
ini_get_int_name db 'ini_get_int',0
ini_get_color_name db 'ini_get_color',0
ini_set_str_name db 'ini_set_str',0
ini_set_int_name db 'ini_set_int',0
ini_set_color_name db 'ini_set_color',0
ini_get_shortcut_name db 'ini_get_shortcut',0
ini_del_section_name db 'ini_del_section',0
code_start:
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

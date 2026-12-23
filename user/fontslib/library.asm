; Native fontslib/fonts_lib.asm. See LICENSE.txt for original terms.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,7,image_end-base,image_end-base+8192,0,code_start-base
        dd initialization_font-base,n_init-base
        dd get_font-base,n_get-base
        dd free_fulder_info-base,n_info-base
        dd free_font-base,n_free-base
        dd font_draw_on_string-base,n_draw-base
        dd show_all_glif-base,n_all-base
        dd version_fn-base,n_version-base
n_init db 'initialization_font',0
n_get db 'get_font',0
n_info db 'free_fulder_info',0
n_free db 'free_font',0
n_draw db 'font_draw_on_string',0
n_all db 'show_all_glif',0
n_version db 'version_fn',0
code_start:
align 4
version_fn dd 1
include '../inputbox/native.inc'
include 'library.inc'
file 'LICENSE.txt'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+8192 <= LIBRARY_MAX_BYTES

; Native programs/develop/libraries/gblib, version 0.5 by A. Bogomaz.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,8,image_end-base,image_end-base,0,code_start-base
        dd gb_pixel_set-base,gb_pixel_set_name-base
        dd gb_pixel_get-base,gb_pixel_get_name-base
        dd gb_line-base,gb_line_name-base
        dd gb_rect-base,gb_rect_name-base
        dd gb_bar-base,gb_bar_name-base
        dd gb_circle-base,gb_circle_name-base
        dd gb_image_set-base,gb_image_set_name-base
        dd gb_image_set_t-base,gb_image_set_t_name-base
gb_pixel_set_name db 'gb_pixel_set',0
gb_pixel_get_name db 'gb_pixel_get',0
gb_line_name db 'gb_line',0
gb_rect_name db 'gb_rect',0
gb_bar_name db 'gb_bar',0
gb_circle_name db 'gb_circle',0
gb_image_set_name db 'gb_image_set',0
gb_image_set_t_name db 'gb_image_set_t',0
code_start:
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

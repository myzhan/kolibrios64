; SPDX-License-Identifier: LGPL-2.1-or-later
; Original 18 Libs-Dev exports, plus gfx_bind for software rendering.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V3_MAGIC
        dd image_end-base,19,image_end-base,image_end-base,0,code_start-base
        dd 0,0
        dd lib_init-base,lib_init_name-base
        dd version-base,version_name-base
        dd gfx_open-base,gfx_open_name-base
        dd gfx_close-base,gfx_close_name-base
        dd gfx_pen_color-base,gfx_pen_color_name-base
        dd gfx_brush_color-base,gfx_brush_color_name-base
        dd gfx_pixel-base,gfx_pixel_name-base
        dd gfx_move_to-base,gfx_move_to_name-base
        dd gfx_line_to-base,gfx_line_to_name-base
        dd gfx_line-base,gfx_line_name-base
        dd gfx_polyline-base,gfx_polyline_name-base
        dd gfx_polyline_to-base,gfx_polyline_to_name-base
        dd gfx_fillrect-base,gfx_fillrect_name-base
        dd gfx_fillrect_ex-base,gfx_fillrect_ex_name-base
        dd gfx_framerect-base,gfx_framerect_name-base
        dd gfx_framerect_ex-base,gfx_framerect_ex_name-base
        dd gfx_rectangle-base,gfx_rectangle_name-base
        dd gfx_rectangle_ex-base,gfx_rectangle_ex_name-base
        dd gfx_bind-base,gfx_bind_name-base
lib_init_name db 'lib_init',0
version_name db 'version',0
gfx_open_name db 'gfx_open',0
gfx_close_name db 'gfx_close',0
gfx_pen_color_name db 'gfx_pen_color',0
gfx_brush_color_name db 'gfx_brush_color',0
gfx_pixel_name db 'gfx_pixel',0
gfx_move_to_name db 'gfx_move_to',0
gfx_line_to_name db 'gfx_line_to',0
gfx_line_name db 'gfx_line',0
gfx_polyline_name db 'gfx_polyline',0
gfx_polyline_to_name db 'gfx_polyline_to',0
gfx_fillrect_name db 'gfx_fillrect',0
gfx_fillrect_ex_name db 'gfx_fillrect_ex',0
gfx_framerect_name db 'gfx_framerect',0
gfx_framerect_ex_name db 'gfx_framerect_ex',0
gfx_rectangle_name db 'gfx_rectangle',0
gfx_rectangle_ex_name db 'gfx_rectangle_ex',0
gfx_bind_name db 'gfx_bind',0
code_start:
align 4
version dd 0x00020002
include '../inputbox/native.inc'
include 'libgfx.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

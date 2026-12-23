        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 3,43,import_end-APP_BASE,0
        dd path_buf-APP_BASE,path_png-APP_BASE,path_jpg-APP_BASE
        dd slot_lib_init-APP_BASE,0,name_lib_init-APP_BASE
        dd slot_buf2d_create-APP_BASE,0,name_buf2d_create-APP_BASE
        dd slot_buf2d_create_f_img-APP_BASE,0,name_buf2d_create_f_img-APP_BASE
        dd slot_buf2d_clear-APP_BASE,0,name_buf2d_clear-APP_BASE
        dd slot_buf2d_draw-APP_BASE,0,name_buf2d_draw-APP_BASE
        dd slot_buf2d_delete-APP_BASE,0,name_buf2d_delete-APP_BASE
        dd slot_buf2d_resize-APP_BASE,0,name_buf2d_resize-APP_BASE
        dd slot_buf2d_rotate-APP_BASE,0,name_buf2d_rotate-APP_BASE
        dd slot_buf2d_line-APP_BASE,0,name_buf2d_line-APP_BASE
        dd slot_buf2d_line_sm-APP_BASE,0,name_buf2d_line_sm-APP_BASE
        dd slot_buf2d_rect_by_size-APP_BASE,0,name_buf2d_rect_by_size-APP_BASE
        dd slot_buf2d_filled_rect_by_size-APP_BASE,0,name_buf2d_filled_rect_by_size-APP_BASE
        dd slot_buf2d_circle-APP_BASE,0,name_buf2d_circle-APP_BASE
        dd slot_buf2d_img_hdiv2-APP_BASE,0,name_buf2d_img_hdiv2-APP_BASE
        dd slot_buf2d_img_wdiv2-APP_BASE,0,name_buf2d_img_wdiv2-APP_BASE
        dd slot_buf2d_conv_24_to_8-APP_BASE,0,name_buf2d_conv_24_to_8-APP_BASE
        dd slot_buf2d_conv_24_to_32-APP_BASE,0,name_buf2d_conv_24_to_32-APP_BASE
        dd slot_buf2d_bit_blt-APP_BASE,0,name_buf2d_bit_blt-APP_BASE
        dd slot_buf2d_bit_blt_transp-APP_BASE,0,name_buf2d_bit_blt_transp-APP_BASE
        dd slot_buf2d_bit_blt_alpha-APP_BASE,0,name_buf2d_bit_blt_alpha-APP_BASE
        dd slot_buf2d_curve_bezier-APP_BASE,0,name_buf2d_curve_bezier-APP_BASE
        dd slot_buf2d_convert_text_matrix-APP_BASE,0,name_buf2d_convert_text_matrix-APP_BASE
        dd slot_buf2d_draw_text-APP_BASE,0,name_buf2d_draw_text-APP_BASE
        dd slot_buf2d_crop_color-APP_BASE,0,name_buf2d_crop_color-APP_BASE
        dd slot_buf2d_offset_h-APP_BASE,0,name_buf2d_offset_h-APP_BASE
        dd slot_buf2d_flood_fill-APP_BASE,0,name_buf2d_flood_fill-APP_BASE
        dd slot_buf2d_set_pixel-APP_BASE,0,name_buf2d_set_pixel-APP_BASE
        dd slot_buf2d_get_pixel-APP_BASE,0,name_buf2d_get_pixel-APP_BASE
        dd slot_buf2d_flip_h-APP_BASE,0,name_buf2d_flip_h-APP_BASE
        dd slot_buf2d_flip_v-APP_BASE,0,name_buf2d_flip_v-APP_BASE
        dd slot_buf2d_filter_dither-APP_BASE,0,name_buf2d_filter_dither-APP_BASE
        dd slot_buf2d_vox_brush_create-APP_BASE,0,name_buf2d_vox_brush_create-APP_BASE
        dd slot_buf2d_vox_brush_delete-APP_BASE,0,name_buf2d_vox_brush_delete-APP_BASE
        dd slot_buf2d_vox_obj_get_img_w_3g-APP_BASE,0,name_buf2d_vox_obj_get_img_w_3g-APP_BASE
        dd slot_buf2d_vox_obj_get_img_h_3g-APP_BASE,0,name_buf2d_vox_obj_get_img_h_3g-APP_BASE
        dd slot_buf2d_vox_obj_draw_1g-APP_BASE,0,name_buf2d_vox_obj_draw_1g-APP_BASE
        dd slot_buf2d_vox_obj_draw_3g-APP_BASE,0,name_buf2d_vox_obj_draw_3g-APP_BASE
        dd slot_buf2d_vox_obj_draw_3g_scaled-APP_BASE,0,name_buf2d_vox_obj_draw_3g_scaled-APP_BASE
        dd slot_buf2d_vox_obj_draw_pl-APP_BASE,0,name_buf2d_vox_obj_draw_pl-APP_BASE
        dd slot_buf2d_vox_obj_draw_pl_scaled-APP_BASE,0,name_buf2d_vox_obj_draw_pl_scaled-APP_BASE
        dd slot_buf2d_vox_obj_draw_3g_shadows-APP_BASE,0,name_buf2d_vox_obj_draw_3g_shadows-APP_BASE
        dd slot_png_decode-APP_BASE,1,name_png_decode-APP_BASE
        dd slot_jpg_decode-APP_BASE,2,name_jpg_decode-APP_BASE
path_buf db '/LIB/BUF2D.K64',0
path_png db '/LIB/CNV_PNG.K64',0
path_jpg db '/LIB/CNV_JPEG.K64',0
name_lib_init db 'lib_init',0
name_buf2d_create db 'buf2d_create',0
name_buf2d_create_f_img db 'buf2d_create_f_img',0
name_buf2d_clear db 'buf2d_clear',0
name_buf2d_draw db 'buf2d_draw',0
name_buf2d_delete db 'buf2d_delete',0
name_buf2d_resize db 'buf2d_resize',0
name_buf2d_rotate db 'buf2d_rotate',0
name_buf2d_line db 'buf2d_line',0
name_buf2d_line_sm db 'buf2d_line_sm',0
name_buf2d_rect_by_size db 'buf2d_rect_by_size',0
name_buf2d_filled_rect_by_size db 'buf2d_filled_rect_by_size',0
name_buf2d_circle db 'buf2d_circle',0
name_buf2d_img_hdiv2 db 'buf2d_img_hdiv2',0
name_buf2d_img_wdiv2 db 'buf2d_img_wdiv2',0
name_buf2d_conv_24_to_8 db 'buf2d_conv_24_to_8',0
name_buf2d_conv_24_to_32 db 'buf2d_conv_24_to_32',0
name_buf2d_bit_blt db 'buf2d_bit_blt',0
name_buf2d_bit_blt_transp db 'buf2d_bit_blt_transp',0
name_buf2d_bit_blt_alpha db 'buf2d_bit_blt_alpha',0
name_buf2d_curve_bezier db 'buf2d_curve_bezier',0
name_buf2d_convert_text_matrix db 'buf2d_convert_text_matrix',0
name_buf2d_draw_text db 'buf2d_draw_text',0
name_buf2d_crop_color db 'buf2d_crop_color',0
name_buf2d_offset_h db 'buf2d_offset_h',0
name_buf2d_flood_fill db 'buf2d_flood_fill',0
name_buf2d_set_pixel db 'buf2d_set_pixel',0
name_buf2d_get_pixel db 'buf2d_get_pixel',0
name_buf2d_flip_h db 'buf2d_flip_h',0
name_buf2d_flip_v db 'buf2d_flip_v',0
name_buf2d_filter_dither db 'buf2d_filter_dither',0
name_buf2d_vox_brush_create db 'buf2d_vox_brush_create',0
name_buf2d_vox_brush_delete db 'buf2d_vox_brush_delete',0
name_buf2d_vox_obj_get_img_w_3g db 'buf2d_vox_obj_get_img_w_3g',0
name_buf2d_vox_obj_get_img_h_3g db 'buf2d_vox_obj_get_img_h_3g',0
name_buf2d_vox_obj_draw_1g db 'buf2d_vox_obj_draw_1g',0
name_buf2d_vox_obj_draw_3g db 'buf2d_vox_obj_draw_3g',0
name_buf2d_vox_obj_draw_3g_scaled db 'buf2d_vox_obj_draw_3g_scaled',0
name_buf2d_vox_obj_draw_pl db 'buf2d_vox_obj_draw_pl',0
name_buf2d_vox_obj_draw_pl_scaled db 'buf2d_vox_obj_draw_pl_scaled',0
name_buf2d_vox_obj_draw_3g_shadows db 'buf2d_vox_obj_draw_3g_shadows',0
name_png_decode db 'START',0
name_jpg_decode db 'START',0
import_end:
assert $-APP_BASE<=4096
align 8
slot_lib_init dq 0
slot_buf2d_create dq 0
slot_buf2d_create_f_img dq 0
slot_buf2d_clear dq 0
slot_buf2d_draw dq 0
slot_buf2d_delete dq 0
slot_buf2d_resize dq 0
slot_buf2d_rotate dq 0
slot_buf2d_line dq 0
slot_buf2d_line_sm dq 0
slot_buf2d_rect_by_size dq 0
slot_buf2d_filled_rect_by_size dq 0
slot_buf2d_circle dq 0
slot_buf2d_img_hdiv2 dq 0
slot_buf2d_img_wdiv2 dq 0
slot_buf2d_conv_24_to_8 dq 0
slot_buf2d_conv_24_to_32 dq 0
slot_buf2d_bit_blt dq 0
slot_buf2d_bit_blt_transp dq 0
slot_buf2d_bit_blt_alpha dq 0
slot_buf2d_curve_bezier dq 0
slot_buf2d_convert_text_matrix dq 0
slot_buf2d_draw_text dq 0
slot_buf2d_crop_color dq 0
slot_buf2d_offset_h dq 0
slot_buf2d_flood_fill dq 0
slot_buf2d_set_pixel dq 0
slot_buf2d_get_pixel dq 0
slot_buf2d_flip_h dq 0
slot_buf2d_flip_v dq 0
slot_buf2d_filter_dither dq 0
slot_buf2d_vox_brush_create dq 0
slot_buf2d_vox_brush_delete dq 0
slot_buf2d_vox_obj_get_img_w_3g dq 0
slot_buf2d_vox_obj_get_img_h_3g dq 0
slot_buf2d_vox_obj_draw_1g dq 0
slot_buf2d_vox_obj_draw_3g dq 0
slot_buf2d_vox_obj_draw_3g_scaled dq 0
slot_buf2d_vox_obj_draw_pl dq 0
slot_buf2d_vox_obj_draw_pl_scaled dq 0
slot_buf2d_vox_obj_draw_3g_shadows dq 0
slot_png_decode dq 0
slot_jpg_decode dq 0
lib_init: jmp qword [slot_lib_init]
buf2d_create: jmp qword [slot_buf2d_create]
buf2d_create_f_img: jmp qword [slot_buf2d_create_f_img]
buf2d_clear: jmp qword [slot_buf2d_clear]
buf2d_draw: jmp qword [slot_buf2d_draw]
buf2d_delete: jmp qword [slot_buf2d_delete]
buf2d_resize: jmp qword [slot_buf2d_resize]
buf2d_rotate: jmp qword [slot_buf2d_rotate]
buf2d_line: jmp qword [slot_buf2d_line]
buf2d_line_sm: jmp qword [slot_buf2d_line_sm]
buf2d_rect_by_size: jmp qword [slot_buf2d_rect_by_size]
buf2d_filled_rect_by_size: jmp qword [slot_buf2d_filled_rect_by_size]
buf2d_circle: jmp qword [slot_buf2d_circle]
buf2d_img_hdiv2: jmp qword [slot_buf2d_img_hdiv2]
buf2d_img_wdiv2: jmp qword [slot_buf2d_img_wdiv2]
buf2d_conv_24_to_8: jmp qword [slot_buf2d_conv_24_to_8]
buf2d_conv_24_to_32: jmp qword [slot_buf2d_conv_24_to_32]
buf2d_bit_blt: jmp qword [slot_buf2d_bit_blt]
buf2d_bit_blt_transp: jmp qword [slot_buf2d_bit_blt_transp]
buf2d_bit_blt_alpha: jmp qword [slot_buf2d_bit_blt_alpha]
buf2d_curve_bezier: jmp qword [slot_buf2d_curve_bezier]
buf2d_convert_text_matrix: jmp qword [slot_buf2d_convert_text_matrix]
buf2d_draw_text: jmp qword [slot_buf2d_draw_text]
buf2d_crop_color: jmp qword [slot_buf2d_crop_color]
buf2d_offset_h: jmp qword [slot_buf2d_offset_h]
buf2d_flood_fill: jmp qword [slot_buf2d_flood_fill]
buf2d_set_pixel: jmp qword [slot_buf2d_set_pixel]
buf2d_get_pixel: jmp qword [slot_buf2d_get_pixel]
buf2d_flip_h: jmp qword [slot_buf2d_flip_h]
buf2d_flip_v: jmp qword [slot_buf2d_flip_v]
buf2d_filter_dither: jmp qword [slot_buf2d_filter_dither]
buf2d_vox_brush_create: jmp qword [slot_buf2d_vox_brush_create]
buf2d_vox_brush_delete: jmp qword [slot_buf2d_vox_brush_delete]
buf2d_vox_obj_get_img_w_3g: jmp qword [slot_buf2d_vox_obj_get_img_w_3g]
buf2d_vox_obj_get_img_h_3g: jmp qword [slot_buf2d_vox_obj_get_img_h_3g]
buf2d_vox_obj_draw_1g: jmp qword [slot_buf2d_vox_obj_draw_1g]
buf2d_vox_obj_draw_3g: jmp qword [slot_buf2d_vox_obj_draw_3g]
buf2d_vox_obj_draw_3g_scaled: jmp qword [slot_buf2d_vox_obj_draw_3g_scaled]
buf2d_vox_obj_draw_pl: jmp qword [slot_buf2d_vox_obj_draw_pl]
buf2d_vox_obj_draw_pl_scaled: jmp qword [slot_buf2d_vox_obj_draw_pl_scaled]
buf2d_vox_obj_draw_3g_shadows: jmp qword [slot_buf2d_vox_obj_draw_3g_shadows]
png_decode: jmp qword [slot_png_decode]
jpg_decode: jmp qword [slot_jpg_decode]

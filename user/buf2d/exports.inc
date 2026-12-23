        dq LIBRARY_V2_MAGIC
        dd image_end-base,41,image_end-base,image_end-base+4096,0,code_start-base
        dd lib_init-base,name_lib_init-base
        dd buf2d_create-base,name_buf2d_create-base
        dd buf2d_create_f_img-base,name_buf2d_create_f_img-base
        dd buf2d_clear-base,name_buf2d_clear-base
        dd buf2d_draw-base,name_buf2d_draw-base
        dd buf2d_delete-base,name_buf2d_delete-base
        dd buf2d_resize-base,name_buf2d_resize-base
        dd buf2d_rotate-base,name_buf2d_rotate-base
        dd buf2d_line-base,name_buf2d_line-base
        dd buf2d_line_sm-base,name_buf2d_line_sm-base
        dd buf2d_rect_by_size-base,name_buf2d_rect_by_size-base
        dd buf2d_filled_rect_by_size-base,name_buf2d_filled_rect_by_size-base
        dd buf2d_circle-base,name_buf2d_circle-base
        dd buf2d_img_hdiv2-base,name_buf2d_img_hdiv2-base
        dd buf2d_img_wdiv2-base,name_buf2d_img_wdiv2-base
        dd buf2d_conv_24_to_8-base,name_buf2d_conv_24_to_8-base
        dd buf2d_conv_24_to_32-base,name_buf2d_conv_24_to_32-base
        dd buf2d_bit_blt-base,name_buf2d_bit_blt-base
        dd buf2d_bit_blt_transp-base,name_buf2d_bit_blt_transp-base
        dd buf2d_bit_blt_alpha-base,name_buf2d_bit_blt_alpha-base
        dd buf2d_curve_bezier-base,name_buf2d_curve_bezier-base
        dd buf2d_convert_text_matrix-base,name_buf2d_convert_text_matrix-base
        dd buf2d_draw_text-base,name_buf2d_draw_text-base
        dd buf2d_crop_color-base,name_buf2d_crop_color-base
        dd buf2d_offset_h-base,name_buf2d_offset_h-base
        dd buf2d_flood_fill-base,name_buf2d_flood_fill-base
        dd buf2d_set_pixel-base,name_buf2d_set_pixel-base
        dd buf2d_get_pixel-base,name_buf2d_get_pixel-base
        dd buf2d_flip_h-base,name_buf2d_flip_h-base
        dd buf2d_flip_v-base,name_buf2d_flip_v-base
        dd buf2d_filter_dither-base,name_buf2d_filter_dither-base
        dd buf2d_vox_brush_create-base,name_buf2d_vox_brush_create-base
        dd buf2d_vox_brush_delete-base,name_buf2d_vox_brush_delete-base
        dd buf2d_vox_obj_get_img_w_3g-base,name_buf2d_vox_obj_get_img_w_3g-base
        dd buf2d_vox_obj_get_img_h_3g-base,name_buf2d_vox_obj_get_img_h_3g-base
        dd buf2d_vox_obj_draw_1g-base,name_buf2d_vox_obj_draw_1g-base
        dd buf2d_vox_obj_draw_3g-base,name_buf2d_vox_obj_draw_3g-base
        dd buf2d_vox_obj_draw_3g_scaled-base,name_buf2d_vox_obj_draw_3g_scaled-base
        dd buf2d_vox_obj_draw_pl-base,name_buf2d_vox_obj_draw_pl-base
        dd buf2d_vox_obj_draw_pl_scaled-base,name_buf2d_vox_obj_draw_pl_scaled-base
        dd buf2d_vox_obj_draw_3g_shadows-base,name_buf2d_vox_obj_draw_3g_shadows-base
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
code_start:

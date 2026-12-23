        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 2,9,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd module_path_1-APP_BASE
        dd slot_edit_box_draw-APP_BASE,0,name_edit_box_draw-APP_BASE
        dd slot_edit_box_mouse-APP_BASE,0,name_edit_box_mouse-APP_BASE
        dd slot_edit_box_key-APP_BASE,0,name_edit_box_key-APP_BASE
        dd slot_initialization_font-APP_BASE,1,name_initialization_font-APP_BASE
        dd slot_get_font-APP_BASE,1,name_get_font-APP_BASE
        dd slot_free_fulder_info-APP_BASE,1,name_free_fulder_info-APP_BASE
        dd slot_free_font-APP_BASE,1,name_free_font-APP_BASE
        dd slot_font_draw_on_string-APP_BASE,1,name_font_draw_on_string-APP_BASE
        dd slot_show_all_glif-APP_BASE,1,name_show_all_glif-APP_BASE
module_path db '/LIB/BOXLIB.K64',0
module_path_1 db '/LIB/FONTS_LIB.K64',0
name_edit_box_draw db 'edit_box',0
name_edit_box_mouse db 'edit_box_mouse',0
name_edit_box_key db 'edit_box_key',0
name_initialization_font db 'initialization_font',0
name_get_font db 'get_font',0
name_free_fulder_info db 'free_fulder_info',0
name_free_font db 'free_font',0
name_font_draw_on_string db 'font_draw_on_string',0
name_show_all_glif db 'show_all_glif',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_edit_box_draw dq 0
slot_edit_box_mouse dq 0
slot_edit_box_key dq 0
slot_initialization_font dq 0
slot_get_font dq 0
slot_free_fulder_info dq 0
slot_free_font dq 0
slot_font_draw_on_string dq 0
slot_show_all_glif dq 0
edit_box_draw: jmp qword [slot_edit_box_draw]
edit_box_mouse: jmp qword [slot_edit_box_mouse]
edit_box_key: jmp qword [slot_edit_box_key]
initialization_font: jmp qword [slot_initialization_font]
get_font: jmp qword [slot_get_font]
free_fulder_info: jmp qword [slot_free_fulder_info]
free_font: jmp qword [slot_free_font]
font_draw_on_string: jmp qword [slot_font_draw_on_string]
show_all_glif: jmp qword [slot_show_all_glif]

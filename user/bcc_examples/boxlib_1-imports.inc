        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,6,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_edit_box_draw-APP_BASE,0,name_edit_box_draw-APP_BASE
        dd slot_edit_box_mouse-APP_BASE,0,name_edit_box_mouse-APP_BASE
        dd slot_edit_box_key-APP_BASE,0,name_edit_box_key-APP_BASE
        dd slot_init_checkbox2-APP_BASE,0,name_init_checkbox2-APP_BASE
        dd slot_check_box_draw2-APP_BASE,0,name_check_box_draw2-APP_BASE
        dd slot_check_box_mouse2-APP_BASE,0,name_check_box_mouse2-APP_BASE
module_path db '/LIB/BOXLIB.K64',0
name_edit_box_draw db 'edit_box',0
name_edit_box_mouse db 'edit_box_mouse',0
name_edit_box_key db 'edit_box_key',0
name_init_checkbox2 db 'init_checkbox2',0
name_check_box_draw2 db 'check_box_draw2',0
name_check_box_mouse2 db 'check_box_mouse2',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_edit_box_draw dq 0
slot_edit_box_mouse dq 0
slot_edit_box_key dq 0
slot_init_checkbox2 dq 0
slot_check_box_draw2 dq 0
slot_check_box_mouse2 dq 0
edit_box_draw: jmp qword [slot_edit_box_draw]
edit_box_mouse: jmp qword [slot_edit_box_mouse]
edit_box_key: jmp qword [slot_edit_box_key]
init_checkbox2: jmp qword [slot_init_checkbox2]
check_box_draw2: jmp qword [slot_check_box_draw2]
check_box_mouse2: jmp qword [slot_check_box_mouse2]

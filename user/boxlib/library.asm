; Native BoxLib control ABI. The application supplies its canvas callbacks.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,21,image_end-base,image_end-base,0,code_start-base
        dd edit_box_draw-base,draw_name-base
        dd edit_box_set_text-base,set_name-base
        dd edit_box_key-base,key_name-base
        dd edit_box_mouse-base,mouse_name-base
        dd progressbar_draw-base,progress_name-base
        dd progressbar_progress-base,advance_name-base
        dd edit_box_replace-base,replace_name-base
        dd scrollbar_v_draw-base,scrollbar_v_draw_name-base
        dd scrollbar_v_mouse-base,scrollbar_v_mouse_name-base
        dd scrollbar_h_draw-base,scrollbar_h_draw_name-base
        dd scrollbar_h_mouse-base,scrollbar_h_mouse_name-base
        dd PathShow_prepare-base,path_prepare_name-base
        dd PathShow_draw-base,path_draw_name-base
        dd init_checkbox2-base,init_checkbox2_name-base
        dd check_box_draw2-base,check_box_draw2_name-base
        dd check_box_mouse2-base,check_box_mouse2_name-base
        dd option_box_draw-base,option_box_draw_name-base
        dd option_box_mouse-base,option_box_mouse_name-base
        dd dbutton_draw-base,dbutton_draw_name-base
        dd dbutton_mouse-base,dbutton_mouse_name-base
        dd frame_draw-base,frame_draw_name-base
option_box_draw_name db 'option_box_draw',0
option_box_mouse_name db 'option_box_mouse',0
dbutton_draw_name db 'dbutton_draw',0
dbutton_mouse_name db 'dbutton_mouse',0
frame_draw_name db 'frame_draw',0
init_checkbox2_name db 'init_checkbox2',0
check_box_draw2_name db 'check_box_draw2',0
check_box_mouse2_name db 'check_box_mouse2',0
path_prepare_name db 'PathShow_prepare',0
path_draw_name db 'PathShow_draw',0
scrollbar_v_draw_name db 'scrollbar_v_draw',0
scrollbar_v_mouse_name db 'scrollbar_v_mouse',0
scrollbar_h_draw_name db 'scrollbar_h_draw',0
scrollbar_h_mouse_name db 'scrollbar_h_mouse',0
replace_name db 'edit_box_replace',0
draw_name db 'edit_box',0
set_name db 'edit_box_set_text',0
key_name db 'edit_box_key',0
mouse_name db 'edit_box_mouse',0
progress_name db 'progressbar_draw',0
advance_name db 'progressbar_progress',0
code_start:
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

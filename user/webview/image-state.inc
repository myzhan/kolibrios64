virtual at 0
img_pointer rq 1
img_x rd 1
img_y rd 1
img_w rd 1
img_h rd 1
img_view_w rd 1
img_view_h rd 1
img_tag rd 1
img_original_w rd 1
img_original_h rd 1
img_link rd 1
img_fitted db 1
img_align db 1
img_fit db 1
img_position_x db 1
img_position_y db 1
img_clip_h rw 1
img_label db 1                   ; one-based index for this layout
        align 4
img_src_len rd 1
img_viewport rd 1
        align 8
IMG_BYTES = $
end virtual
IMG_BASELINE = 0
IMG_TOP = 1
IMG_MIDDLE = 2
IMG_BOTTOM = 3
FLOAT_LEFT = 1
FLOAT_RIGHT = 2
FLOAT_BOTH = 3
FLOAT_LIMIT = 32
macro inline_image_storage
        line_left rd 1
        line_right rd 1
        line_control_count db 1
        line_control_y rq 32
        line_lead rd 1
        pending_space_style rd 4
        float_count rd 1
        float_boxes rb FLOAT_LIMIT*12
        float_bottom rd 2
        float_next rd 1
        float_margin rd 4             ; top, right, bottom, left
        image_box_float db 1
        float_clear db 1
        line_images rq IMAGE_LIMIT
        line_image_count rd 1
        line_has_box db 1
        image_box_align db 1
        image_box_block db 1
end macro

FIT_FILL = 1
FIT_CONTAIN = 2
FIT_COVER = 3
FIT_NONE = 4
FIT_DOWN = 5
virtual at 0
axis_scale rd 1                ; length after scaling, before cropping
axis_crop rd 1                 ; first visible pixel of scaled content
axis_inset rd 1                ; first occupied pixel of the layout box
axis_count rd 1                ; number of pixels to paint
AXIS_BYTES = $
end virtual
macro image_fit_storage
        image_box_fit db 1
        image_position_x db 1
        image_position_y db 1
        paint_x_axis rd AXIS_BYTES/4
        paint_y_axis rd AXIS_BYTES/4
end macro

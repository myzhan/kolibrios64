; One row plan per active style frame. Nested containers never reuse the
; parent's pending item bounds. Values mirror Options / Item in css-flex.c.
FLEX_ITEMS = 96
virtual at 0
fx_display rd 1
fx_wrap rd 1
fx_justify rd 1
fx_align rd 1
fx_gap rd 1
fx_row_gap rd 1
fx_grow rd 1
fx_shrink rd 1
fx_basis rd 1
fx_reverse rd 1
fx_tracks rq 2
fx_areas rq 2
fx_area rq 2
fx_column rd 1
fx_span rd 1
fx_clip rd 1
fx_order rd 1
FX_OPTIONS = $
end virtual
virtual at 0
fi_offset rd 1
fi_ideal rd 1
fi_min rd 1
fi_inset rd 1
fi_left rd 1
fi_right rd 1
fi_auto rd 1
fi_grow rd 1
fi_shrink rd 1
fi_width rd 1
fi_x rd 1
fi_last rd 1
fi_box rq 1
fi_height rd 1
fi_bottom_margin rd 1
fi_area rq 2
fi_column rd 1
fi_span rd 1
fi_row rd 1
fi_rows rd 1
fi_own rd 1
fi_clip rd 1
FI_BYTES = $
end virtual
assert FI_BYTES = 104
assert FX_OPTIONS = 104
virtual at 0
ff_count rd 1
ff_cursor rd 1
ff_first rd 1
ff_top rd 1
ff_bottom rd 1
ff_owner rd 1
ff_height rd 1
ff_pad rd 1
ff_position rd 8
ff_rect rd 4
ff_resume rd 1
ff_resume_x rd 1
ff_static_y rd 1
ff_gap rd 1
ff_gap_y rd 1
ff_gap_depth rd 1
ff_gap_kind rd 1
ff_auto rd 1
ff_clip_limit rd 1
ff_clip_first rd 1
ff_clip_boxes rd 1
ff_clip_forms rd 1
ff_clip_source rd 1
ff_cb rq 1
ff_waiting rq 1
ff_lower_edge rd 1
ff_line_height rd 1
ff_line_lead rd 1
ff_space rd 1
ff_options rd FX_OPTIONS/4
ff_items rb FLEX_ITEMS*FI_BYTES
FF_BYTES = $
end virtual
flex_options rd FX_OPTIONS/4
flex_frame rq 1
flex_cursor rq 1
flex_pending rq 1
flex_intrinsic_sum rd 1
grid_child_count rd 3
grid_child_width rd 3
flex_root_depth rd 1
flex_scanning db 1
link_indent rd 1
flex_intrinsic_margin rd 1

; See css-position.h. The scratch rectangle is consumed immediately.
virtual at 0
ps_mode rd 1
ps_top rd 1
ps_right rd 1
ps_bottom rd 1
ps_left rd 1
ps_tx rd 1
ps_ty rd 1
ps_max_height rd 1
PS_BYTES = $
end virtual
virtual at 0
pr_x rd 1
pr_y rd 1
pr_w rd 1
pr_h rd 1
PR_BYTES = $
end virtual

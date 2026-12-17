virtual at 0
tb_left rd 1
tb_right rd 1
tb_top rd 1
tb_bottom rd 1
tb_color rd 1
tb_border rd 1                 ; top, right, bottom, left
tb_brush rd 6
tb_ink rd 4
tb_align rd 1
tb_first rd 1
tb_last rd 1
tb_forms rd 1
tb_forms_end rd 1
tb_anchors rd 1
tb_anchors_end rd 1
tb_source rd 1
tb_source_end rd 1
tb_children_end rd 1
tb_until rd 1
tb_next rq 1
tb_translate rd 1
tb_viewport rd 1
TB_BYTES = $
end virtual
TABLE_BOX_LIMIT = 8192
TABLE_BOX_BYTES = TABLE_BOX_LIMIT*TB_BYTES

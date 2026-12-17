; Per-document CSS text (comments removed), sorted rules and current matches.
SHEET_TREE_BYTES = 16+2048+8193*32+8192*8
CSS_BYTES = 32768
CSS_RULES = 256
CSS_LINKS = 16
ASSET_SHEET = 4
virtual at 0
sl_offset rd 1
sl_size rd 1
sl_owner rd 1
sl_remote rd 1
sl_order rq 1
sl_parent rd 1
sl_level rd 1
SL_BYTES = $
end virtual
virtual at 0
cr_selector rd 1
cr_length rd 1
cr_values rd 1
cr_end rd 1
cr_rank rd 1
cr_order rq 1
CR_SIZE = $
end virtual
macro sheet_storage
        sheet_value rb 256
        bg_names rq 1
        bg_count rd 1
        bg_ranges rq CSS_LINKS
        bg_rule_owner rd 1
        bg_ink rd 1
        bg_brush rd 6
        bg_owner rd 1
        bg_url rb URL_MAX+1
        media_text rb 264
        media_depth rd 1
        sheet_order rq 1
        sheet_parent rd 1
        sheet_prepared rd 1
        sheet_addresses rb CSS_LINKS*(URL_MAX+1)
        sheet_list rb CSS_LINKS*SL_BYTES
        sheet_links rd 1
        sheet_next rd 1
        sheet_remote_count rd 1
        sheet_remote_started rd 1
        sheet_text rb CSS_BYTES
        sheet_used rd 1
        sheet_rules rb CSS_RULES*CR_SIZE
        ; Keep this range in sync with Scope in css-values.c.
        sheet_inline rq 2
        sheet_count rd 1
        sheet_matched rd 1
        sheet_matches rq CSS_RULES
        sheet_backdrop rd 66
        sheet_nodes rb 65*16
        ; wv_select consumes the 65 parents followed by self and Cache[66].
        sheet_self rq 2
        sheet_keys rb 66*64
        sheet_tree rq 1
        sheet_important db 1
        sheet_again db 1
        sheet_cached rq 1
        sheet_hidden_tag rd 1
        sheet_hidden_depth rd 1
        sheet_invisible db 1
        sheet_folded db 1
        sheet_has_display db 1
        sheet_table_ready db 1
        sheet_table_role dd 0
end macro

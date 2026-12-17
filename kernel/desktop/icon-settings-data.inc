        align 8
desktop_icons:        db ICONS_BYTES dup 0
desktop_icons_stage:  db ICONS_BYTES+1 dup 0  ; detect oversized records on restore
        align 4
desktop_icons_custom: dd 0
        align 8
icon_capture        dq 0        ; live desktop_icons record, never staging
icon_press_x        dd 0
icon_press_y        dd 0
icon_drop_grid      dq 0        ; signed column and row
icon_drop_x         dd 0
icon_drop_y         dd 0
icon_drag_active    db 0
icon_drop_valid     db 0
        align 8
desktop_icons_revision dq 0
desktop_icons_fixed db 0
desktop_fixed_stage db 0,0

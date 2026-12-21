macro dock_pin icon, caption, program, separator:0
        local name, path
        dd icon,separator
name:   db caption,0
        db DOCK_NAME_BYTES-($-name) dup 0
path:   db program,0
        db DOCK_WIDE_TEXT_BYTES-($-path) dup 0
        db DOCK_WIDE_TEXT_BYTES dup 0
end macro

align 8
desktop_dock dd DOCK_WIDE_MAGIC,DOCK_DISABLED,0,9
        dock_pin 29,'IRC','/PROGRAMS/IRCC.BIN'
        dock_pin 89,'Unz','/PROGRAMS/UNZ.BIN'
        dock_pin 65,'Pixie','/PROGRAMS/PIXIE.BIN'
        dock_pin 74,'MidAmp','/PROGRAMS/MIDAMP.BIN'
        dock_pin 70,'KIV','/PROGRAMS/KIV.BIN',1
        dock_pin 38,'KGB','/PROGRAMS/MGB.BIN'
        dock_pin 37,'CPU Info','/PROGRAMS/CPUID.BIN',1
        dock_pin 64,'Volume','/PROGRAMS/VOLUME.BIN'
        dock_pin 6,'System Panel','/PROGRAMS/SYSPANEL.BIN'
        db DOCK_WIDE_BYTES-($-desktop_dock) dup 0
desktop_dock_stage db DOCK_WIDE_BYTES+1 dup 0
align 4
dock_left dd 0
dock_top dd 0
dock_width dd 0
dock_height dd 0
dock_first dd 0
dock_cell_size dd DOCK_CELL
dock_hover_index dd -1
dock_visible db 0

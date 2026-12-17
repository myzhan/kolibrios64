; Stock en_US/settings/icon.ini grid with native program paths.
macro desktop_pin col*, row*, tile*, caption*, target*
        local entry
        entry:
        dd col,row,tile,0
        db caption,0
        db (ICON_PATH-($-entry)) dup 0
        db target,0
        db (ICON_BYTES-($-entry)) dup 0
end macro

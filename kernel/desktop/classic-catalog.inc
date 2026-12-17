; Generated from the English KolibriOS icon/menu configuration.
CLASSIC_SHORTCUT_COUNT = 36
CLASSIC_PAGE_COUNT = 15
CLASSIC_MAX_ROWS = 16
classic_shortcuts:
        dw 107, 6, 108, 7, 105, 65, 68, 86, 85, 76, 59, 79, 77, 60, 54, 72, 102, 20, 106, 67, 63, 61, 83, 78, 84, 56, 87, 62, 74, 29, 88, 21, 71, 18, 111, 80
desktop_icons_defaults:
        dd ICONS_MAGIC,CLASSIC_SHORTCUT_COUNT
        desktop_pin 0,0,3,'KFM2','/PROGRAMS/KFM2.BIN'
        desktop_pin 0,1,9,'TINYPAD','/PROGRAMS/TINYPAD.BIN'
        desktop_pin 1,0,0,'EOLITE','/PROGRAMS/EOLITE.BIN'
        desktop_pin -3,2,1,'SHELL','/PROGRAMS/TERM.BIN'
        desktop_pin 2,0,16,'KFAR','/PROGRAMS/KFAR.BIN'
        desktop_pin 0,2,17,'RDSAVE','/PROGRAMS/RDSAVE.BIN'
        desktop_pin 1,2,44,'FB2READ','/PROGRAMS/FB2READ.BIN'
        desktop_pin 2,1,15,'ANIMAGE','/PROGRAMS/ANIMAGE.BIN'
        desktop_pin -1,0,99,'KPACK','/PROGRAMS/KPACK.BIN'
        desktop_pin -2,-2,32,'SNAKE','/PROGRAMS/SNAKE.BIN'
        desktop_pin -1,-1,14,'MINE','/PROGRAMS/MINE.BIN'
        desktop_pin -2,-1,66,'SEAWAR','/PROGRAMS/SW.BIN'
        desktop_pin -1,-2,47,'TETRIS','/PROGRAMS/TETRIS.BIN'
        desktop_pin -3,-1,12,'PONG','/PROGRAMS/PONG3.BIN'
        desktop_pin -1,-3,34,'15','/PROGRAMS/15.BIN'
        desktop_pin -1,1,8,'DOCPACK','/PROGRAMS/DOCPACK.BIN'
        desktop_pin -2,0,19,'DBGBOARD','/PROGRAMS/DBGBOARD.BIN'
        desktop_pin -2,2,22,'HEXEDIT','/PROGRAMS/HEED.BIN'
        desktop_pin -3,0,39,'DEBUG','/PROGRAMS/MTDBG.BIN'
        desktop_pin 0,-2,26,'PIPES','/PROGRAMS/PIPES.BIN'
        desktop_pin 0,-1,25,'SUDOKU','/PROGRAMS/SUDOKU.BIN'
        desktop_pin 1,-1,24,'GOMOKU','/PROGRAMS/GOMOKU.BIN'
        desktop_pin 1,-2,21,'XONIX','/PROGRAMS/XONIX.BIN'
        desktop_pin -2,-3,49,'FLOPPY-BIRD','/PROGRAMS/FLPYBIRD.BIN'
        desktop_pin 2,-1,23,'KOSILKA','/PROGRAMS/KOSILKA.BIN'
        desktop_pin 2,-2,59,'FLOOD-IT','/PROGRAMS/FLOOD-IT.BIN'
        desktop_pin -2,1,10,'FASM','/PROGRAMS/FASM.BIN'
        desktop_pin -3,-2,18,'CLICKS','/PROGRAMS/CLICKS.BIN'
        desktop_pin 2,2,31,'WEBVIEW','/PROGRAMS/WEBVIEW.BIN'
        desktop_pin -1,2,6,'SYSPANEL','/PROGRAMS/SYSPANEL.BIN'
        desktop_pin 3,1,27,'APP+','/PROGRAMS/APPPLUS.BIN'
        desktop_pin -3,1,84,'DIFF','/PROGRAMS/DIFF.BIN'
        desktop_pin 1,1,58,'CEDIT','/PROGRAMS/CEDIT.BIN'
        desktop_pin 3,0,4,'CALC+','/PROGRAMS/CALCPLUS.BIN'
        desktop_pin 3,2,125,'NETSURF','/PROGRAMS/NETSURF.BIN'
        desktop_pin -3,-3,129,'DINO','/PROGRAMS/DINO.BIN'
assert $-desktop_icons_defaults = ICONS_ITEMS+CLASSIC_SHORTCUT_COUNT*ICON_BYTES
        db (ICONS_BYTES-($-desktop_icons_defaults)) dup 0
purge desktop_pin
desktop_icon_sources:
        db '/sys/file managers/kfm2',0
        db 'tinypad',0
        db '/sys/file managers/eolite',0
        db 'shell',0
        db '/sys/file managers/kfar',0
        db 'rdsave',0
        db 'fb2read',0
        db '/sys/media/animage',0
        db 'kpack',0
        db '/sys/games/snake',0
        db '/sys/games/mine',0
        db '/sys/games/sw',0
        db '/sys/games/tetris',0
        db '/sys/games/pong3',0
        db '/sys/games/15',0
        db 'docpack',0
        db '/sys/develop/dbgboard',0
        db '/sys/develop/heed',0
        db '/sys/develop/mtdbg',0
        db '/sys/games/pipes',0
        db '/sys/games/sudoku',0
        db '/sys/games/gomoku',0
        db '/sys/games/xonix',0
        db '/sys/games/flpybird',0
        db '/sys/games/kosilka',0
        db '/sys/games/flood-it',0
        db '/sys/develop/fasm',0
        db '/sys/games/clicks',0
        db '/sys/network/webview',0
        db 'syspanel',0
        db 'app_plus',0
        db '/sys/develop/diff',0
        db '/sys/develop/cedit',0
        db 'calcplus',0
        db '/sys/network/netsurf',0
        db '/sys/games/dino',0
align 8
classic_pages:
        dq classic_page_0, 16
        dq classic_page_1, 11
        dq classic_page_2, 7
        dq classic_page_3, 7
        dq classic_page_4, 4
        dq classic_page_5, 11
        dq classic_page_6, 7
        dq classic_page_7, 11
        dq classic_page_8, 7
        dq classic_page_9, 2
        dq classic_page_10, 8
        dq classic_page_11, 4
        dq classic_page_12, 12
        dq classic_page_13, 1
        dq classic_page_14, 9
align 8
classic_page_0:
        dq classic_item_0_0, 75, 58
        dq classic_item_0_1, 257, 0
        dq classic_item_0_2, 258, 0
        dq classic_item_0_3, 259, 0
        dq classic_item_0_4, 260, 0
        dq classic_item_0_5, 261, 0
        dq classic_item_0_6, 263, 0
        dq classic_item_0_7, 266, 0
        dq classic_item_0_8, 267, 0
        dq classic_item_0_9, 270, 0
        dq classic_item_0_10, 55, 23
        dq classic_item_0_11, 29, 60
        dq classic_item_0_12, 72, 18
        dq classic_item_0_13, 22, 49
        dq classic_item_0_14, 5, 53
        dq classic_item_0_15, 64, 4
classic_item_0_0 db 87,101,108,99,111,109,101,0
classic_item_0_1 db 50,68,32,68,101,109,111,115,0
classic_item_0_2 db 51,68,32,68,101,109,111,115,0
classic_item_0_3 db 71,114,97,112,104,105,99,115,0
classic_item_0_4 db 77,117,108,116,105,109,101,100,105,97,0
classic_item_0_5 db 68,101,118,101,108,111,112,109,101,110,116,0
classic_item_0_6 db 83,121,115,116,101,109,0
classic_item_0_7 db 68,97,116,97,32,112,114,111,99,101,115,115,105,110,103,0
classic_item_0_8 db 78,101,116,119,111,114,107,0
classic_item_0_9 db 79,116,104,101,114,0
classic_item_0_10 db 71,97,109,101,32,67,101,110,116,101,114,0
classic_item_0_11 db 83,121,115,116,101,109,32,112,97,110,101,108,0
classic_item_0_12 db 68,111,99,117,109,101,110,116,97,116,105,111,110,0
classic_item_0_13 db 83,101,97,114,99,104,0
classic_item_0_14 db 82,117,110,0
classic_item_0_15 db 83,104,117,116,32,100,111,119,110,0
align 8
classic_page_1:
        dq classic_item_1_0, 40, 16
        dq classic_item_1_1, 45, 16
        dq classic_item_1_2, 39, 16
        dq classic_item_1_3, 36, 16
        dq classic_item_1_4, 46, 16
        dq classic_item_1_5, 38, 16
        dq classic_item_1_6, 42, 16
        dq classic_item_1_7, 43, 16
        dq classic_item_1_8, 41, 16
        dq classic_item_1_9, 37, 16
        dq classic_item_1_10, 47, 16
classic_item_1_0 db 70,114,97,99,116,97,108,0
classic_item_1_1 db 69,121,101,115,0
classic_item_1_2 db 84,117,98,101,0
classic_item_1_3 db 80,108,97,115,109,97,0
classic_item_1_4 db 83,112,105,114,97,108,0
classic_item_1_5 db 77,111,118,101,98,97,99,107,0
classic_item_1_6 db 84,114,97,110,84,101,115,116,0
classic_item_1_7 db 87,101,98,0
classic_item_1_8 db 70,105,114,101,87,111,114,107,0
classic_item_1_9 db 85,110,118,87,97,116,101,114,0
classic_item_1_10 db 66,117,100,100,104,97,98,114,111,116,0
align 8
classic_page_2:
        dq classic_item_2_0, 50, 15
        dq classic_item_2_1, 52, 15
        dq classic_item_2_2, 44, 15
        dq classic_item_2_3, 51, 15
        dq classic_item_2_4, 58, 15
        dq classic_item_2_5, 57, 15
        dq classic_item_2_6, 48, 15
classic_item_2_0 db 67,114,111,119,110,32,83,99,114,101,101,110,115,97,118,101,114,0
classic_item_2_1 db 76,97,98,121,114,105,110,116,104,0
classic_item_2_2 db 67,117,98,101,0
classic_item_2_3 db 82,97,121,32,116,114,97,99,105,110,103,0
classic_item_2_4 db 86,105,101,119,51,68,83,0
classic_item_2_5 db 71,101,97,114,115,0
classic_item_2_6 db 87,97,118,101,100,32,97,114,101,97,0
align 8
classic_page_3:
        dq classic_item_3_0, 32, 6
        dq classic_item_3_1, 96, 6
        dq classic_item_3_2, 86, 38
        dq classic_item_3_3, 92, 38
        dq classic_item_3_4, 93, 40
        dq classic_item_3_5, 31, 52
        dq classic_item_3_6, 30, 39
classic_item_3_0 db 75,111,108,105,98,114,105,32,73,109,97,103,101,32,86,105,101,119,101,114,0
classic_item_3_1 db 122,83,101,97,32,73,109,97,103,101,32,86,105,101,119,101,114,0
classic_item_3_2 db 65,110,105,109,97,103,101,0
classic_item_3_3 db 73,99,111,110,69,100,105,116,0
classic_item_3_4 db 73,109,97,103,101,32,70,105,108,116,101,114,105,110,103,0
classic_item_3_5 db 80,97,108,105,116,114,97,0
classic_item_3_6 db 80,105,112,101,116,0
align 8
classic_page_4:
        dq classic_item_4_0, 101, 53
        dq classic_item_4_1, 95, 7
        dq classic_item_4_2, 53, 22
        dq classic_item_4_3, 103, 11
classic_item_4_0 db 80,105,120,105,101,32,65,117,100,105,111,0
classic_item_4_1 db 77,105,100,65,77,80,0
classic_item_4_2 db 84,111,121,32,112,105,97,110,111,0
classic_item_4_3 db 70,112,108,97,121,32,86,105,100,101,111,0
align 8
classic_page_5:
        dq classic_item_5_0, 87, 54
        dq classic_item_5_1, 49, 27
        dq classic_item_5_2, 106, 49
        dq classic_item_5_3, 110, 49
        dq classic_item_5_4, 35, 13
        dq classic_item_5_5, 85, 9
        dq classic_item_5_6, 21, 20
        dq classic_item_5_7, 97, 52
        dq classic_item_5_8, 9, 34
        dq classic_item_5_9, 28, 59
        dq classic_item_5_10, 12, 59
classic_item_5_0 db 70,108,97,116,32,65,115,115,101,109,98,108,101,114,0
classic_item_5_1 db 69,120,97,109,112,108,101,46,97,115,109,0
classic_item_5_2 db 68,101,98,117,103,103,101,114,32,109,116,100,98,103,0
classic_item_5_3 db 68,101,98,117,103,103,101,114,32,107,111,108,100,98,103,0
classic_item_5_4 db 68,101,98,117,103,32,66,111,97,114,100,0
classic_item_5_5 db 75,80,97,99,107,32,65,114,99,104,105,118,101,114,0
classic_item_5_6 db 68,105,102,102,32,84,111,111,108,0
classic_item_5_7 db 83,104,97,114,101,100,32,114,101,115,111,117,114,99,101,115,0
classic_item_5_8 db 66,97,115,101,32,67,111,110,118,101,114,116,101,114,0
classic_item_5_9 db 67,104,97,114,115,101,116,115,32,86,105,101,119,101,114,0
classic_item_5_10 db 75,101,121,32,83,67,65,78,45,99,111,100,101,115,0
align 8
classic_page_6:
        dq classic_item_6_0, 0, 24
        dq classic_item_6_1, 100, 16
        dq classic_item_6_2, 0, 23
        dq classic_item_6_3, 0, 23
        dq classic_item_6_4, 0, 23
        dq classic_item_6_5, 0, 23
        dq classic_item_6_6, 0, 16
classic_item_6_0 db 68,79,83,66,111,120,0
classic_item_6_1 db 101,56,48,32,40,90,88,32,83,112,101,99,116,114,117,109,41,0
classic_item_6_2 db 70,67,69,32,85,108,116,114,97,32,40,78,69,83,41,0
classic_item_6_3 db 68,71,69,78,32,40,83,101,103,97,41,0
classic_item_6_4 db 71,97,109,101,98,111,121,32,67,111,108,111,114,0
classic_item_6_5 db 90,83,78,69,83,0
classic_item_6_6 db 83,99,117,109,109,86,77,0
align 8
classic_page_7:
        dq classic_item_7_0, 264, 0
        dq classic_item_7_1, 265, 0
        dq classic_item_7_2, 34, 59
        dq classic_item_7_3, 13, 56
        dq classic_item_7_4, 3, 62
        dq classic_item_7_5, 0, 33
        dq classic_item_7_6, 4, 48
        dq classic_item_7_7, 7, 24
        dq classic_item_7_8, 65, 5
        dq classic_item_7_9, 7, 24
        dq classic_item_7_10, 90, 51
classic_item_7_0 db 70,105,108,101,32,77,97,110,97,103,101,114,115,0
classic_item_7_1 db 65,99,99,101,115,115,105,98,105,108,105,116,121,0
classic_item_7_2 db 72,111,116,107,101,121,115,0
classic_item_7_3 db 67,108,105,112,98,111,97,114,100,32,118,105,101,119,101,114,0
classic_item_7_4 db 67,97,108,101,110,100,97,114,0
classic_item_7_5 db 79,110,108,105,110,101,32,117,112,100,97,116,101,0
classic_item_7_6 db 80,114,111,99,101,115,115,32,109,97,110,97,103,101,114,0
classic_item_7_7 db 84,101,114,109,105,110,97,108,0
classic_item_7_8 db 83,97,118,101,32,114,97,109,100,105,115,107,0
classic_item_7_9 db 83,104,101,108,108,0
classic_item_7_10 db 86,105,114,116,117,97,108,32,100,105,115,107,115,0
align 8
classic_page_8:
        dq classic_item_8_0, 108, 50
        dq classic_item_8_1, 107, 5
        dq classic_item_8_2, 105, 64
        dq classic_item_8_3, 104, 20
        dq classic_item_8_4, 0, 65
        dq classic_item_8_5, 98, 5
        dq classic_item_8_6, 2, 50
classic_item_8_0 db 69,111,108,105,116,101,0
classic_item_8_1 db 75,70,77,50,0
classic_item_8_2 db 75,70,65,82,0
classic_item_8_3 db 102,78,97,118,0
classic_item_8_4 db 78,68,78,0
classic_item_8_5 db 67,108,97,115,115,105,99,32,75,70,77,0
classic_item_8_6 db 70,105,108,101,115,0
align 8
classic_page_9:
        dq classic_item_9_0, 14, 49
        dq classic_item_9_1, 17, 59
classic_item_9_0 db 83,99,114,101,101,110,32,109,97,103,110,105,102,105,101,114,0
classic_item_9_1 db 83,99,114,101,101,110,32,107,101,121,98,111,97,114,100,0
align 8
classic_page_10:
        dq classic_item_10_0, 19, 16
        dq classic_item_10_1, 18, 16
        dq classic_item_10_2, 6, 3
        dq classic_item_10_3, 71, 28
        dq classic_item_10_4, 89, 21
        dq classic_item_10_5, 69, 47
        dq classic_item_10_6, 20, 16
        dq classic_item_10_7, 33, 9
classic_item_10_0 db 67,97,108,99,117,108,97,116,111,114,0
classic_item_10_1 db 67,97,108,99,117,108,97,116,111,114,43,0
classic_item_10_2 db 84,105,110,121,112,97,100,0
classic_item_10_3 db 67,111,100,101,69,100,105,116,0
classic_item_10_4 db 84,97,98,108,101,32,112,114,111,99,101,115,115,111,114,0
classic_item_10_5 db 71,114,97,112,104,32,98,117,105,108,100,101,114,0
classic_item_10_6 db 72,101,120,32,101,100,105,116,111,114,0
classic_item_10_7 db 85,110,97,114,99,104,105,118,101,114,32,85,110,122,0
align 8
classic_page_11:
        dq classic_item_11_0, 268, 0
        dq classic_item_11_1, 269, 0
        dq classic_item_11_2, 27, 25
        dq classic_item_11_3, 24, 16
classic_item_11_0 db 67,108,105,101,110,116,115,0
classic_item_11_1 db 83,101,114,118,101,114,115,0
classic_item_11_2 db 78,101,116,119,111,114,107,32,100,101,118,105,99,101,115,0
classic_item_11_3 db 78,101,116,119,111,114,107,32,115,116,97,116,117,115,0
align 8
classic_page_12:
        dq classic_item_12_0, 94, 13
        dq classic_item_12_1, 82, 20
        dq classic_item_12_2, 26, 20
        dq classic_item_12_3, 23, 24
        dq classic_item_12_4, 81, 24
        dq classic_item_12_5, 109, 24
        dq classic_item_12_6, 25, 24
        dq classic_item_12_7, 99, 61
        dq classic_item_12_8, 70, 33
        dq classic_item_12_9, 73, 33
        dq classic_item_12_10, 74, 12
        dq classic_item_12_11, 111, 12
classic_item_12_0 db 73,82,67,0
classic_item_12_1 db 70,84,80,0
classic_item_12_2 db 84,70,84,80,0
classic_item_12_3 db 80,105,110,103,0
classic_item_12_4 db 84,101,108,110,101,116,0
classic_item_12_5 db 83,121,110,101,114,103,121,0
classic_item_12_6 db 68,78,83,32,108,111,111,107,117,112,0
classic_item_12_7 db 86,78,67,32,86,105,101,119,101,114,0
classic_item_12_8 db 72,84,84,80,71,101,116,0
classic_item_12_9 db 68,111,119,110,108,111,97,100,101,114,0
classic_item_12_10 db 87,101,98,86,105,101,119,32,66,114,111,119,115,101,114,0
classic_item_12_11 db 78,101,116,83,117,114,102,0
align 8
classic_page_13:
        dq classic_item_13_0, 91, 24
classic_item_13_0 db 70,84,80,0
align 8
classic_page_14:
        dq classic_item_14_0, 262, 0
        dq classic_item_14_1, 10, 16
        dq classic_item_14_2, 11, 16
        dq classic_item_14_3, 68, 18
        dq classic_item_14_4, 8, 53
        dq classic_item_14_5, 15, 45
        dq classic_item_14_6, 16, 45
        dq classic_item_14_7, 66, 3
        dq classic_item_14_8, 1, 16
classic_item_14_0 db 69,109,117,108,97,116,111,114,115,0
classic_item_14_1 db 65,110,97,108,111,103,32,99,108,111,99,107,0
classic_item_14_2 db 66,105,110,97,114,121,32,99,108,111,99,107,0
classic_item_14_3 db 70,66,50,32,82,101,97,100,101,114,0
classic_item_14_4 db 84,105,109,101,114,0
classic_item_14_5 db 83,99,114,101,101,110,115,104,111,111,116,101,114,0
classic_item_14_6 db 69,97,115,121,115,104,111,116,0
classic_item_14_7 db 82,84,70,32,114,101,97,100,101,114,0
classic_item_14_8 db 67,72,73,80,45,56,0

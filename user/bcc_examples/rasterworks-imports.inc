        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,2,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_drawText-APP_BASE,0,name_drawText-APP_BASE
        dd slot_countUTF8Z-APP_BASE,0,name_countUTF8Z-APP_BASE
module_path db '/LIB/RASTERWORKS.K64',0
name_drawText db 'drawText',0
name_countUTF8Z db 'countUTF8Z',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_drawText dq 0
slot_countUTF8Z dq 0
drawText: jmp qword [slot_drawText]
countUTF8Z: jmp qword [slot_countUTF8Z]

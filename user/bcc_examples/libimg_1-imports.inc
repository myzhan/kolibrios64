        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,1,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_START-APP_BASE,0,name_START-APP_BASE
module_path db '/LIB/CNV_PNG.K64',0
name_START db 'START',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_START dq 0
START: jmp qword [slot_START]

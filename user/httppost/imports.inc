        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS or PROCESS_IMAGE_LONG_ARGUMENTS
        dd 1,5,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_prepare-APP_BASE,0,name_prepare-APP_BASE
        dd slot_start-APP_BASE,0,name_start-APP_BASE
        dd slot_receive-APP_BASE,0,name_receive-APP_BASE
        dd slot_stop-APP_BASE,0,name_stop-APP_BASE
        dd slot_response_target-APP_BASE,0,name_response_target-APP_BASE
module_path db '/LIB/HTTP.K64',0
name_prepare db 'prepare',0
name_start db 'start',0
name_receive db 'receive',0
name_stop db 'stop',0
name_response_target db 'response_target',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_prepare dq 0
slot_start dq 0
slot_receive dq 0
slot_stop dq 0
slot_response_target dq 0
prepare: jmp qword [slot_prepare]
start: jmp qword [slot_start]
receive: jmp qword [slot_receive]
stop: jmp qword [slot_stop]
response_target: jmp qword [slot_response_target]

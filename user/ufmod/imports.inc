        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS or PROCESS_IMAGE_LONG_ARGUMENTS
        dd 1,11,import_end-APP_BASE,0
        dd path_lib-APP_BASE
        dd slot_uFMOD_LoadSong-APP_BASE,0,name_uFMOD_LoadSong-APP_BASE
        dd slot_uFMOD_WaveOut-APP_BASE,0,name_uFMOD_WaveOut-APP_BASE
        dd slot_uFMOD_StopSong-APP_BASE,0,name_uFMOD_StopSong-APP_BASE
        dd slot_uFMOD_Jump2Pattern-APP_BASE,0,name_uFMOD_Jump2Pattern-APP_BASE
        dd slot_uFMOD_Pause-APP_BASE,0,name_uFMOD_Pause-APP_BASE
        dd slot_uFMOD_Resume-APP_BASE,0,name_uFMOD_Resume-APP_BASE
        dd slot_uFMOD_GetStats-APP_BASE,0,name_uFMOD_GetStats-APP_BASE
        dd slot_uFMOD_GetRowOrder-APP_BASE,0,name_uFMOD_GetRowOrder-APP_BASE
        dd slot_uFMOD_GetTime-APP_BASE,0,name_uFMOD_GetTime-APP_BASE
        dd slot_uFMOD_GetTitle-APP_BASE,0,name_uFMOD_GetTitle-APP_BASE
        dd slot_uFMOD_SetVolume-APP_BASE,0,name_uFMOD_SetVolume-APP_BASE
path_lib db '/LIB/UFMOD.K64',0
name_uFMOD_LoadSong db 'uFMOD_LoadSong',0
name_uFMOD_WaveOut db 'uFMOD_WaveOut',0
name_uFMOD_StopSong db 'uFMOD_StopSong',0
name_uFMOD_Jump2Pattern db 'uFMOD_Jump2Pattern',0
name_uFMOD_Pause db 'uFMOD_Pause',0
name_uFMOD_Resume db 'uFMOD_Resume',0
name_uFMOD_GetStats db 'uFMOD_GetStats',0
name_uFMOD_GetRowOrder db 'uFMOD_GetRowOrder',0
name_uFMOD_GetTime db 'uFMOD_GetTime',0
name_uFMOD_GetTitle db 'uFMOD_GetTitle',0
name_uFMOD_SetVolume db 'uFMOD_SetVolume',0
import_end:
assert $-APP_BASE<=4096
align 8
slot_uFMOD_LoadSong dq 0
slot_uFMOD_WaveOut dq 0
slot_uFMOD_StopSong dq 0
slot_uFMOD_Jump2Pattern dq 0
slot_uFMOD_Pause dq 0
slot_uFMOD_Resume dq 0
slot_uFMOD_GetStats dq 0
slot_uFMOD_GetRowOrder dq 0
slot_uFMOD_GetTime dq 0
slot_uFMOD_GetTitle dq 0
slot_uFMOD_SetVolume dq 0
uFMOD_LoadSong: jmp qword [slot_uFMOD_LoadSong]
uFMOD_WaveOut: jmp qword [slot_uFMOD_WaveOut]
uFMOD_StopSong: jmp qword [slot_uFMOD_StopSong]
uFMOD_Jump2Pattern: jmp qword [slot_uFMOD_Jump2Pattern]
uFMOD_Pause: jmp qword [slot_uFMOD_Pause]
uFMOD_Resume: jmp qword [slot_uFMOD_Resume]
uFMOD_GetStats: jmp qword [slot_uFMOD_GetStats]
uFMOD_GetRowOrder: jmp qword [slot_uFMOD_GetRowOrder]
uFMOD_GetTime: jmp qword [slot_uFMOD_GetTime]
uFMOD_GetTitle: jmp qword [slot_uFMOD_GetTitle]
uFMOD_SetVolume: jmp qword [slot_uFMOD_SetVolume]

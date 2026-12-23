        dq LIBRARY_V2_MAGIC
        dd image_end-base,22,image_end-base,image_end-base+16384,0,code_start-base
        dd uFMOD_LoadSong-base,name_uFMOD_LoadSong-base
        dd uFMOD_WaveOut-base,name_uFMOD_WaveOut-base
        dd uFMOD_StopSong-base,name_uFMOD_StopSong-base
        dd uFMOD_Jump2Pattern-base,name_uFMOD_Jump2Pattern-base
        dd uFMOD_Pause-base,name_uFMOD_Pause-base
        dd uFMOD_Resume-base,name_uFMOD_Resume-base
        dd uFMOD_GetStats-base,name_uFMOD_GetStats-base
        dd uFMOD_GetRowOrder-base,name_uFMOD_GetRowOrder-base
        dd uFMOD_GetTime-base,name_uFMOD_GetTime-base
        dd uFMOD_GetTitle-base,name_uFMOD_GetTitle-base
        dd uFMOD_SetVolume-base,name_uFMOD_SetVolume-base
        dd uFMOD_LoadSong-base,name__uFMOD_LoadSong-base
        dd uFMOD_WaveOut-base,name__uFMOD_WaveOut-base
        dd uFMOD_StopSong-base,name__uFMOD_StopSong-base
        dd uFMOD_Jump2Pattern-base,name__uFMOD_Jump2Pattern-base
        dd uFMOD_Pause-base,name__uFMOD_Pause-base
        dd uFMOD_Resume-base,name__uFMOD_Resume-base
        dd uFMOD_GetStats-base,name__uFMOD_GetStats-base
        dd uFMOD_GetRowOrder-base,name__uFMOD_GetRowOrder-base
        dd uFMOD_GetTime-base,name__uFMOD_GetTime-base
        dd uFMOD_GetTitle-base,name__uFMOD_GetTitle-base
        dd uFMOD_SetVolume-base,name__uFMOD_SetVolume-base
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
name__uFMOD_LoadSong db '_uFMOD_LoadSong',0
name__uFMOD_WaveOut db '_uFMOD_WaveOut',0
name__uFMOD_StopSong db '_uFMOD_StopSong',0
name__uFMOD_Jump2Pattern db '_uFMOD_Jump2Pattern',0
name__uFMOD_Pause db '_uFMOD_Pause',0
name__uFMOD_Resume db '_uFMOD_Resume',0
name__uFMOD_GetStats db '_uFMOD_GetStats',0
name__uFMOD_GetRowOrder db '_uFMOD_GetRowOrder',0
name__uFMOD_GetTime db '_uFMOD_GetTime',0
name__uFMOD_GetTitle db '_uFMOD_GetTitle',0
name__uFMOD_SetVolume db '_uFMOD_SetVolume',0
code_start:

        dq LIBRARY_V2_MAGIC
        dd image_end-base,17,image_end-base,image_end-base+8192,0,code_start-base
        dd START-base,name_START-base
        dd version-base,name_version-base
        dd CreatePixmap-base,name_CreatePixmap-base
        dd DestroyPixmap-base,name_DestroyPixmap-base
        dd LockPixmap-base,name_LockPixmap-base
        dd UnlockPixmap-base,name_UnlockPixmap-base
        dd GetPixmapPitch-base,name_GetPixmapPitch-base
        dd CreateHatch-base,name_CreateHatch-base
        dd CreateMonoBrush-base,name_CreateMonoBrush-base
        dd DestroyBrush-base,name_DestroyBrush-base
        dd ClearPixmap-base,name_ClearPixmap-base
        dd Line-base,name_Line-base
        dd DrawRect-base,name_DrawRect-base
        dd FillRect-base,name_FillRect-base
        dd Blit-base,name_Blit-base
        dd TransparentBlit-base,name_TransparentBlit-base
        dd BlitAlpha-base,name_BlitAlpha-base
name_START db 'START',0
name_version db 'version',0
name_CreatePixmap db 'CreatePixmap',0
name_DestroyPixmap db 'DestroyPixmap',0
name_LockPixmap db 'LockPixmap',0
name_UnlockPixmap db 'UnlockPixmap',0
name_GetPixmapPitch db 'GetPixmapPitch',0
name_CreateHatch db 'CreateHatch',0
name_CreateMonoBrush db 'CreateMonoBrush',0
name_DestroyBrush db 'DestroyBrush',0
name_ClearPixmap db 'ClearPixmap',0
name_Line db 'Line',0
name_DrawRect db 'DrawRect',0
name_FillRect db 'FillRect',0
name_Blit db 'Blit',0
name_TransparentBlit db 'TransparentBlit',0
name_BlitAlpha db 'BlitAlpha',0
code_start:

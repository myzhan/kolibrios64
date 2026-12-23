        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,16,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_START-APP_BASE,0,name_START-APP_BASE
        dd slot_CreatePixmap-APP_BASE,0,name_CreatePixmap-APP_BASE
        dd slot_DestroyPixmap-APP_BASE,0,name_DestroyPixmap-APP_BASE
        dd slot_LockPixmap-APP_BASE,0,name_LockPixmap-APP_BASE
        dd slot_UnlockPixmap-APP_BASE,0,name_UnlockPixmap-APP_BASE
        dd slot_GetPixmapPitch-APP_BASE,0,name_GetPixmapPitch-APP_BASE
        dd slot_CreateHatch-APP_BASE,0,name_CreateHatch-APP_BASE
        dd slot_CreateMonoBrush-APP_BASE,0,name_CreateMonoBrush-APP_BASE
        dd slot_DestroyBrush-APP_BASE,0,name_DestroyBrush-APP_BASE
        dd slot_ClearPixmap-APP_BASE,0,name_ClearPixmap-APP_BASE
        dd slot_Line-APP_BASE,0,name_Line-APP_BASE
        dd slot_DrawRect-APP_BASE,0,name_DrawRect-APP_BASE
        dd slot_FillRect-APP_BASE,0,name_FillRect-APP_BASE
        dd slot_Blit-APP_BASE,0,name_Blit-APP_BASE
        dd slot_TransparentBlit-APP_BASE,0,name_TransparentBlit-APP_BASE
        dd slot_BlitAlpha-APP_BASE,0,name_BlitAlpha-APP_BASE
module_path db '/LIB/PIXLIB.K64',0
name_START db 'START',0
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
import_end:
assert $-APP_BASE <= 4096
align 8
slot_START dq 0
slot_CreatePixmap dq 0
slot_DestroyPixmap dq 0
slot_LockPixmap dq 0
slot_UnlockPixmap dq 0
slot_GetPixmapPitch dq 0
slot_CreateHatch dq 0
slot_CreateMonoBrush dq 0
slot_DestroyBrush dq 0
slot_ClearPixmap dq 0
slot_Line dq 0
slot_DrawRect dq 0
slot_FillRect dq 0
slot_Blit dq 0
slot_TransparentBlit dq 0
slot_BlitAlpha dq 0
START: jmp qword [slot_START]
CreatePixmap: jmp qword [slot_CreatePixmap]
DestroyPixmap: jmp qword [slot_DestroyPixmap]
LockPixmap: jmp qword [slot_LockPixmap]
UnlockPixmap: jmp qword [slot_UnlockPixmap]
GetPixmapPitch: jmp qword [slot_GetPixmapPitch]
CreateHatch: jmp qword [slot_CreateHatch]
CreateMonoBrush: jmp qword [slot_CreateMonoBrush]
DestroyBrush: jmp qword [slot_DestroyBrush]
ClearPixmap: jmp qword [slot_ClearPixmap]
Line: jmp qword [slot_Line]
DrawRect: jmp qword [slot_DrawRect]
FillRect: jmp qword [slot_FillRect]
Blit: jmp qword [slot_Blit]
TransparentBlit: jmp qword [slot_TransparentBlit]
BlitAlpha: jmp qword [slot_BlitAlpha]

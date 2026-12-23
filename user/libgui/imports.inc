        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1,42,import_end-APP_BASE,0
        dd module_path-APP_BASE
        dd slot_LibGUIversion-APP_BASE,0,name_LibGUIversion-APP_BASE
        dd slot_InitLibGUI-APP_BASE,0,name_InitLibGUI-APP_BASE
        dd slot_LibGUImain-APP_BASE,0,name_LibGUImain-APP_BASE
        dd slot_QuitLibGUI-APP_BASE,0,name_QuitLibGUI-APP_BASE
        dd slot_CreateWindow-APP_BASE,0,name_CreateWindow-APP_BASE
        dd slot_SetWindowSizeRequest-APP_BASE,0,name_SetWindowSizeRequest-APP_BASE
        dd slot_PackControls-APP_BASE,0,name_PackControls-APP_BASE
        dd slot_DestroyControl-APP_BASE,0,name_DestroyControl-APP_BASE
        dd slot_SetControlSizeRequest-APP_BASE,0,name_SetControlSizeRequest-APP_BASE
        dd slot_GetControlSizeX-APP_BASE,0,name_GetControlSizeX-APP_BASE
        dd slot_GetControlSizeY-APP_BASE,0,name_GetControlSizeY-APP_BASE
        dd slot_SetControlNewPosition-APP_BASE,0,name_SetControlNewPosition-APP_BASE
        dd slot_GetControlPositionX-APP_BASE,0,name_GetControlPositionX-APP_BASE
        dd slot_GetControlPositionY-APP_BASE,0,name_GetControlPositionY-APP_BASE
        dd slot_SetFocuse-APP_BASE,0,name_SetFocuse-APP_BASE
        dd slot_RedrawControl-APP_BASE,0,name_RedrawControl-APP_BASE
        dd slot_SpecialRedrawControl-APP_BASE,0,name_SpecialRedrawControl-APP_BASE
        dd slot_SetCallbackFunction-APP_BASE,0,name_SetCallbackFunction-APP_BASE
        dd slot_BlockCallbackFunction-APP_BASE,0,name_BlockCallbackFunction-APP_BASE
        dd slot_UnblockCallbackFunction-APP_BASE,0,name_UnblockCallbackFunction-APP_BASE
        dd slot_SetIDL_Function-APP_BASE,0,name_SetIDL_Function-APP_BASE
        dd slot_DestroyIDL_Function-APP_BASE,0,name_DestroyIDL_Function-APP_BASE
        dd slot_SetTimerCallbackForFunction-APP_BASE,0,name_SetTimerCallbackForFunction-APP_BASE
        dd slot_DestroyTimerCallbackForFunction-APP_BASE,0,name_DestroyTimerCallbackForFunction-APP_BASE
        dd slot_SetCallbackFunctionForEvent-APP_BASE,0,name_SetCallbackFunctionForEvent-APP_BASE
        dd slot_DestroyCallbackFunctionForEvent-APP_BASE,0,name_DestroyCallbackFunctionForEvent-APP_BASE
        dd slot_CreateButton-APP_BASE,0,name_CreateButton-APP_BASE
        dd slot_CreateButtonWithText-APP_BASE,0,name_CreateButtonWithText-APP_BASE
        dd slot_CreateProgressBar-APP_BASE,0,name_CreateProgressBar-APP_BASE
        dd slot_SetProgressBarPulse-APP_BASE,0,name_SetProgressBarPulse-APP_BASE
        dd slot_ProgressBarSetText-APP_BASE,0,name_ProgressBarSetText-APP_BASE
        dd slot_ProgressBarGetText-APP_BASE,0,name_ProgressBarGetText-APP_BASE
        dd slot_CreateHorizontalScrollBar-APP_BASE,0,name_CreateHorizontalScrollBar-APP_BASE
        dd slot_CreateVerticalScrollBar-APP_BASE,0,name_CreateVerticalScrollBar-APP_BASE
        dd slot_CreateScrolledWindow-APP_BASE,0,name_CreateScrolledWindow-APP_BASE
        dd slot_ScrolledWindowPackControls-APP_BASE,0,name_ScrolledWindowPackControls-APP_BASE
        dd slot_CreateImage-APP_BASE,0,name_CreateImage-APP_BASE
        dd slot_CreateText-APP_BASE,0,name_CreateText-APP_BASE
        dd slot_TextBackgroundOn-APP_BASE,0,name_TextBackgroundOn-APP_BASE
        dd slot_TextBackgroundOff-APP_BASE,0,name_TextBackgroundOff-APP_BASE
        dd slot_LoadFont-APP_BASE,0,name_LoadFont-APP_BASE
        dd slot_FreeFont-APP_BASE,0,name_FreeFont-APP_BASE
module_path db '/LIB/LIBGUI.K64',0
name_LibGUIversion db 'LibGUIversion',0
name_InitLibGUI db 'InitLibGUI',0
name_LibGUImain db 'LibGUImain',0
name_QuitLibGUI db 'QuitLibGUI',0
name_CreateWindow db 'CreateWindow',0
name_SetWindowSizeRequest db 'SetWindowSizeRequest',0
name_PackControls db 'PackControls',0
name_DestroyControl db 'DestroyControl',0
name_SetControlSizeRequest db 'SetControlSizeRequest',0
name_GetControlSizeX db 'GetControlSizeX',0
name_GetControlSizeY db 'GetControlSizeY',0
name_SetControlNewPosition db 'SetControlNewPosition',0
name_GetControlPositionX db 'GetControlPositionX',0
name_GetControlPositionY db 'GetControlPositionY',0
name_SetFocuse db 'SetFocuse',0
name_RedrawControl db 'RedrawControl',0
name_SpecialRedrawControl db 'SpecialRedrawControl',0
name_SetCallbackFunction db 'SetCallbackFunction',0
name_BlockCallbackFunction db 'BlockCallbackFunction',0
name_UnblockCallbackFunction db 'UnblockCallbackFunction',0
name_SetIDL_Function db 'SetIDL_Function',0
name_DestroyIDL_Function db 'DestroyIDL_Function',0
name_SetTimerCallbackForFunction db 'SetTimerCallbackForFunction',0
name_DestroyTimerCallbackForFunction db 'DestroyTimerCallbackForFunction',0
name_SetCallbackFunctionForEvent db 'SetCallbackFunctionForEvent',0
name_DestroyCallbackFunctionForEvent db 'DestroyCallbackFunctionForEvent',0
name_CreateButton db 'CreateButton',0
name_CreateButtonWithText db 'CreateButtonWithText',0
name_CreateProgressBar db 'CreateProgressBar',0
name_SetProgressBarPulse db 'SetProgressBarPulse',0
name_ProgressBarSetText db 'ProgressBarSetText',0
name_ProgressBarGetText db 'ProgressBarGetText',0
name_CreateHorizontalScrollBar db 'CreateHorizontalScrollBar',0
name_CreateVerticalScrollBar db 'CreateVerticalScrollBar',0
name_CreateScrolledWindow db 'CreateScrolledWindow',0
name_ScrolledWindowPackControls db 'ScrolledWindowPackControls',0
name_CreateImage db 'CreateImage',0
name_CreateText db 'CreateText',0
name_TextBackgroundOn db 'TextBackgroundOn',0
name_TextBackgroundOff db 'TextBackgroundOff',0
name_LoadFont db 'LoadFont',0
name_FreeFont db 'FreeFont',0
import_end:
assert $-APP_BASE <= 4096
align 8
slot_LibGUIversion dq 0
slot_InitLibGUI dq 0
slot_LibGUImain dq 0
slot_QuitLibGUI dq 0
slot_CreateWindow dq 0
slot_SetWindowSizeRequest dq 0
slot_PackControls dq 0
slot_DestroyControl dq 0
slot_SetControlSizeRequest dq 0
slot_GetControlSizeX dq 0
slot_GetControlSizeY dq 0
slot_SetControlNewPosition dq 0
slot_GetControlPositionX dq 0
slot_GetControlPositionY dq 0
slot_SetFocuse dq 0
slot_RedrawControl dq 0
slot_SpecialRedrawControl dq 0
slot_SetCallbackFunction dq 0
slot_BlockCallbackFunction dq 0
slot_UnblockCallbackFunction dq 0
slot_SetIDL_Function dq 0
slot_DestroyIDL_Function dq 0
slot_SetTimerCallbackForFunction dq 0
slot_DestroyTimerCallbackForFunction dq 0
slot_SetCallbackFunctionForEvent dq 0
slot_DestroyCallbackFunctionForEvent dq 0
slot_CreateButton dq 0
slot_CreateButtonWithText dq 0
slot_CreateProgressBar dq 0
slot_SetProgressBarPulse dq 0
slot_ProgressBarSetText dq 0
slot_ProgressBarGetText dq 0
slot_CreateHorizontalScrollBar dq 0
slot_CreateVerticalScrollBar dq 0
slot_CreateScrolledWindow dq 0
slot_ScrolledWindowPackControls dq 0
slot_CreateImage dq 0
slot_CreateText dq 0
slot_TextBackgroundOn dq 0
slot_TextBackgroundOff dq 0
slot_LoadFont dq 0
slot_FreeFont dq 0
LibGUIversion: jmp qword [slot_LibGUIversion]
InitLibGUI: jmp qword [slot_InitLibGUI]
LibGUImain: jmp qword [slot_LibGUImain]
QuitLibGUI: jmp qword [slot_QuitLibGUI]
CreateWindow: jmp qword [slot_CreateWindow]
SetWindowSizeRequest: jmp qword [slot_SetWindowSizeRequest]
PackControls: jmp qword [slot_PackControls]
DestroyControl: jmp qword [slot_DestroyControl]
SetControlSizeRequest: jmp qword [slot_SetControlSizeRequest]
GetControlSizeX: jmp qword [slot_GetControlSizeX]
GetControlSizeY: jmp qword [slot_GetControlSizeY]
SetControlNewPosition: jmp qword [slot_SetControlNewPosition]
GetControlPositionX: jmp qword [slot_GetControlPositionX]
GetControlPositionY: jmp qword [slot_GetControlPositionY]
SetFocuse: jmp qword [slot_SetFocuse]
RedrawControl: jmp qword [slot_RedrawControl]
SpecialRedrawControl: jmp qword [slot_SpecialRedrawControl]
SetCallbackFunction: jmp qword [slot_SetCallbackFunction]
BlockCallbackFunction: jmp qword [slot_BlockCallbackFunction]
UnblockCallbackFunction: jmp qword [slot_UnblockCallbackFunction]
SetIDL_Function: jmp qword [slot_SetIDL_Function]
DestroyIDL_Function: jmp qword [slot_DestroyIDL_Function]
SetTimerCallbackForFunction: jmp qword [slot_SetTimerCallbackForFunction]
DestroyTimerCallbackForFunction: jmp qword [slot_DestroyTimerCallbackForFunction]
SetCallbackFunctionForEvent: jmp qword [slot_SetCallbackFunctionForEvent]
DestroyCallbackFunctionForEvent: jmp qword [slot_DestroyCallbackFunctionForEvent]
CreateButton: jmp qword [slot_CreateButton]
CreateButtonWithText: jmp qword [slot_CreateButtonWithText]
CreateProgressBar: jmp qword [slot_CreateProgressBar]
SetProgressBarPulse: jmp qword [slot_SetProgressBarPulse]
ProgressBarSetText: jmp qword [slot_ProgressBarSetText]
ProgressBarGetText: jmp qword [slot_ProgressBarGetText]
CreateHorizontalScrollBar: jmp qword [slot_CreateHorizontalScrollBar]
CreateVerticalScrollBar: jmp qword [slot_CreateVerticalScrollBar]
CreateScrolledWindow: jmp qword [slot_CreateScrolledWindow]
ScrolledWindowPackControls: jmp qword [slot_ScrolledWindowPackControls]
CreateImage: jmp qword [slot_CreateImage]
CreateText: jmp qword [slot_CreateText]
TextBackgroundOn: jmp qword [slot_TextBackgroundOn]
TextBackgroundOff: jmp qword [slot_TextBackgroundOff]
LoadFont: jmp qword [slot_LoadFont]
FreeFont: jmp qword [slot_FreeFont]

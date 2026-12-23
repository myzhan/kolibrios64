; Native x86-64 adaptation of andrew_programmer's libGUI (2009).
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,42,image_end-base,image_end-base,0,code_start-base
        dd LibGUIversion-base,n_LibGUIversion-base
        dd InitLibGUI-base,n_InitLibGUI-base
        dd LibGUImain-base,n_LibGUImain-base
        dd QuitLibGUI-base,n_QuitLibGUI-base
        dd CreateWindow-base,n_CreateWindow-base
        dd SetWindowSizeRequest-base,n_SetWindowSizeRequest-base
        dd PackControls-base,n_PackControls-base
        dd DestroyControl-base,n_DestroyControl-base
        dd SetControlSizeRequest-base,n_SetControlSizeRequest-base
        dd GetControlSizeX-base,n_GetControlSizeX-base
        dd GetControlSizeY-base,n_GetControlSizeY-base
        dd SetControlNewPosition-base,n_SetControlNewPosition-base
        dd GetControlPositionX-base,n_GetControlPositionX-base
        dd GetControlPositionY-base,n_GetControlPositionY-base
        dd SetFocuse-base,n_SetFocuse-base
        dd RedrawControl-base,n_RedrawControl-base
        dd SpecialRedrawControl-base,n_SpecialRedrawControl-base
        dd SetCallbackFunction-base,n_SetCallbackFunction-base
        dd BlockCallbackFunction-base,n_BlockCallbackFunction-base
        dd UnblockCallbackFunction-base,n_UnblockCallbackFunction-base
        dd SetIDL_Function-base,n_SetIDL_Function-base
        dd DestroyIDL_Function-base,n_DestroyIDL_Function-base
        dd SetTimerCallbackForFunction-base,n_SetTimerCallbackForFunction-base
        dd DestroyTimerCallbackForFunction-base,n_DestroyTimerCallbackForFunction-base
        dd SetCallbackFunctionForEvent-base,n_SetCallbackFunctionForEvent-base
        dd DestroyCallbackFunctionForEvent-base,n_DestroyCallbackFunctionForEvent-base
        dd CreateButton-base,n_CreateButton-base
        dd CreateButtonWithText-base,n_CreateButtonWithText-base
        dd CreateProgressBar-base,n_CreateProgressBar-base
        dd SetProgressBarPulse-base,n_SetProgressBarPulse-base
        dd ProgressBarSetText-base,n_ProgressBarSetText-base
        dd ProgressBarGetText-base,n_ProgressBarGetText-base
        dd CreateHorizontalScrollBar-base,n_CreateHorizontalScrollBar-base
        dd CreateVerticalScrollBar-base,n_CreateVerticalScrollBar-base
        dd CreateScrolledWindow-base,n_CreateScrolledWindow-base
        dd ScrolledWindowPackControls-base,n_ScrolledWindowPackControls-base
        dd CreateImage-base,n_CreateImage-base
        dd CreateText-base,n_CreateText-base
        dd TextBackgroundOn-base,n_TextBackgroundOn-base
        dd TextBackgroundOff-base,n_TextBackgroundOff-base
        dd LoadFont-base,n_LoadFont-base
        dd FreeFont-base,n_FreeFont-base
n_LibGUIversion db 'LibGUIversion',0
n_InitLibGUI db 'InitLibGUI',0
n_LibGUImain db 'LibGUImain',0
n_QuitLibGUI db 'QuitLibGUI',0
n_CreateWindow db 'CreateWindow',0
n_SetWindowSizeRequest db 'SetWindowSizeRequest',0
n_PackControls db 'PackControls',0
n_DestroyControl db 'DestroyControl',0
n_SetControlSizeRequest db 'SetControlSizeRequest',0
n_GetControlSizeX db 'GetControlSizeX',0
n_GetControlSizeY db 'GetControlSizeY',0
n_SetControlNewPosition db 'SetControlNewPosition',0
n_GetControlPositionX db 'GetControlPositionX',0
n_GetControlPositionY db 'GetControlPositionY',0
n_SetFocuse db 'SetFocuse',0
n_RedrawControl db 'RedrawControl',0
n_SpecialRedrawControl db 'SpecialRedrawControl',0
n_SetCallbackFunction db 'SetCallbackFunction',0
n_BlockCallbackFunction db 'BlockCallbackFunction',0
n_UnblockCallbackFunction db 'UnblockCallbackFunction',0
n_SetIDL_Function db 'SetIDL_Function',0
n_DestroyIDL_Function db 'DestroyIDL_Function',0
n_SetTimerCallbackForFunction db 'SetTimerCallbackForFunction',0
n_DestroyTimerCallbackForFunction db 'DestroyTimerCallbackForFunction',0
n_SetCallbackFunctionForEvent db 'SetCallbackFunctionForEvent',0
n_DestroyCallbackFunctionForEvent db 'DestroyCallbackFunctionForEvent',0
n_CreateButton db 'CreateButton',0
n_CreateButtonWithText db 'CreateButtonWithText',0
n_CreateProgressBar db 'CreateProgressBar',0
n_SetProgressBarPulse db 'SetProgressBarPulse',0
n_ProgressBarSetText db 'ProgressBarSetText',0
n_ProgressBarGetText db 'ProgressBarGetText',0
n_CreateHorizontalScrollBar db 'CreateHorizontalScrollBar',0
n_CreateVerticalScrollBar db 'CreateVerticalScrollBar',0
n_CreateScrolledWindow db 'CreateScrolledWindow',0
n_ScrolledWindowPackControls db 'ScrolledWindowPackControls',0
n_CreateImage db 'CreateImage',0
n_CreateText db 'CreateText',0
n_TextBackgroundOn db 'TextBackgroundOn',0
n_TextBackgroundOff db 'TextBackgroundOff',0
n_LoadFont db 'LoadFont',0
n_FreeFont db 'FreeFont',0
code_start:
include '../inputbox/native.inc'
pointer_event:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
blit:
        mov     r8d,edx
        mov     r10d,esi
        mov     esi,192
        mov     edx,224
        mov     eax,1
        syscall
        ret
text_to:
        mov     r9,rdi
        mov     r10,rcx
        xor     r8d,r8d
        mov     edi,159
        mov     eax,13
        syscall
        ret

LibGUIversion:
        mov eax,91025
        ret
InitLibGUI:
        xor eax,eax
        ret
LibGUImain:
        xor eax,eax
        ret
QuitLibGUI:
        xor eax,eax
        ret
CreateWindow:
        xor eax,eax
        ret
SetWindowSizeRequest:
        xor eax,eax
        ret
PackControls:
        xor eax,eax
        ret
DestroyControl:
        xor eax,eax
        ret
SetControlSizeRequest:
        xor eax,eax
        ret
GetControlSizeX:
        xor eax,eax
        ret
GetControlSizeY:
        xor eax,eax
        ret
SetControlNewPosition:
        xor eax,eax
        ret
GetControlPositionX:
        xor eax,eax
        ret
GetControlPositionY:
        xor eax,eax
        ret
SetFocuse:
        xor eax,eax
        ret
RedrawControl:
        xor eax,eax
        ret
SpecialRedrawControl:
        xor eax,eax
        ret
SetCallbackFunction:
        xor eax,eax
        ret
BlockCallbackFunction:
        xor eax,eax
        ret
UnblockCallbackFunction:
        xor eax,eax
        ret
SetIDL_Function:
        xor eax,eax
        ret
DestroyIDL_Function:
        xor eax,eax
        ret
SetTimerCallbackForFunction:
        xor eax,eax
        ret
DestroyTimerCallbackForFunction:
        xor eax,eax
        ret
SetCallbackFunctionForEvent:
        xor eax,eax
        ret
DestroyCallbackFunctionForEvent:
        xor eax,eax
        ret
CreateButton:
        xor eax,eax
        ret
CreateButtonWithText:
        xor eax,eax
        ret
CreateProgressBar:
        xor eax,eax
        ret
SetProgressBarPulse:
        xor eax,eax
        ret
ProgressBarSetText:
        xor eax,eax
        ret
ProgressBarGetText:
        xor eax,eax
        ret
CreateHorizontalScrollBar:
        xor eax,eax
        ret
CreateVerticalScrollBar:
        xor eax,eax
        ret
CreateScrolledWindow:
        xor eax,eax
        ret
ScrolledWindowPackControls:
        xor eax,eax
        ret
CreateImage:
        xor eax,eax
        ret
CreateText:
        xor eax,eax
        ret
TextBackgroundOn:
        xor eax,eax
        ret
TextBackgroundOff:
        xor eax,eax
        ret
LoadFont:
        xor eax,eax
        ret
FreeFont:
        xor eax,eax
        ret
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES

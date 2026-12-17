; Original programs/system/notify3/notify.inc byte layout.
; The creator publishes a writable named region before READY. After READY,
; write fields first, then set their APPLY bytes. Wait for zero before reuse.
NTCTRL_READY	    =	0  ; BYTE
NTCTRL_APPLY_TEXT   =	1  ; BYTE
NTCTRL_APPLY_ICON   =	2  ; BYTE
NTCTRL_APPLY_TITLE  =	3  ; BYTE
NTCTRL_APPLY_PBAR   =	4  ; BYTE

NTCTRL_CLOSE	    =  32  ; BYTE

NTCTRL_ICON	    =  64  ; BYTE
NTCTRL_TITLE	    =  65  ; BYTE
NTCTRL_PBAR_CUR     =  66  ; DWORD
NTCTRL_PBAR_MAX     =  70  ; DWORD

NTCTRL_TEXT	    = 128  ; BUFFER

NTCTRL_BYTES = 2048
NTCTRL_OWNER_TID = 16   ; Optional native owner TID, zero in original clients.

; RAX = process ID of @notify, RDI = 32-byte destination.
make_controller_name:
        call    format_decimal
        mov     rax,'-NOTIFY'
        mov     [rdi-1],rax
        ret

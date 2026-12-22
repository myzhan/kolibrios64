include '../common/cmm64.inc'

; Ctrl flags in the same input activity snapshot used by native Notes.
notes_modifiers:
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_INPUT_ACTIVITY
        syscall
        mov eax,edx
        ret

include 'core.inc'

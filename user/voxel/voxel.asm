; Native x86-64 port of IgorA’s Voxel editor.
include '../voxel/header.inc'
INITIAL_POSITION = 10 or (10 shl 16)
INITIAL_CLIENT = 930 or (570 shl 16)
include 'entry.inc'
include 'core.inc'

shift_held:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        and     eax,3
        ret
include '../voxel/tool-cursor.inc'
toolbar_pixels:
        lea     rax,[icons]
        ret
caption db 'Voxel editor 22.03.18'
.end:
dialog_filter db 'vox',0
font file '../charsets/fonts/cp866-6x9.raw'
icons file 'toolbar.raw'
align 4
cursors file 'cursors.raw'

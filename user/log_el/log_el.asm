; Native x86-64 port of IgorA’s LogEl.
include '../voxel/header.inc'
INITIAL_POSITION = 20 or (20 shl 16)
INITIAL_CLIENT = 580 or (390 shl 16)
include '../voxel/entry.inc'
include 'core.inc'

voxel_main:
        jmp     log_el_main
include '../voxel/tool-cursor.inc'
toolbar_pixels:
        lea     rax,[icons]
        ret
caption db 'Logic elements 13.02.16'
.end:
dialog_filter db 'txt',0
font file '../charsets/fonts/cp866-6x9.raw'
icons file 'toolbar.raw'
align 4
cursors file 'cursors.raw'

; Native x86-64 port of IgorA's Voxel mover.
include '../voxel/header.inc'
INITIAL_POSITION = 10 or (10 shl 16)
INITIAL_CLIENT = 740 or (510 shl 16)
include '../voxel/entry.inc'
include 'core.inc'
toolbar_pixels:
        lea     rax,[icons]
        ret
caption db 'Voxel mover 04.05.20'
.end:
dialog_filter db 'vox',0
font file '../charsets/fonts/cp866-6x9.raw'
icons file 'toolbar.raw'

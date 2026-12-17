; Native port of IgorA's TinyGL voxel viewer.
include '../tinygl/header.inc'
include 'imports.inc'
INITIAL_POSITION = 20 or (20 shl 16)
INITIAL_CLIENT = 800 or (545 shl 16)
include '../voxel/entry.inc'
include 'core.inc'
assert demo_end <= 0x1007fc000
toolbar_pixels:
        lea     rax,[icons]
        ret
caption db 'Voxel viewer 14.04.25'
.end:
dialog_filter db 'vox',0
font file '../charsets/fonts/cp866-6x9.raw'
icons file 'toolbar.raw'

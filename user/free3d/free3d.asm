; Marat Zakiyanov's Free3D v0.6, based on Dieter Marfurt's v0.4.
; The original map, relative mouse controls and window geometry are common.
FREE3D06 = 1
include '../free3d04/free3d04.asm'

version_title db 'Free3D v0.6 - fisheye raycasting engine etc.'
.end:
align 4
palette:
        file 'textures.idx'
textures = palette + 1024

; Native x86-64 port of IgorA’s Voxel creator.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
MAX_DIMENSION = 1024
include '../common/raster-window.inc'
include 'core.inc'
caption db 'Voxel creator 04.05.20'
.end:

font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.raw'

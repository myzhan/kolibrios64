CLIP_GUI = 1
include 'entry.inc'
caption db 'Clipboard example'
.end:
client_bss = app_data
include 'clip.inc'
test2_bss = app_data+0x40000
include 'test2.inc'

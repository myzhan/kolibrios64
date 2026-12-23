include 'entry.inc'
caption db 'CLIPTEST'
.end:
client_bss = app_data
include 'clip.inc'
cliptest_bss = app_data+0x40000
include 'cliptest.inc'

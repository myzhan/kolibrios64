use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/media-entry.inc'
caption db 'Simple Paint v0.3'
.end:
include 'core.inc'
